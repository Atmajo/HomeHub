#pragma once

// Laptop Remote page, served at GET /laptop
//
// All command buttons POST to /api/laptop on the ESP32 (relative URL).
// The ESP32 proxies to laptop_controller.py, so the browser needs no direct
// route to the laptop — works from any network including via port-forward.
//
// Layout: four tabs (Media, YouTube, Browser, System). Media and YouTube use a
// D-pad dial; everything else is a grid of keys. No external fonts/scripts,
// so it renders fully offline from the ESP32.

const char LAPTOP_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
<meta name="color-scheme" content="dark">
<meta name="theme-color" content="#0f1820">
<meta name="mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
<meta name="apple-mobile-web-app-title" content="Laptop Remote">
<title>Laptop Remote</title>
<style>
:root {
  color-scheme: dark;
  --bg: #0f1820; --key: #1a2732; --key-hi: #263745; --line: #2e4252;
  --text: #e9eff3; --muted: #93a6b4;
  --accent: #ffc857; --on-accent: #231a00;
  --danger: #ff8080; --on-danger: #2a0505; --ok: #6fe3a8;
  --sat: env(safe-area-inset-top,0px); --sar: env(safe-area-inset-right,0px);
  --sab: env(safe-area-inset-bottom,0px); --sal: env(safe-area-inset-left,0px);
}
* { box-sizing: border-box; margin: 0; padding: 0; }
html { -webkit-text-size-adjust: 100%; background: var(--bg); overscroll-behavior-y: contain; }
body {
  background: radial-gradient(120% 60% at 50% 0%, #17283a 0%, var(--bg) 60%) no-repeat, var(--bg);
  color: var(--text);
  font: 1rem/1.4 system-ui,-apple-system,"Segoe UI",Roboto,Arial,sans-serif;
  min-height: 100dvh;
  padding: calc(14px + var(--sat)) calc(18px + var(--sar))
           calc(104px + var(--sab)) calc(18px + var(--sal));
  -webkit-user-select: none; user-select: none; -webkit-touch-callout: none;
}
.wrap { max-width: 420px; margin: 0 auto; }
button {
  -webkit-appearance: none; appearance: none; font: inherit; color: inherit;
  background: none; border: 0; cursor: pointer; touch-action: manipulation;
  -webkit-tap-highlight-color: transparent;
}
button:focus-visible, a:focus-visible { outline: 3px solid var(--accent); outline-offset: 3px; }
.i { width: 26px; height: 26px; flex: none; }

/* header */
header { display: flex; align-items: center; gap: 12px; }
.home {
  display: grid; place-items: center; width: 42px; height: 42px; border-radius: 50%;
  color: var(--muted); background: var(--key); border: 1px solid var(--line);
}
.home:active { background: var(--key-hi); }
h1 { font-size: 1.25rem; font-weight: 650; letter-spacing: -0.01em; line-height: 1.15; }
.sub { font-size: 0.78rem; color: var(--muted); }

#status {
  display: flex; align-items: center; gap: 10px; margin: 16px 0 22px;
  padding: 9px 14px; border-radius: 999px; font-size: 0.88rem; color: var(--muted);
  background: rgba(26,39,50,.7); border: 1px solid var(--line); overflow-wrap: anywhere;
}
#status::before {
  content: ""; flex: none; width: 9px; height: 9px; border-radius: 50%; background: var(--muted);
}
#status.busy::before { background: var(--accent); }
#status.ok { color: var(--text); }
#status.ok::before { background: var(--ok); }
#status.err { color: var(--danger); border-color: rgba(255,128,128,.5); cursor: pointer; }
#status.err::before { background: var(--danger); }

/* panels */
.panel { display: flex; flex-direction: column; align-items: center; gap: 22px; }
.panel[hidden] { display: none; }
.row { display: grid; gap: 10px; width: 100%; }
.c2 { grid-template-columns: repeat(2,1fr); }
.c3 { grid-template-columns: repeat(3,1fr); }
.c4 { grid-template-columns: repeat(4,1fr); }

/* D-pad dial */
.dpad {
  position: relative; width: min(80vw,300px); aspect-ratio: 1; border-radius: 50%;
  background: radial-gradient(circle at 50% 30%, var(--key-hi), var(--key) 68%);
  border: 1px solid var(--line);
  box-shadow: inset 0 1px 0 rgba(255,255,255,.07), 0 22px 44px rgba(0,0,0,.4);
}
.dp {
  position: absolute; width: 32%; height: 32%; border-radius: 50%;
  display: flex; flex-direction: column; align-items: center; justify-content: center; gap: 1px;
  color: var(--text); transition: background .12s, transform .08s;
}
.dp .t { font-size: 0.7rem; line-height: 1; color: var(--muted); }
.dp:active { background: rgba(255,255,255,.1); transform: scale(.93); }
.dp.u { top: 3%; left: 34%; } .dp.d { bottom: 3%; left: 34%; }
.dp.l { left: 3%; top: 34%; } .dp.r { right: 3%; top: 34%; }
.dp.c {
  top: 33%; left: 33%; width: 34%; height: 34%;
  background: var(--accent); color: var(--on-accent);
  box-shadow: 0 6px 22px rgba(255,200,87,.28), inset 0 -3px 0 rgba(0,0,0,.12);
}
.dp.c .i { width: 38px; height: 38px; }
.dp.c:active { background: #f0b83f; transform: scale(.95); }

/* keys */
.k {
  display: flex; flex-direction: column; align-items: center; justify-content: center; gap: 7px;
  min-height: 78px; padding: 10px 4px; border-radius: 18px;
  background: var(--key); border: 1px solid var(--line);
  font-size: 0.82rem; line-height: 1.15; text-align: center; overflow-wrap: anywhere;
  transition: background .12s, transform .08s;
}
.k .i { width: 24px; height: 24px; }
.k:active { background: var(--key-hi); transform: scale(.96); }
.k.danger { color: var(--danger); background: rgba(255,128,128,.08); border-color: rgba(255,128,128,.35); }
.k.armed { background: var(--danger); color: var(--on-danger); border-color: var(--danger); font-weight: 600; }
.gap { height: 4px; }

/* tab bar */
nav {
  position: fixed; left: 0; right: 0; bottom: 0; z-index: 10;
  background: rgba(15,24,32,.92); -webkit-backdrop-filter: blur(14px); backdrop-filter: blur(14px);
  border-top: 1px solid var(--line);
  padding: 8px calc(12px + var(--sar)) calc(8px + var(--sab)) calc(12px + var(--sal));
}
nav div { display: grid; grid-template-columns: repeat(4,1fr); gap: 4px; max-width: 420px; margin: 0 auto; }
.tab {
  display: flex; flex-direction: column; align-items: center; gap: 3px;
  padding: 4px 0; font-size: 0.72rem; color: var(--muted);
}
.tab .pill { display: grid; place-items: center; width: 56px; height: 30px; border-radius: 15px; transition: background .15s; }
.tab .i { width: 22px; height: 22px; }
.tab[aria-selected="true"] { color: var(--accent); font-weight: 600; }
.tab[aria-selected="true"] .pill { background: rgba(255,200,87,.16); }

@media (hover:hover) and (pointer:fine) {
  .k:hover, .home:hover { background: var(--key-hi); }
  .k.danger:hover { background: rgba(255,128,128,.16); }
  .dp:hover { background: rgba(255,255,255,.07); }
  .dp.c:hover { background: #f7c04b; }
}
@media (max-width:340px) { .c4 { grid-template-columns: repeat(2,1fr); } }
@media (prefers-reduced-motion:reduce) { * { transition: none !important; } .k:active, .dp:active { transform: none; } }
</style>
</head>
<body>

<svg width="0" height="0" style="position:absolute" aria-hidden="true" focusable="false">
  <defs>
    <symbol id="i-prev" viewBox="0 0 24 24"><path fill="currentColor" stroke="none" d="M6 5h2v14H6zM20 5v14L9.5 12z"/></symbol>
    <symbol id="i-next" viewBox="0 0 24 24"><path fill="currentColor" stroke="none" d="M16 5h2v14h-2zM4 5v14l10.5-7z"/></symbol>
    <symbol id="i-play" viewBox="0 0 24 24"><path fill="currentColor" stroke="none" d="M3 5v14l8-7zM13.5 5H16v14h-2.5zM18.5 5H21v14h-2.5z"/></symbol>
    <symbol id="i-stop" viewBox="0 0 24 24"><rect fill="currentColor" stroke="none" x="6" y="6" width="12" height="12" rx="2"/></symbol>
    <symbol id="i-volup" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path fill="currentColor" stroke="none" d="M3 9v6h4l5 4V5L7 9z"/><path d="M15.5 8.5a5 5 0 010 7M18.5 5.5a9 9 0 010 13"/></symbol>
    <symbol id="i-voldown" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path fill="currentColor" stroke="none" d="M3 9v6h4l5 4V5L7 9z"/><path d="M15.5 8.5a5 5 0 010 7"/></symbol>
    <symbol id="i-mute" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path fill="currentColor" stroke="none" d="M3 9v6h4l5 4V5L7 9z"/><path d="M16 9.5l5 5M21 9.5l-5 5"/></symbol>
    <symbol id="i-back" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round"><path d="M15 5l-7 7 7 7"/></symbol>
    <symbol id="i-fwd" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round"><path d="M9 5l7 7-7 7"/></symbol>
    <symbol id="i-reload" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M20 12a8 8 0 11-2.3-5.7M20 4v5h-5"/></symbol>
    <symbol id="i-plus" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M12 5v14M5 12h14"/></symbol>
    <symbol id="i-x" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M6 6l12 12M18 6L6 18"/></symbol>
    <symbol id="i-full" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M4 9V4h5M20 9V4h-5M4 15v5h5M20 15v5h-5"/></symbol>
    <symbol id="i-sback" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M11 6l-6 6 6 6M19 6l-6 6 6 6"/></symbol>
    <symbol id="i-sfwd" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M5 6l6 6-6 6M13 6l6 6-6 6"/></symbol>
    <symbol id="i-lock" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><rect x="5" y="11" width="14" height="9" rx="2"/><path d="M8 11V8a4 4 0 018 0v3"/></symbol>
    <symbol id="i-moon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M20 14.5A8 8 0 019.5 4 8 8 0 1020 14.5z"/></symbol>
    <symbol id="i-globe" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="9"/><path d="M3 12h18M12 3c3.5 3.5 3.5 14.500 0 18M12 3c-3.500 3.500-3.500 14.500 0 18"/></symbol>
    <symbol id="i-power" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M12 3v8M6.4 6.4a8 8 0 1011.2 0"/></symbol>
    <symbol id="i-yt" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><rect x="3" y="6" width="18" height="12" rx="4"/><path fill="currentColor" d="M10 9.500v5l4.500-2.500z"/></symbol>
    <symbol id="i-sys" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M4 7h9M17 7h3M4 17h3M11 17h9"/><circle cx="15" cy="7" r="2"/><circle cx="9" cy="17" r="2"/></symbol>
  </defs>
</svg>

<div class="wrap">

  <header>
    <a class="home" href="/" aria-label="Home hub"><svg class="i" aria-hidden="true"><use href="#i-back"/></svg></a>
    <div>
      <h1>Laptop remote</h1>
      <p class="sub">via hub proxy to 192.168.1.11:8765</p>
    </div>
  </header>

  <div id="status" role="status" aria-live="polite">Ready</div>

  <!-- Media -->
  <section class="panel" id="p-media" role="tabpanel" aria-label="Media">
    <div class="dpad">
      <button type="button" class="dp u" data-cmd="volume_up" aria-label="Volume up"><svg class="i" aria-hidden="true"><use href="#i-volup"/></svg><span class="t">Vol +</span></button>
      <button type="button" class="dp d" data-cmd="volume_down" aria-label="Volume down"><svg class="i" aria-hidden="true"><use href="#i-voldown"/></svg><span class="t">Vol -</span></button>
      <button type="button" class="dp l" data-cmd="prev_track" aria-label="Previous track"><svg class="i" aria-hidden="true"><use href="#i-prev"/></svg><span class="t">Prev</span></button>
      <button type="button" class="dp r" data-cmd="next_track" aria-label="Next track"><svg class="i" aria-hidden="true"><use href="#i-next"/></svg><span class="t">Next</span></button>
      <button type="button" class="dp c" data-cmd="play_pause" aria-label="Play or pause"><svg class="i" aria-hidden="true"><use href="#i-play"/></svg></button>
    </div>
    <div class="row c2">
      <button type="button" class="k" data-cmd="volume_mute"><svg class="i" aria-hidden="true"><use href="#i-mute"/></svg><span class="label">Mute</span></button>
      <button type="button" class="k" data-cmd="stop"><svg class="i" aria-hidden="true"><use href="#i-stop"/></svg><span class="label">Stop</span></button>
    </div>
  </section>

  <!-- YouTube -->
  <section class="panel" id="p-yt" role="tabpanel" aria-label="YouTube" hidden>
    <div class="dpad">
      <button type="button" class="dp u" data-cmd="yt_volume_up" aria-label="YouTube volume up"><svg class="i" aria-hidden="true"><use href="#i-volup"/></svg><span class="t">Vol +</span></button>
      <button type="button" class="dp d" data-cmd="yt_volume_down" aria-label="YouTube volume down"><svg class="i" aria-hidden="true"><use href="#i-voldown"/></svg><span class="t">Vol -</span></button>
      <button type="button" class="dp l" data-cmd="yt_seek_backward" aria-label="Back 10 seconds"><svg class="i" aria-hidden="true"><use href="#i-sback"/></svg><span class="t">-10s</span></button>
      <button type="button" class="dp r" data-cmd="yt_seek_forward" aria-label="Forward 10 seconds"><svg class="i" aria-hidden="true"><use href="#i-sfwd"/></svg><span class="t">+10s</span></button>
      <button type="button" class="dp c" data-cmd="yt_play_pause" aria-label="Play or pause"><svg class="i" aria-hidden="true"><use href="#i-play"/></svg></button>
    </div>
    <div class="row c4">
      <button type="button" class="k" data-cmd="yt_prev"><svg class="i" aria-hidden="true"><use href="#i-prev"/></svg><span class="label">Previous</span></button>
      <button type="button" class="k" data-cmd="yt_next"><svg class="i" aria-hidden="true"><use href="#i-next"/></svg><span class="label">Next</span></button>
      <button type="button" class="k" data-cmd="yt_mute"><svg class="i" aria-hidden="true"><use href="#i-mute"/></svg><span class="label">Mute</span></button>
      <button type="button" class="k" data-cmd="yt_fullscreen"><svg class="i" aria-hidden="true"><use href="#i-full"/></svg><span class="label">Fullscreen</span></button>
    </div>
  </section>

  <!-- Browser -->
  <section class="panel" id="p-chrome" role="tabpanel" aria-label="Browser" hidden>
    <div class="row c3">
      <button type="button" class="k" data-cmd="chrome_back"><svg class="i" aria-hidden="true"><use href="#i-back"/></svg><span class="label">Back</span></button>
      <button type="button" class="k" data-cmd="chrome_reload"><svg class="i" aria-hidden="true"><use href="#i-reload"/></svg><span class="label">Reload</span></button>
      <button type="button" class="k" data-cmd="chrome_forward"><svg class="i" aria-hidden="true"><use href="#i-fwd"/></svg><span class="label">Forward</span></button>
    </div>
    <div class="row c3">
      <button type="button" class="k" data-cmd="chrome_new_tab"><svg class="i" aria-hidden="true"><use href="#i-plus"/></svg><span class="label">New tab</span></button>
      <button type="button" class="k" data-cmd="chrome_fullscreen"><svg class="i" aria-hidden="true"><use href="#i-full"/></svg><span class="label">Fullscreen</span></button>
      <button type="button" class="k danger" data-cmd="chrome_close_tab" data-confirm><svg class="i" aria-hidden="true"><use href="#i-x"/></svg><span class="label">Close tab</span></button>
    </div>
    <div class="row c2">
      <button type="button" class="k" data-cmd="chrome_open"><svg class="i" aria-hidden="true"><use href="#i-globe"/></svg><span class="label">Open Chrome</span></button>
      <button type="button" class="k danger" data-cmd="chrome_close" data-confirm><svg class="i" aria-hidden="true"><use href="#i-power"/></svg><span class="label">Close Chrome</span></button>
    </div>
  </section>

  <!-- System -->
  <section class="panel" id="p-sys" role="tabpanel" aria-label="System" hidden>
    <div class="row c2">
      <button type="button" class="k" style="min-height:120px" data-cmd="screen_lock"><svg class="i" aria-hidden="true"><use href="#i-lock"/></svg><span class="label">Lock screen</span></button>
      <button type="button" class="k danger" style="min-height:120px" data-cmd="sleep" data-confirm><svg class="i" aria-hidden="true"><use href="#i-moon"/></svg><span class="label">Sleep</span></button>
    </div>
  </section>

</div>

<nav aria-label="Remote sections">
  <div role="tablist">
    <button type="button" class="tab" role="tab" data-tab="p-media" aria-selected="true"><span class="pill"><svg class="i" aria-hidden="true"><use href="#i-play"/></svg></span>Media</button>
    <button type="button" class="tab" role="tab" data-tab="p-yt" aria-selected="false"><span class="pill"><svg class="i" aria-hidden="true"><use href="#i-yt"/></svg></span>YouTube</button>
    <button type="button" class="tab" role="tab" data-tab="p-chrome" aria-selected="false"><span class="pill"><svg class="i" aria-hidden="true"><use href="#i-globe"/></svg></span>Browser</button>
    <button type="button" class="tab" role="tab" data-tab="p-sys" aria-selected="false"><span class="pill"><svg class="i" aria-hidden="true"><use href="#i-sys"/></svg></span>System</button>
  </div>
</nav>

<script>
(function () {
  "use strict";

  var bar      = document.getElementById("status");
  var seq      = 0;
  var lastCmd  = "";
  var armed    = null;
  var armTimer = 0;

  function setStatus(cls, msg) { bar.className = cls; bar.textContent = msg; }
  function fail(msg) { setStatus("err", msg + ". Tap to retry"); }

  function disarm() {
    clearTimeout(armTimer);
    if (armed) {
      armed.classList.remove("armed");
      armed.querySelector(".label").textContent = armed.getAttribute("data-label");
      armed = null;
    }
  }
  function arm(btn) {
    disarm();
    var label = btn.querySelector(".label");
    btn.setAttribute("data-label", label.textContent);
    label.textContent = "Tap to confirm";
    btn.classList.add("armed");
    armed = btn;
    armTimer = setTimeout(disarm, 3000);
  }

  function showTab(id) {
    disarm();
    var tabs = document.querySelectorAll(".tab");
    for (var i = 0; i < tabs.length; i++) {
      tabs[i].setAttribute("aria-selected", tabs[i].getAttribute("data-tab") === id ? "true" : "false");
    }
    var panels = document.querySelectorAll(".panel");
    for (var j = 0; j < panels.length; j++) panels[j].hidden = panels[j].id !== id;
    try { localStorage.setItem("laptopTab", id); } catch (_) {}
  }
  try {
    var saved = localStorage.getItem("laptopTab");
    if (saved && document.getElementById(saved)) showTab(saved);
  } catch (_) {}

  async function send(cmd) {
    lastCmd = cmd;
    var id  = ++seq;
    var ctl = new AbortController();
    var timer = setTimeout(function () { ctl.abort(); }, 6000);
    setStatus("busy", "Sending " + cmd + "\u2026");
    try {
      var r = await fetch("/api/laptop", {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({ cmd: cmd }),
        signal: ctl.signal
      });
      var data = {};
      try { data = await r.json(); } catch (_) {}
      if (id !== seq) return;
      if (data.ok) setStatus("ok", "Sent: " + cmd);
      else fail(data.error || "Laptop replied with an error (" + r.status + ")");
    } catch (e) {
      if (id !== seq) return;
      fail(e.name === "AbortError"
        ? "Hub did not respond. Check you are on the right network"
        : "Cannot reach hub (" + e.message + ")");
    } finally {
      clearTimeout(timer);
    }
  }

  document.addEventListener("click", function (e) {
    var tab = e.target.closest("button[data-tab]");
    if (tab) { showTab(tab.getAttribute("data-tab")); return; }
    var btn = e.target.closest("button[data-cmd]");
    if (!btn) return;
    if (btn.hasAttribute("data-confirm") && armed !== btn) { arm(btn); return; }
    disarm();
    if (navigator.vibrate) navigator.vibrate(10);
    send(btn.getAttribute("data-cmd"));
  });
  bar.addEventListener("click", function () {
    if (bar.className === "err" && lastCmd) send(lastCmd);
  });
  document.addEventListener("contextmenu", function (e) {
    if (e.target.closest("button")) e.preventDefault();
  });
})();
</script>
</body>
</html>
)rawliteral";