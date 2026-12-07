/*
  ESP32 Home Hub
  --------------
  Controls your WLED strip(s), HyperHDR, WiZ lights and laptop, reads your
  plant monitor, and shows everything on one web page.

  WLED and HyperHDR are HARD-CODED below (no scanning), so they show up
  instantly and never go missing. WiZ bulbs are still found automatically.

  Board:   ESP32 Dev Module  (30-pin ESP32 DevKit)
  Libraries: none extra - everything comes with the ESP32 board package

  Open the page at  http://<hub-ip>/   or   http://iothub.local/
*/

#include <WiFi.h>
#include <WebServer.h>
#include <WiFiUdp.h>
#include <HTTPClient.h>
#include <ESPmDNS.h>
#include "dashboard.h"
#include "laptop.h"


// ======================== YOUR SETTINGS ========================

const char* WIFI_NAME     = "IOT_NET";
const char* WIFI_PASSWORD = "Atmajo@2004tplink";

const char* HUB_NAME  = "iothub";   // page is also at http://iothub.local
const char* PLANT_URL = "http://192.168.0.101/data";   // Areca soil sensor

const char* LAPTOP_IP   = "192.168.1.11";  // static IP on parent network
const int   LAPTOP_PORT = 8765;            // must match laptop_controller.py

// ---- WLED (hard-coded) -----------------------------------------------
// One line per WLED device: { "name shown on the page", "IP address" }.
// Give each one a fixed IP (DHCP reservation in your router) so it never changes.
struct WledDevice { const char* name; const char* ip; };
const WledDevice WLED_DEVICES[] = {
  { "WLED strip", "192.168.0.50" },
  // { "Desk strip", "192.168.0.51" },
};

// ---- HyperHDR (hard-coded) -------------------------------------------
// Leave HYPERHDR_IP as "" to hide the HyperHDR card.
// In HyperHDR: Network Services -> turn OFF "Local API authentication",
// otherwise the hub is not allowed to send commands.
const char* HYPERHDR_NAME = "HyperHDR";
const char* HYPERHDR_IP   = LAPTOP_IP;     // HyperHDR runs on the laptop, so same IP
const int   HYPERHDR_PORT = 8090;          // HyperHDR's default JSON API port

// ---- CORS ---------------------------------------------------------
// Which websites may call the hub's API from a browser.
// "*" = any page. For tighter security use the exact page address, e.g.
// "http://iothub.local" or "http://192.168.0.20:5500" (no trailing slash).
const char* CORS_ORIGIN = "*";

const unsigned long RESCAN_EVERY = 5UL * 60 * 1000;   // look for new WiZ lights every 5 min

// ===============================================================


const int LED_PIN    = 2;       // on-board blue LED: ON = connected to Wi-Fi
const int WIZ_PORT   = 38899;   // WiZ bulbs listen on this UDP port
const int MAX_LIGHTS = 10;

const int WLED_COUNT = sizeof(WLED_DEVICES) / sizeof(WLED_DEVICES[0]);

WebServer server(80);
WiFiUDP   udp;

// WiZ lights the hub has found
String wizIPs[MAX_LIGHTS];
int    wizCount = 0;

unsigned long lastScan = 0;


// ---------------------------------------------------------------
//  Wi-Fi
// ---------------------------------------------------------------

void connectWiFi() {
  Serial.printf("Connecting to %s", WIFI_NAME);

  WiFi.setHostname(HUB_NAME);
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);          // reconnect by itself if the router restarts
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));   // blink while connecting
    Serial.print(".");
    delay(500);

    if (millis() - start > 30000) {     // stuck for 30 s? start over
      Serial.println("\nCould not connect, restarting...");
      ESP.restart();
    }
  }

  digitalWrite(LED_PIN, HIGH);
  Serial.printf("\nConnected! Open http://%s/\n", WiFi.localIP().toString().c_str());
}


// ---------------------------------------------------------------
//  Finding WiZ lights (WLED and HyperHDR are hard-coded above)
// ---------------------------------------------------------------

// Is this text a real IP address? (keeps bad input out of our requests)
bool isValidIP(const String& text) {
  IPAddress ip;
  return ip.fromString(text);
}

// Only talk to WLED devices listed in WLED_DEVICES.
bool isKnownWled(const String& ip) {
  for (int i = 0; i < WLED_COUNT; i++) {
    if (ip == WLED_DEVICES[i].ip) return true;
  }
  return false;
}

// WiZ: ask the whole network "who's there?" and collect the replies.
void findWizLights() {
  wizCount = 0;

  udp.beginPacket(WiFi.broadcastIP(), WIZ_PORT);
  udp.print("{\"method\":\"getPilot\",\"params\":{}}");
  udp.endPacket();

  unsigned long start = millis();
  while (millis() - start < 2000) {             // listen for 2 seconds
    if (udp.parsePacket() > 0) {
      String ip = udp.remoteIP().toString();
      while (udp.read() >= 0) {}                 // throw away the reply text

      bool alreadyListed = false;
      for (int i = 0; i < wizCount; i++) {
        if (wizIPs[i] == ip) alreadyListed = true;
      }
      if (!alreadyListed && wizCount < MAX_LIGHTS) {
        wizIPs[wizCount++] = ip;
      }
    }
    delay(10);
  }
}

void findDevices() {
  Serial.println("Looking for WiZ lights...");
  findWizLights();
  lastScan = millis();
  Serial.printf("Found %d WiZ light(s). WLED: %d, HyperHDR: %s\n",
                wizCount, WLED_COUNT, strlen(HYPERHDR_IP) ? "yes" : "no");
}


// ---------------------------------------------------------------
//  Talking to devices
// ---------------------------------------------------------------

// WiZ: send one setting, e.g.  "state":true   or   "dimming":50
void sendToWiz(const String& ip, const String& params) {
  IPAddress address;
  address.fromString(ip);

  udp.beginPacket(address, WIZ_PORT);
  udp.print("{\"method\":\"setPilot\",\"params\":{" + params + "}}");
  udp.endPacket();
}


// WiZ: ask one bulb for its current state (on/off, brightness, colour).
// Returns the bulb's JSON reply, or "" if it did not answer.
String readWizState(const String& ip) {
  IPAddress address;
  address.fromString(ip);

  while (udp.parsePacket() > 0) { while (udp.read() >= 0) {} }   // drop old replies

  for (int attempt = 0; attempt < 2; attempt++) {                // UDP can drop: try twice
    udp.beginPacket(address, WIZ_PORT);
    udp.print("{\"method\":\"getPilot\",\"params\":{}}");
    udp.endPacket();

    unsigned long start = millis();
    while (millis() - start < 700) {
      int size = udp.parsePacket();
      if (size > 0) {
        if (udp.remoteIP() == address) {
          String reply;
          reply.reserve(size + 1);
          while (udp.available()) reply += (char)udp.read();
          return reply;
        }
        while (udp.read() >= 0) {}                               // someone else's reply
      }
      delay(5);
    }
  }
  return "";
}


// Runtime laptop IP — seeded from the config constant above
String laptopIPRuntime;

// ---------------------------------------------------------------
//  Web pages and API
// ---------------------------------------------------------------

// GET /   ->  the dashboard
void handlePage() {
  server.send(200, "text/html; charset=utf-8", DASHBOARD_HTML);
}

// GET /laptop  ->  laptop remote control page (proxy-based, no IP baked in)
void handleLaptopPage() {
  server.send(200, "text/html; charset=utf-8", LAPTOP_HTML);
}

// POST /api/laptop  body: {"cmd":"..."}
// Proxies the command to laptop_controller.py and returns its response.
void handleLaptopProxy() {
  if (laptopIPRuntime.length() == 0) {
    server.send(503, "application/json",
      "{\"ok\":false,\"error\":\"Laptop IP not configured.\"}");
    return;
  }

  String body = server.arg("plain");   // WebServer puts raw body here
  if (body.length() == 0) {
    server.send(400, "application/json", "{\"ok\":false,\"error\":\"Empty body\"}");
    return;
  }

  HTTPClient http;
  http.setTimeout(5000);
  http.begin("http://" + laptopIPRuntime + ":" + String(LAPTOP_PORT) + "/action");
  http.addHeader("Content-Type", "application/json");

  int code = http.POST(body);
  if (code > 0) {
    String resp = http.getString();
    server.send(code, "application/json", resp);
  } else {
    server.send(502, "application/json",
      "{\"ok\":false,\"error\":\"Laptop did not respond. Check it is on and laptop_controller.py is running.\"}");
  }
  http.end();
}

// GET /api/devices   ->  everything the hub knows about, as JSON
//   {"wiz":["ip",...],"wled":[{"name","ip"},...],"hyperhdr":{"name","ip"} or null}
void handleDevices() {
  String json = "{\"wiz\":[";
  for (int i = 0; i < wizCount; i++) {
    if (i > 0) json += ",";
    json += "\"" + wizIPs[i] + "\"";
  }

  json += "],\"wled\":[";
  for (int i = 0; i < WLED_COUNT; i++) {
    if (i > 0) json += ",";
    json += "{\"name\":\"" + String(WLED_DEVICES[i].name) + "\",\"ip\":\"" + String(WLED_DEVICES[i].ip) + "\"}";
  }

  json += "],\"hyperhdr\":";
  if (strlen(HYPERHDR_IP) > 0) {
    json += "{\"name\":\"" + String(HYPERHDR_NAME) + "\",\"ip\":\"" + String(HYPERHDR_IP) + "\"}";
  } else {
    json += "null";
  }
  json += "}";

  server.send(200, "application/json", json);
}

// GET /api/scan   ->  search for WiZ lights again, then return the list
void handleScan() {
  findDevices();
  handleDevices();
}

// GET /api/wiz?ip=...&on=1      (on / off)
//            ?ip=...&bri=50     (brightness 10-100)
//            ?ip=...&color=ff8800
//            ?ip=...&get=state  (read current state)
void handleWiz() {
  String ip = server.arg("ip");
  if (!isValidIP(ip)) {
    server.send(400, "text/plain", "Bad IP address");
    return;
  }

  // GET /api/wiz?ip=...&get=state  ->  the bulb's current state, as JSON
  if (server.hasArg("get")) {
    String reply = readWizState(ip);
    if (reply.length() > 0) server.send(200, "application/json", reply);
    else server.send(504, "application/json", "{\"error\":\"Light did not respond\"}");
    return;
  }

  String params;

  if (server.hasArg("on")) {
    params = (server.arg("on") == "1") ? "\"state\":true" : "\"state\":false";
  }
  else if (server.hasArg("bri")) {
    int brightness = constrain(server.arg("bri").toInt(), 10, 100);
    params = "\"dimming\":" + String(brightness);
  }
  else if (server.hasArg("color")) {
    long rgb = strtol(server.arg("color").c_str(), nullptr, 16);   // "ff8800" -> number
    params = "\"r\":"  + String((rgb >> 16) & 0xFF) +
             ",\"g\":" + String((rgb >> 8)  & 0xFF) +
             ",\"b\":" + String( rgb        & 0xFF);
  }
  else {
    server.send(400, "text/plain", "Nothing to change");
    return;
  }

  sendToWiz(ip, params);
  server.send(200, "text/plain", "OK");
}

// WLED proxy. Only IPs listed in WLED_DEVICES are allowed.
//   POST /api/wled?ip=...          body = WLED JSON state, e.g. {"on":true,"bri":128}
//        forwarded to  http://ip/json/state  (power, brightness, colour,
//        effect "fx", palette "pal", speed "sx", intensity "ix", preset "ps")
//   GET  /api/wled?ip=...&get=state|effects|palettes|info|presets
//        read-only lookups, passed straight back to the page
void handleWled() {
  String ip = server.arg("ip");
  if (!isKnownWled(ip)) {
    server.send(400, "application/json", "{\"error\":\"Unknown WLED device\"}");
    return;
  }

  HTTPClient http;
  http.setTimeout(3000);

  if (server.method() == HTTP_POST) {
    String body = server.arg("plain");
    if (body.length() == 0) {
      server.send(400, "application/json", "{\"error\":\"Empty body\"}");
      return;
    }
    http.begin("http://" + ip + "/json/state");
    http.addHeader("Content-Type", "application/json");
    int code = http.POST(body);
    if (code > 0) {
      String resp = http.getString();
      server.send(code, "application/json", resp);
    } else {
      server.send(502, "application/json", "{\"error\":\"WLED did not respond\"}");
    }
    http.end();
    return;
  }

  String what = server.arg("get");
  const char* path = nullptr;
  if      (what == "state")    path = "/json/state";
  else if (what == "effects")  path = "/json/effects";
  else if (what == "palettes") path = "/json/palettes";
  else if (what == "info")     path = "/json/info";
  else if (what == "presets")  path = "/presets.json";
  else {
    server.send(400, "application/json", "{\"error\":\"Nothing to read\"}");
    return;
  }

  http.begin("http://" + ip + path);
  int code = http.GET();
  if (code == 200) {
    if (http.getSize() > 40000) {          // protect the ESP32's memory
      server.send(413, "application/json", "{\"error\":\"Reply too large\"}");
    } else {
      String resp = http.getString();
      server.send(200, "application/json", resp);
    }
  } else {
    server.send(502, "application/json", "{\"error\":\"WLED did not respond\"}");
  }
  http.end();
}

// POST /api/hyperhdr   body = a HyperHDR JSON-RPC command, e.g.
//   {"command":"serverinfo"}
//   {"command":"color","color":[255,0,0],"priority":50,"origin":"hub"}
//   {"command":"componentstate","componentstate":{"component":"LEDDEVICE","state":true}}
// Forwarded to http://HYPERHDR_IP:8090/json-rpc and the reply passed back.
void handleHyperHDR() {
  if (strlen(HYPERHDR_IP) == 0) {
    server.send(404, "application/json", "{\"success\":false,\"error\":\"HyperHDR not set\"}");
    return;
  }

  String body = server.arg("plain");
  if (body.length() == 0) {
    server.send(400, "application/json", "{\"success\":false,\"error\":\"Empty body\"}");
    return;
  }

  HTTPClient http;
  http.setTimeout(4000);
  http.begin("http://" + String(HYPERHDR_IP) + ":" + String(HYPERHDR_PORT) + "/json-rpc");
  http.addHeader("Content-Type", "application/json");

  int code = http.POST(body);
  if (code > 0) {
    if (http.getSize() > 60000) {          // protect the ESP32's memory
      server.send(413, "application/json", "{\"success\":false,\"error\":\"Reply too large\"}");
    } else {
      String resp = http.getString();
      server.send(code, "application/json", resp);
    }
  } else {
    server.send(502, "application/json",
      "{\"success\":false,\"error\":\"HyperHDR did not respond. Check it is running and the IP is right.\"}");
  }
  http.end();
}

// GET /api/plant   ->  passes the plant monitor's data through to the page
void handlePlant() {
  if (strlen(PLANT_URL) == 0) {
    server.send(404, "text/plain", "No plant monitor set");
    return;
  }

  HTTPClient http;
  http.setTimeout(3000);
  http.begin(PLANT_URL);

  int code = http.GET();
  if (code == 200) server.send(200, "text/plain; charset=utf-8", http.getString());
  else             server.send(502, "text/plain", "Plant monitor did not respond");

  http.end();
}


// ---------------------------------------------------------------
//  CORS (lets a page served from another address call this hub)
// ---------------------------------------------------------------

void addCorsHeaders() {
  server.sendHeader("Access-Control-Allow-Origin",  CORS_ORIGIN);
  server.sendHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
  server.sendHeader("Access-Control-Allow-Private-Network", "true");   // public page -> LAN device
  server.sendHeader("Access-Control-Max-Age", "600");
}

// Register a route that always carries CORS headers and answers the
// browser's OPTIONS "preflight" check by itself (POST + JSON triggers one).
void route(const char* path, void (*handler)()) {
  server.on(path, HTTP_ANY, [handler]() {
    addCorsHeaders();
    if (server.method() == HTTP_OPTIONS) {
      server.send(204);
      return;
    }
    handler();
  });
}


// ---------------------------------------------------------------
//  Setup and main loop
// ---------------------------------------------------------------

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);

  connectWiFi();

  laptopIPRuntime = String(LAPTOP_IP);

  MDNS.begin(HUB_NAME);                // makes http://iothub.local work
  MDNS.addService("http", "tcp", 80);

  udp.begin(WIZ_PORT + 1);             // our own port, for WiZ replies

  route("/",             handlePage);
  route("/laptop",       handleLaptopPage);
  route("/api/laptop",   handleLaptopProxy);
  route("/api/devices",  handleDevices);
  route("/api/scan",     handleScan);
  route("/api/wiz",      handleWiz);
  route("/api/wled",     handleWled);
  route("/api/hyperhdr", handleHyperHDR);
  route("/api/plant",    handlePlant);
  server.onNotFound([]() {
    addCorsHeaders();
    if (server.method() == HTTP_OPTIONS) server.send(204);
    else server.send(404, "text/plain", "Not found");
  });
  server.begin();

  findDevices();
}

void loop() {
  server.handleClient();

  // LED shows Wi-Fi status at a glance
  digitalWrite(LED_PIN, WiFi.status() == WL_CONNECTED ? HIGH : LOW);

  // Look for new WiZ lights now and then
  if (millis() - lastScan > RESCAN_EVERY) {
    findDevices();
  }
}