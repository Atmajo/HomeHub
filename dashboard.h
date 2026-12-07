#pragma once

// The web page the hub shows. Plain HTML + CSS + JavaScript.
// Uses only system fonts, so it works with no internet at all.
// Responsive (phone, tablet, desktop) and installable as an app.
// The app manifest and icons are generated inside this page, so no extra
// files or routes are needed on the hub.
//
// Visual style matches the Laptop Remote page: deep blue-slate background,
// marigold accent, drawn icons, rounded keys and a status pill.

const char DASHBOARD_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
<title>Home hub</title>
<meta name="color-scheme" content="dark">
<meta name="theme-color" content="#0f1820">
<meta name="mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-title" content="Home hub">
<meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
<link rel="apple-touch-icon" href="data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAALQAAAC0CAIAAACyr5FlAAACBUlEQVR42u3dwVHDMBCGUWUnJeSUI64wlVAh1EIDJDMBQ7z/vu/MwZbeSAtk4HS5bkv6rrIEgkNwCA7BITgEh+AQHIJDcEhwCA7BITgEh+AQHIJDcAgOwSHBITgEh+AQHIJDcAgOwSE4BIcEh+AQHIJDcAgOwSE4BIfgkOAQHIJDcAgOwSE4BIfgyO7z/cMiwHFXBh9wPDoz+IDj0W3Cx1rrdLluWNzr7bbBQcZCxLXyk4tj7BVTZPABx293eqCPIoMPA+luWztnPi0ynB+jcey+nUN85F8rf7qR2VdMkeEImYjjf3Yu2EeRwcegmeNVW5U3fxQZzo8ROF6+PWE+igw+wmeOA25JwAhSZDhCYnEceQ+6+2h8rXRZ+r73S5HhUaNwtFvupj6KDI8dgqP1iNfu4TsNpDE/X+oyovbAkfdrixY+igwv1RVH8Edpjv9qZfm8YM63soJDcAgOwSE4BIfgkOAQHIJDcAgOwSE4FNF57Js/9UE9f8GYjN2+Hg7BITgkOASH4BAcgkNwCA7BITgEhwSH4BAcgkNwCA7BITgEh6aU/7/s5eQQHIJDcAgOwSE4BIfgsASCQ3AIDsEhOASH4BAcgkNwSHAIDsEhOASH4BAcgkNwCA4JDsEhOASH4BAcgkNwCA7BIcEhOASH4BAcgkPH7Av7qZRxWQzIJwAAAABJRU5ErkJggg==">
<link rel="manifest" id="manifest">
<style>
  :root {
    --bg: #0f1820; --card: #152029; --key: #1a2732; --key-hi: #263745; --line: #2e4252;
    --text: #e9eff3; --muted: #93a6b4;
    --accent: #ffc857; --on-accent: #231a00;
    --ok: #6fe3a8; --error: #ff8080;
    color-scheme: dark;
  }

  * { box-sizing: border-box; }
  [hidden] { display: none !important; }
  html { -webkit-text-size-adjust: 100%; background: var(--bg); }
  body {
    margin: 0; color: var(--text);
    background: radial-gradient(120% 50% at 50% 0%, #17283a 0%, var(--bg) 60%) no-repeat, var(--bg);
    font-family: system-ui, -apple-system, "Segoe UI", Roboto, sans-serif;
    line-height: 1.4; min-height: 100dvh;
    overscroll-behavior-y: none;
  }
  main {
    max-width: 1040px; margin: 0 auto;
    padding: calc(18px + env(safe-area-inset-top)) calc(18px + env(safe-area-inset-right))
             calc(40px + env(safe-area-inset-bottom)) calc(18px + env(safe-area-inset-left));
  }

  .i { width: 22px; height: 22px; flex: none; }
  button { font: inherit; color: inherit; cursor: pointer; -webkit-tap-highlight-color: transparent; touch-action: manipulation; }
  :focus-visible { outline: 3px solid var(--accent); outline-offset: 3px; }

  /* ---------- header ---------- */
  header { display: flex; justify-content: space-between; align-items: center; gap: 12px; }
  h1 { font-size: 1.5rem; font-weight: 650; letter-spacing: -0.01em; margin: 0; }
  h2 { font-size: 0.95rem; color: var(--muted); font-weight: 600; margin: 26px 0 12px; }

  .pill-btn {
    display: inline-flex; align-items: center; gap: 8px; min-height: 44px; padding: 0 16px;
    border-radius: 999px; font-size: 0.9rem; font-weight: 600; text-decoration: none;
    color: var(--text); background: var(--key); border: 1px solid var(--line);
    transition: background .12s, transform .08s;
  }
  .pill-btn:active { transform: scale(.96); background: var(--key-hi); }
  .pill-btn.primary { color: var(--on-accent); background: var(--accent); border-color: var(--accent); box-shadow: 0 6px 20px rgba(255,200,87,.2); }
  .pill-btn.primary:active { background: #f0b83f; }
  .tools { display: flex; flex-wrap: wrap; gap: 8px; margin-top: 14px; }

  #status {
    display: flex; align-items: center; gap: 10px; margin: 16px 0 0;
    padding: 9px 14px; border-radius: 999px; font-size: 0.88rem; color: var(--muted);
    background: rgba(26,39,50,.7); border: 1px solid var(--line); overflow-wrap: anywhere;
  }
  #status:empty { display: none; }
  #status::before { content: ""; flex: none; width: 9px; height: 9px; border-radius: 50%; background: var(--accent); }
  #status.err { color: var(--error); border-color: rgba(255,128,128,.5); }
  #status.err::before { background: var(--error); }

  #install-help {
    display: none; margin-top: 14px; background: var(--card);
    border: 1px solid var(--line); border-left: 4px solid var(--accent);
    border-radius: 16px; padding: 12px 16px;
  }
  #install-help.show { display: block; }
  #install-help p { margin: 0; }

  /* ---------- layout ---------- */
  /* One column on phones; lights + plant side by side on wider screens. */
  .layout { display: grid; grid-template-columns: 1fr; column-gap: 24px; }
  #lights { display: grid; grid-template-columns: repeat(auto-fill, minmax(280px, 1fr)); gap: 12px; }
  @media (min-width: 820px) {
    .layout { grid-template-columns: 1fr 310px; align-items: start; }
    .layout > aside { position: sticky; top: 20px; }
  }

  .device {
    background: var(--card); border: 1px solid var(--line);
    border-radius: 20px; padding: 16px;
    box-shadow: inset 0 1px 0 rgba(255,255,255,.05);
    transition: border-color .2s, box-shadow .2s;
  }
  .device.on {
    border-color: rgba(255,200,87,.5);
    box-shadow: inset 0 1px 0 rgba(255,255,255,.05), 0 10px 30px rgba(255,200,87,.08);
  }
  #lights .note { grid-column: 1 / -1; }
  .row { display: flex; align-items: center; justify-content: space-between; gap: 12px; }
  .name { font-weight: 600; }
  .ip { color: var(--muted); font-size: .82rem; }

  /* On / Off segmented switch */
  .seg { display: flex; padding: 3px; border-radius: 999px; background: var(--key); border: 1px solid var(--line); }
  .power {
    min-width: 54px; height: 38px; padding: 0 12px; border: 0; border-radius: 999px;
    background: none; color: var(--muted); font-weight: 600;
    transition: background .12s, color .12s;
  }
  .power.lit { background: var(--accent); color: var(--on-accent); }
  .power.lit[data-on="0"] { background: var(--key-hi); color: var(--text); }

  .controls { display: flex; align-items: center; gap: 12px; margin-top: 12px; color: var(--muted); }

  input[type=range] {
    -webkit-appearance: none; appearance: none; flex: 1; min-width: 0; height: 44px;
    background: transparent; accent-color: var(--accent);
  }
  input[type=range]::-webkit-slider-runnable-track { height: 8px; border-radius: 4px; background: var(--key-hi); }
  input[type=range]::-webkit-slider-thumb {
    -webkit-appearance: none; width: 26px; height: 26px; margin-top: -9px; border: 0; border-radius: 50%;
    background: var(--accent); box-shadow: 0 2px 8px rgba(0,0,0,.45);
  }
  input[type=range]::-moz-range-track { height: 8px; border-radius: 4px; background: var(--key-hi); }
  input[type=range]::-moz-range-thumb { width: 26px; height: 26px; border: 0; border-radius: 50%; background: var(--accent); }

  input[type=color] {
    -webkit-appearance: none; appearance: none; flex: none; width: 44px; height: 44px; padding: 0;
    border: 2px solid var(--line); border-radius: 50%; background: none; overflow: hidden; cursor: pointer;
  }
  input[type=color]::-webkit-color-swatch-wrapper { padding: 0; }
  input[type=color]::-webkit-color-swatch { border: 0; border-radius: 50%; }
  input[type=color]::-moz-color-swatch { border: 0; border-radius: 50%; }

  .device.offline { opacity: 0.55; }
  .device.offline .ip { color: var(--error); }

  /* ---------- extra controls (WLED / HyperHDR) ---------- */
  .more { margin-top: 12px; border-top: 1px solid var(--line); padding-top: 2px; }
  .more summary {
    display: flex; align-items: center; min-height: 44px; cursor: pointer; list-style: none;
    color: var(--muted); font-size: 0.88rem; font-weight: 600;
  }
  .more summary::-webkit-details-marker { display: none; }
  .more summary::after { content: "+"; margin-left: auto; font-size: 1.3rem; line-height: 1; }
  .more[open] summary::after { content: "\2212"; }
  .field, .toggle {
    display: flex; align-items: center; justify-content: space-between; gap: 12px;
    min-height: 44px; font-size: 0.9rem; color: var(--muted);
  }
  .toggle { color: var(--text); }
  .field select {
    flex: 1; max-width: 62%; min-width: 0; min-height: 40px; padding: 0 10px; border-radius: 12px;
    border: 1px solid var(--line); background: var(--key); color: var(--text); font: inherit;
  }
  .field input[type=range] { max-width: 62%; }
  .toggle input[type=checkbox] {
    -webkit-appearance: none; appearance: none; position: relative; flex: none; cursor: pointer;
    width: 46px; height: 28px; border-radius: 14px; background: var(--key-hi); transition: background .15s;
  }
  .toggle input[type=checkbox]::after {
    content: ""; position: absolute; top: 3px; left: 3px; width: 22px; height: 22px;
    border-radius: 50%; background: var(--text); transition: transform .15s;
  }
  .toggle input[type=checkbox]:checked { background: var(--accent); }
  .toggle input[type=checkbox]:checked::after { transform: translateX(18px); background: var(--on-accent); }
  .btns { display: flex; flex-wrap: wrap; gap: 8px; margin-top: 12px; }
  .pill-btn.small { min-height: 40px; padding: 0 14px; font-size: 0.85rem; }
  #hyper .note { margin-top: 10px; }

  /* ---------- plant card ---------- */
  .plant dl { display: grid; grid-template-columns: 1fr auto; gap: 8px 12px; margin: 0 0 12px; }
  .plant dt { color: var(--muted); }
  .plant dd { margin: 0; font-weight: 600; color: var(--ok); }

  .plant-id { margin-bottom: 10px; }
  .plant-status {
    display: flex; align-items: center; gap: 12px;
    padding: 12px 14px; border-radius: 16px; margin-bottom: 14px;
    background: color-mix(in srgb, var(--ok) 12%, transparent);
    border: 1px solid color-mix(in srgb, var(--ok) 32%, transparent);
  }
  .plant-status.warn {
    background: color-mix(in srgb, var(--accent) 12%, transparent);
    border-color: color-mix(in srgb, var(--accent) 34%, transparent);
  }
  .plant-status.err {
    background: color-mix(in srgb, var(--error) 12%, transparent);
    border-color: color-mix(in srgb, var(--error) 32%, transparent);
  }
  .plant-status .ps-icon { display: grid; place-items: center; width: 40px; height: 40px; border-radius: 50%; flex: none; color: var(--ok); background: color-mix(in srgb, var(--ok) 16%, transparent); }
  .plant-status.warn .ps-icon { color: var(--accent); background: color-mix(in srgb, var(--accent) 16%, transparent); }
  .plant-status.err .ps-icon { color: var(--error); background: color-mix(in srgb, var(--error) 16%, transparent); }
  .plant-status .ps-icon .i { width: 24px; height: 24px; }
  .plant-status .ps-label { font-weight: 700; font-size: 1rem; }
  .plant-status .ps-sub { font-size: 0.8rem; color: var(--muted); margin-top: 1px; }

  .moisture-bar-wrap { margin-bottom: 14px; }
  .moisture-bar-wrap .bar-label { display: flex; justify-content: space-between; font-size: 0.82rem; color: var(--muted); margin-bottom: 6px; }
  .moisture-bar-wrap .bar-label span { font-weight: 600; color: var(--text); }
  .moisture-bar { height: 10px; border-radius: 5px; background: var(--key-hi); overflow: hidden; }
  .moisture-bar-fill { height: 100%; border-radius: 5px; background: var(--ok); transition: width 0.4s ease; }
  .moisture-bar-fill.dry { background: var(--accent); }
  .moisture-bar-fill.low { background: var(--error); }
  .bar-hint { font-size: 0.8rem; color: var(--muted); margin-top: 6px; }
  .bar-hint.low { color: var(--error); }

  .plant-next { margin-top: 12px; padding-top: 12px; border-top: 1px solid var(--line); font-size: 0.82rem; color: var(--muted); display: flex; justify-content: space-between; align-items: center; gap: 8px; }
  .plant-next span { font-weight: 600; color: var(--text); text-align: right; }
  .plant-next .countdown-active { color: var(--ok); }
  .plant-next .countdown-sleeping { color: var(--muted); }
  .plant-foot { margin-top: 6px; font-size: 0.8rem; color: var(--muted); }

  .note { color: var(--muted); margin: 8px 0; }

  @media (hover: hover) and (pointer: fine) {
    .pill-btn:hover { background: var(--key-hi); }
    .pill-btn.primary:hover { background: #ffd06e; }
    .power:not(.lit):hover { color: var(--text); }
  }
  @media (prefers-reduced-motion: reduce) {
    * { scroll-behavior: auto !important; transition: none !important; }
    .pill-btn:active { transform: none; }
  }
</style>
</head>
<body>

<svg width="0" height="0" style="position:absolute" aria-hidden="true" focusable="false">
  <defs>
    <symbol id="i-laptop" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><rect x="4" y="5" width="16" height="11" rx="2"/><path d="M2 20h20"/></symbol>
    <symbol id="i-search" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="11" cy="11" r="6.5"/><path d="M20 20l-4.5-4.5"/></symbol>
    <symbol id="i-install" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M12 4v11M7.5 10.5L12 15l4.5-4.5M5 20h14"/></symbol>
    <symbol id="i-sun" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="4"/><path d="M12 3v2M12 19v2M3 12h2M19 12h2M5.6 5.6l1.4 1.4M17 17l1.4 1.4M5.6 18.4L7 17M17 7l1.4-1.4"/></symbol>
    <symbol id="i-drop" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M12 3c4 5 6 8 6 11a6 6 0 11-12 0c0-3 2-6 6-11z"/></symbol>
    <symbol id="i-leaf" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M20 4C10 4 5 9 5 15c0 1.500.400 3 1 4 1 .600 2.500 1 4 1 6 0 10-5 10-16zM5 20c3-5 6-8 10-11"/></symbol>
    <symbol id="i-sprout" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M12 20v-8M12 12c0-4-3-6-7-6 0 4 3 6 7 6zM12 14c0-3 2-5 6-5 0 3-2 5-6 5z"/></symbol>
  </defs>
</svg>

<main>
  <header>
    <h1>Home hub</h1>
    <a class="pill-btn primary" href="/laptop"><svg class="i" aria-hidden="true"><use href="#i-laptop"/></svg>Laptop</a>
  </header>
  <div class="tools">
    <button class="pill-btn" onclick="scan()"><svg class="i" aria-hidden="true"><use href="#i-search"/></svg>Find devices</button>
    <button class="pill-btn" id="installBtn" onclick="install()"><svg class="i" aria-hidden="true"><use href="#i-install"/></svg>Install app</button>
  </div>
  <div id="install-help" role="region" aria-label="How to install"></div>
  <p id="status" role="status" aria-live="polite"></p>

  <div class="layout">
    <section>
      <h2>Lights</h2>
      <div id="lights"><p class="note">Looking for lights…</p></div>
      <div id="hyper-wrap" hidden>
        <h2>HyperHDR</h2>
        <div id="hyper"></div>
      </div>
    </section>
    <aside>
      <h2>Plant</h2>
      <div id="plant" class="device plant"><p class="note">Loading…</p></div>
    </aside>
  </div>
</main>

<script>
  // ---------- app install (manifest + icon, built here so the hub serves one page) ----------

  const ICON_SVG = '<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 512 512">' +
    '<rect width="512" height="512" fill="#0f1820"/>' +
    '<path d="M150 270 256 176 362 270V380H150z" fill="#ffc857"/>' +
    '<rect x="232" y="312" width="48" height="68" rx="4" fill="#0f1820"/></svg>';
  const ICON_URL = 'data:image/svg+xml,' + encodeURIComponent(ICON_SVG);

  try {
    const manifest = {
      name: 'Home hub', short_name: 'Home hub',
      start_url: location.origin + '/', scope: location.origin + '/',
      display: 'standalone', background_color: '#0f1820', theme_color: '#0f1820',
      icons: [
        { src: ICON_URL, sizes: 'any', type: 'image/svg+xml', purpose: 'any' },
        { src: ICON_URL, sizes: 'any', type: 'image/svg+xml', purpose: 'maskable' }
      ]
    };
    document.getElementById('manifest').href =
      URL.createObjectURL(new Blob([JSON.stringify(manifest)], { type: 'application/manifest+json' }));
  } catch (e) {}

  const isStandalone = matchMedia('(display-mode: standalone)').matches || navigator.standalone === true;
  const isIOS = /iPhone|iPad|iPod/.test(navigator.userAgent) ||
                (navigator.platform === 'MacIntel' && navigator.maxTouchPoints > 1);
  const isAndroid = /Android/.test(navigator.userAgent);
  const isEdge = /Edg\//.test(navigator.userAgent);
  let installPrompt = null;

  if (isStandalone) document.getElementById('installBtn').hidden = true;

  // Chrome and Edge only send this on a secure (https) page.
  addEventListener('beforeinstallprompt', (e) => { e.preventDefault(); installPrompt = e; });
  addEventListener('appinstalled', () => { document.getElementById('installBtn').hidden = true; });

  async function install() {
    if (installPrompt) {
      installPrompt.prompt();
      await installPrompt.userChoice;
      installPrompt = null;
      return;
    }
    let steps;
    if (isIOS)          steps = 'Tap the Share button in Safari, then Add to Home Screen.';
    else if (isAndroid) steps = 'In Chrome, open the ⋮ menu, then Install app (or Add to Home screen).';
    else if (isEdge)    steps = 'In Edge, open the ⋯ menu, then Apps, then Install this site as an app.';
    else                steps = 'In Chrome, open the ⋮ menu, then Cast, save and share, then Install page as app.';
    const box = document.getElementById('install-help');
    box.innerHTML = '<p></p>';
    box.firstChild.textContent = steps;
    box.classList.toggle('show');
  }

  // ---------- small helpers ----------

  function showStatus(text, isError) {
    const el = document.getElementById('status');
    el.textContent = text;
    el.className = isError ? 'err' : '';
  }

  async function api(path) {
    const response = await fetch(path);
    if (!response.ok) throw new Error(await response.text());
    return response;
  }

  // ---------- one card per light ----------
  // kind: 'wiz' or 'wled'.  WiZ brightness is 10–100, WLED is 1–255.

  // Dim a card and say so when its device stops answering.
  function setOnline(card, ip, ok) {
    card.classList.toggle('offline', !ok);
    card.querySelector('.ip').textContent = ok ? ip : ip + ' · not responding';
  }

  // WiZ card. The hub can only fire UDP at a bulb, so after every change the
  // card asks the bulb for its real state and shows that.
  function lightCard(kind, ip, name) {
    const card = document.createElement('div');
    card.className = 'device';
    card.innerHTML = `
      <div class="row">
        <div><div class="name"></div><div class="ip"></div></div>
        <div class="seg" role="group" aria-label="Power">
          <button class="power" data-on="1">On</button>
          <button class="power" data-on="0">Off</button>
        </div>
      </div>
      <div class="controls">
        <svg class="i" aria-hidden="true"><use href="#i-sun"/></svg>
        <input type="range" aria-label="Brightness" min="10" max="100" value="100">
        <input type="color" value="#ffffff" aria-label="Colour">
      </div>`;

    card.querySelector('.name').textContent = name;
    card.querySelector('.ip').textContent = ip;
    const bri = card.querySelector('input[type=range]');
    const colour = card.querySelector('input[type=color]');

    const showPower = (on) => {
      card.querySelectorAll('.power').forEach(b => b.classList.toggle('lit', (b.dataset.on === '1') === on));
      card.classList.toggle('on', on);
    };

    async function readState(loud) {
      try {
        const j = await (await api(`/api/wiz?ip=${ip}&get=state`)).json();
        const r = j.result || {};
        setOnline(card, ip, true);
        if (typeof r.state === 'boolean') showPower(r.state);
        if (num(r.dimming) != null) bri.value = Math.max(10, r.dimming);
        if (num(r.r) != null && num(r.g) != null && num(r.b) != null && (r.r || r.g || r.b)) {
          colour.value = rgbToHex([r.r, r.g, r.b]);
        }
      } catch (e) {
        setOnline(card, ip, false);
        if (loud) showStatus(`${name} didn’t confirm the change. Check it’s powered and on IOT_NET.`, true);
      }
    }

    const send = (setting) =>
      api(`/api/wiz?ip=${ip}&${setting}`)
        .then(() => { showStatus(''); setTimeout(() => readState(true), 800); })
        .catch(() => showStatus(`${name} didn’t respond. Check it’s powered and on IOT_NET.`, true));

    card.querySelectorAll('.power').forEach(button => {
      button.onclick = () => { showPower(button.dataset.on === '1'); send('on=' + button.dataset.on); };
    });
    bri.onchange = (e) => send('bri=' + e.target.value);
    colour.onchange = (e) => send('color=' + e.target.value.slice(1));

    card._refresh = () => readState(false);
    readState(false);
    return card;
  }

  // ---------- helpers for WLED + HyperHDR ----------

  async function post(path, obj) {
    const response = await fetch(path, {
      method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(obj)
    });
    if (!response.ok) throw new Error(await response.text());
    return response;
  }
  function hexToRgb(h) { const n = parseInt(h.slice(1), 16); return [(n >> 16) & 255, (n >> 8) & 255, n & 255]; }
  function rgbToHex(c) { return '#' + c.map(v => Math.max(0, Math.min(255, v | 0)).toString(16).padStart(2, '0')).join(''); }
  function fillSelect(sel, items, placeholder) {
    sel.replaceChildren();
    if (placeholder) { const o = el('option', null, placeholder); o.value = ''; sel.append(o); }
    items.forEach(([value, label]) => { const o = el('option', null, label); o.value = value; sel.append(o); });
  }

  // ---------- WLED card: power, brightness, colour, effect, palette, speed, intensity, presets ----------

  function wledCard(ip, name) {
    const card = document.createElement('div');
    card.className = 'device';
    card.innerHTML = `
      <div class="row">
        <div><div class="name"></div><div class="ip"></div></div>
        <div class="seg" role="group" aria-label="Power">
          <button class="power" data-on="1">On</button>
          <button class="power" data-on="0">Off</button>
        </div>
      </div>
      <div class="controls">
        <svg class="i" aria-hidden="true"><use href="#i-sun"/></svg>
        <input type="range" data-k="bri" aria-label="Brightness" min="1" max="255" value="128">
        <input type="color" data-k="col" value="#ffffff" aria-label="Colour">
      </div>
      <details class="more">
        <summary>Effects &amp; presets</summary>
        <label class="field"><span>Effect</span><select data-k="fx"></select></label>
        <label class="field"><span>Palette</span><select data-k="pal"></select></label>
        <label class="field"><span>Preset</span><select data-k="ps"></select></label>
        <label class="field"><span>Speed</span><input type="range" data-k="sx" min="0" max="255" value="128"></label>
        <label class="field"><span>Intensity</span><input type="range" data-k="ix" min="0" max="255" value="128"></label>
      </details>`;
    card.querySelector('.name').textContent = name;
    card.querySelector('.ip').textContent = ip;

    const q = (k) => card.querySelector('[data-k=' + k + ']');
    const url = `/api/wled?ip=${ip}`;
    let state = null, listsLoaded = false;

    const send = (obj) =>
      post(url, obj).then(() => showStatus(''))
        .catch(() => showStatus(`${name} didn’t respond. Check it’s powered and the IP in the hub code is right.`, true));

    const showPower = (on) => {
      card.querySelectorAll('.power').forEach(b => b.classList.toggle('lit', (b.dataset.on === '1') === on));
      card.classList.toggle('on', on);
    };

    // Copy WLED's current state onto the controls.
    function apply() {
      if (!state) return;
      const seg = (state.seg && state.seg[0]) || {};
      showPower(!!state.on);
      if (num(state.bri) != null) q('bri').value = state.bri;
      if (seg.col && seg.col[0]) q('col').value = rgbToHex(seg.col[0]);
      if (num(seg.sx) != null) q('sx').value = seg.sx;
      if (num(seg.ix) != null) q('ix').value = seg.ix;
      if (num(seg.fx) != null) q('fx').value = seg.fx;
      if (num(seg.pal) != null) q('pal').value = seg.pal;
      q('ps').value = state.ps > 0 ? state.ps : '';
    }

    async function readState() {
      try { state = await (await api(url + '&get=state')).json(); setOnline(card, ip, true); apply(); }
      catch (e) { setOnline(card, ip, false); }
    }

    // Effect / palette / preset lists are big, so load them only when the section is opened.
    async function loadLists() {
      if (listsLoaded) return;
      listsLoaded = true;
      try {
        const fx = await (await api(url + '&get=effects')).json();
        fillSelect(q('fx'), fx.map((n, i) => [i, n]).filter(p => !/^(RSVD|-)/.test(p[1])));
        const pal = await (await api(url + '&get=palettes')).json();
        fillSelect(q('pal'), pal.map((n, i) => [i, n]));
      } catch (e) { listsLoaded = false; }
      try {
        const ps = await (await api(url + '&get=presets')).json();
        const items = Object.entries(ps).filter(([id, p]) => id !== '0' && p && p.n).map(([id, p]) => [id, p.n]);
        fillSelect(q('ps'), items, items.length ? 'Choose a preset…' : 'No presets saved');
      } catch (e) { fillSelect(q('ps'), [], 'Presets unavailable'); }
      apply();
    }
    card.querySelector('details').addEventListener('toggle', (e) => { if (e.target.open) loadLists(); });

    card.querySelectorAll('.power').forEach(b => {
      b.onclick = () => { const on = b.dataset.on === '1'; showPower(on); send({ on: on }); };
    });
    q('bri').onchange = (e) => send({ bri: +e.target.value });
    q('col').onchange = (e) => send({ on: true, seg: [{ col: [hexToRgb(e.target.value)] }] });
    q('fx').onchange  = (e) => send({ on: true, seg: [{ fx: +e.target.value }] });
    q('pal').onchange = (e) => send({ seg: [{ pal: +e.target.value }] });
    q('sx').onchange  = (e) => send({ seg: [{ sx: +e.target.value }] });
    q('ix').onchange  = (e) => send({ seg: [{ ix: +e.target.value }] });
    q('ps').onchange  = (e) => { if (e.target.value !== '') send({ ps: +e.target.value }).then(() => setTimeout(readState, 600)); };

    card._refresh = readState;
    readState();
    return card;
  }

  // ---------- HyperHDR card: LED output, brightness, colour, effects, HDR, components ----------

  const HYPER_PRIORITY = 50;   // our colours/effects sit at this priority; "Back to video" clears it

  function hyperCard(box, info) {
    box.className = 'device';
    box.innerHTML = `
      <div class="row">
        <div><div class="name"></div><div class="ip"></div></div>
        <div class="seg" role="group" aria-label="LED output">
          <button class="power" data-on="1">On</button>
          <button class="power" data-on="0">Off</button>
        </div>
      </div>
      <div class="controls">
        <svg class="i" aria-hidden="true"><use href="#i-sun"/></svg>
        <input type="range" data-k="bri" aria-label="Brightness" min="0" max="100" value="100">
        <input type="color" data-k="col" value="#ff8800" aria-label="Static colour">
      </div>
      <div class="btns">
        <button class="pill-btn small" data-a="clear">Back to video</button>
        <button class="pill-btn small" data-a="clearall">Clear all</button>
      </div>
      <details class="more">
        <summary>Effects &amp; components</summary>
        <label class="field"><span>Effect</span><select data-k="fx"></select></label>
        <label class="toggle"><span>HDR tone mapping</span><input type="checkbox" data-k="hdr"></label>
        <div data-k="comps"></div>
      </details>
      <p class="note" data-k="msg" hidden></p>`;
    box.querySelector('.name').textContent = info.name;
    box.querySelector('.ip').textContent = info.ip;

    const q = (k) => box.querySelector('[data-k=' + k + ']');
    const rpc = (cmd) => post('/api/hyperhdr', cmd).then(r => r.json());
    const run = (cmd) =>
      rpc(cmd).then(j => { if (j.success === false) throw new Error(j.error || 'failed'); showStatus(''); return j; })
        .catch(() => showStatus(`${info.name} didn’t accept that. Check HyperHDR is running and API authentication is off.`, true));

    const showPower = (on) => box.querySelectorAll('.power')
      .forEach(b => b.classList.toggle('lit', (b.dataset.on === '1') === on));

    function setComponent(name, enabled) {
      return run({ command: 'componentstate', componentstate: { component: name, state: enabled } });
    }

    async function refresh() {
      try {
        const j = await rpc({ command: 'serverinfo' });
        const d = j.info || {};
        q('msg').hidden = true;

        const comps = d.components || [];
        const led = comps.find(c => c.name === 'LEDDEVICE');
        if (led) showPower(!!led.enabled);

        const adj = d.adjustment && d.adjustment[0];
        if (adj && num(adj.brightness) != null) q('bri').value = adj.brightness;

        if (d.effects) {
          const names = d.effects.map(e => e.name).sort();
          fillSelect(q('fx'), names.map(n => [n, n]), 'Choose an effect…');
        }
        if ('videomodehdr' in d) q('hdr').checked = !!d.videomodehdr;

        const list = q('comps');
        list.replaceChildren();
        comps.filter(c => c.name !== 'ALL').forEach(c => {
          const row = el('label', 'toggle');
          const box2 = document.createElement('input');
          box2.type = 'checkbox'; box2.checked = !!c.enabled;
          box2.onchange = () => setComponent(c.name, box2.checked).then(() => { if (c.name === 'LEDDEVICE') showPower(box2.checked); });
          row.append(el('span', null, humanize(c.name)), box2);
          list.append(row);
        });
      } catch (e) {
        const m = q('msg');
        m.textContent = 'HyperHDR isn’t answering. Check it’s running and the IP in the hub code is right.';
        m.hidden = false;
      }
    }

    box.querySelectorAll('.power').forEach(b => {
      b.onclick = () => { const on = b.dataset.on === '1'; showPower(on); setComponent('LEDDEVICE', on); };
    });
    q('bri').onchange = (e) => run({ command: 'adjustment', adjustment: { brightness: +e.target.value } });
    q('col').onchange = (e) => run({ command: 'color', color: hexToRgb(e.target.value), priority: HYPER_PRIORITY, origin: 'Home hub' });
    q('fx').onchange  = (e) => { if (e.target.value) run({ command: 'effect', effect: { name: e.target.value }, priority: HYPER_PRIORITY, origin: 'Home hub' }); };
    q('hdr').onchange = (e) => run({ command: 'videomodehdr', HDR: e.target.checked ? 1 : 0 });
    box.querySelector('[data-a=clear]').onclick    = () => run({ command: 'clear', priority: HYPER_PRIORITY });
    box.querySelector('[data-a=clearall]').onclick = () => run({ command: 'clearall' });
    box.querySelector('details').addEventListener('toggle', (e) => { if (e.target.open) refresh(); });

    refresh();
    setInterval(refresh, 60000);   // keep the switches in step with HyperHDR itself
  }

  // ---------- load the device list ----------

  let hyperStarted = false;

  async function loadLights() {
    const box = document.getElementById('lights');
    try {
      const devices = await (await api('/api/devices')).json();
      box.innerHTML = '';
      devices.wled.forEach(d => box.append(wledCard(d.ip, d.name)));
      devices.wiz.forEach((ip, i) => box.append(lightCard('wiz', ip, 'WiZ light ' + (i + 1))));

      if (box.children.length === 0) {
        box.innerHTML = '<p class="note">No lights found. Add your WLED devices in the hub code, or check WiZ bulbs are on IOT_NET, then tap Find devices.</p>';
      }

      if (devices.hyperhdr && !hyperStarted) {
        hyperStarted = true;
        document.getElementById('hyper-wrap').hidden = false;
        hyperCard(document.getElementById('hyper'), devices.hyperhdr);
      }
    } catch (e) {
      showStatus('Can’t reach the hub. Check your phone is on IOT_NET.', true);
    }
  }

  async function scan() {
    showStatus('Searching for devices…');
    try { await api('/api/scan'); showStatus(''); }
    catch (e) { showStatus('Search failed. Try again in a moment.', true); }
    loadLights();
  }

  // ---------- plant monitor ----------
  // Turns the sensor's readings into plain-language messages.
  // Unknown JSON is still shown as a simple list; anything else as plain text.

  const DRY_BELOW_PERCENT = 35;     // soil bar turns amber under this
  const LOW_BATTERY_PERCENT = 20;   // battery bar turns red at or under this

  // Timing for the "awake / resting" countdown. Restarted only when the
  // sensor sends a new reading, so a repeated old reading doesn't reset it.
  let plantTiming = { sample: null, remaining: null, t0: 0, active: 0, sleep: 0 };
  let lastPlant = null;   // last reading received, kept while the sensor is asleep

  function el(tag, cls, text) {
    const node = document.createElement(tag);
    if (cls) node.className = cls;
    if (text != null) node.textContent = text;
    return node;
  }

  function icon(id) {
    const ns = 'http://www.w3.org/2000/svg';
    const svg = document.createElementNS(ns, 'svg');
    svg.setAttribute('class', 'i');
    svg.setAttribute('aria-hidden', 'true');
    const use = document.createElementNS(ns, 'use');
    use.setAttribute('href', '#' + id);
    svg.append(use);
    return svg;
  }

  function num(v) { return (typeof v === 'number' && isFinite(v)) ? v : null; }

  function humanize(key) {
    const s = String(key).replace(/_/g, ' ').toLowerCase();
    return s.charAt(0).toUpperCase() + s.slice(1);
  }

  // "3:45 PM", or "Mon 3:45 PM" if it isn't today.
  function clockTime(ms) {
    const d = new Date(ms);
    const t = d.toLocaleTimeString([], { hour: 'numeric', minute: '2-digit' });
    return d.toDateString() === new Date().toDateString()
      ? t : d.toLocaleDateString([], { weekday: 'short' }) + ' ' + t;
  }

  function fmtDuration(sec) {
    sec = Math.max(0, Math.round(sec));
    if (sec < 60) return sec + ' s';
    const m = Math.floor(sec / 60), s = sec % 60;
    if (m < 60) return s ? m + ' min ' + s + ' s' : m + ' min';
    const h = Math.floor(m / 60), mm = m % 60;
    return mm ? h + ' h ' + mm + ' min' : h + ' h';
  }

  // What the big message at the top of the card says.
  function plantState(d) {
    const pct = num(d.soil_percent);
    const code = String(d.plant_status || '').toUpperCase();

    if (d.watering_required === true) {
      return { cls: 'warn', icon: 'i-drop', label: 'Needs water',
               sub: pct != null ? 'The soil is dry (' + Math.round(pct) + '%). Give the plant a drink.'
                                : 'The soil is dry. Give the plant a drink.' };
    }
    if (code === '' || code === 'OK' || code === 'GOOD' || code === 'HEALTHY') {
      return { cls: '', icon: 'i-leaf', label: 'Looking good', sub: 'The plant has enough water.' };
    }
    if (code === 'CHECK_SOIL') {
      return { cls: 'warn', icon: 'i-search', label: 'Check the soil',
               sub: 'Take a quick look to see if it needs water.' };
    }
    return { cls: 'warn', icon: 'i-sprout', label: humanize(code), sub: '' };
  }

  function barRow(label, pct, fillClass, hint, hintIsLow) {
    const value = Math.max(0, Math.min(100, Math.round(pct)));
    const wrap = el('div', 'moisture-bar-wrap');

    const top = el('div', 'bar-label');
    top.append(label, el('span', null, value + '%'));

    const bar = el('div', 'moisture-bar');
    bar.setAttribute('role', 'progressbar');
    bar.setAttribute('aria-label', label);
    bar.setAttribute('aria-valuemin', '0');
    bar.setAttribute('aria-valuemax', '100');
    bar.setAttribute('aria-valuenow', String(value));

    const fill = el('div', 'moisture-bar-fill' + (fillClass ? ' ' + fillClass : ''));
    fill.style.width = value + '%';
    bar.append(fill);

    wrap.append(top, bar);
    if (hint) wrap.append(el('div', 'bar-hint' + (hintIsLow ? ' low' : ''), hint));
    return wrap;
  }

  function renderPlant(box, d, offline) {
    const parts = [];

    if (d.device) parts.push(el('div', 'ip plant-id', 'Sensor ' + d.device));
    if (offline) parts.push(el('p', 'note', 'The sensor isn’t answering right now (it may be asleep). Showing its last reading.'));

    // 1. Big message
    const state = plantState(d);
    const status = el('div', 'plant-status' + (state.cls ? ' ' + state.cls : ''));
    const words = el('div');
    words.append(el('div', 'ps-label', state.label));
    if (state.sub) words.append(el('div', 'ps-sub', state.sub));
    const badge = el('div', 'ps-icon');
    badge.append(icon(state.icon));
    status.append(badge, words);
    parts.push(status);

    // 2. Soil moisture
    const soil = num(d.soil_percent);
    if (soil != null) {
      const dry = d.watering_required === true || soil < DRY_BELOW_PERCENT;
      parts.push(barRow('Soil moisture', soil, dry ? 'dry' : '', '', false));
    } else {
      parts.push(el('p', 'note', 'No soil reading yet.'));
    }

    // 3. Battery
    const battery = num(d.battery_percent);
    if (battery != null) {
      const low = battery <= LOW_BATTERY_PERCENT;
      parts.push(barRow('Battery', battery, low ? 'low' : '',
        low ? 'Battery is low. Recharge it soon so the sensor keeps reporting.' : '', low));
    }

    // 4. Air readings, only if the sensor actually sent them
    const temp = num(d.temperature), humid = num(d.humidity);
    if (temp != null || humid != null) {
      const list = el('dl');
      if (temp != null)  list.append(el('dt', null, 'Temperature'),  el('dd', null, (Math.round(temp * 10) / 10) + ' °C'));
      if (humid != null) list.append(el('dt', null, 'Air humidity'), el('dd', null, Math.round(humid) + '%'));
      parts.push(list);
    }

    if (d.sensor_valid === false) {
      parts.push(el('p', 'note', 'The sensor reported a problem, so these numbers may be off.'));
    }

    // 5. Awake / resting countdown
    const remaining = num(d.server_active_seconds_remaining);
    const sleep = num(d.sleep_cycle_seconds);
    if (plantTiming.sample !== d.sample || plantTiming.remaining !== remaining || !plantTiming.t0) {
      plantTiming = { sample: d.sample, remaining: remaining, t0: Date.now(),
                      active: remaining || 0, sleep: sleep || 0 };
    }
    if (remaining != null || sleep != null) {
      const next = el('div', 'plant-next');
      const label = el('div'); label.id = 'pn-label';
      const time = el('span'); time.id = 'pn-time';
      next.append(label, time);
      const foot = el('div', 'plant-foot'); foot.id = 'pn-foot';
      parts.push(next, foot);
    }

    box.replaceChildren(...parts);
    tickPlant();
  }

  // Runs every second so the countdown moves between refreshes.
  // The sensor is online for `active` seconds, then asleep for `sleep` seconds.
  function tickPlant() {
    const label = document.getElementById('pn-label');
    const time = document.getElementById('pn-time');
    const foot = document.getElementById('pn-foot');
    if (!label || !time || !foot || !plantTiming.t0) return;

    const elapsed = (Date.now() - plantTiming.t0) / 1000;
    const awake = plantTiming.active, cycle = plantTiming.active + plantTiming.sleep;
    const backAt = clockTime(plantTiming.t0 + cycle * 1000);

    if (elapsed < awake) {
      label.textContent = 'Sensor is online';
      time.textContent = 'Sleeps in ' + fmtDuration(awake - elapsed);
      time.className = 'countdown-active';
      foot.textContent = 'Then it will be back online around ' + backAt + '.';
    } else if (elapsed < cycle) {
      label.textContent = 'Sensor is asleep';
      time.textContent = 'Online in ' + fmtDuration(cycle - elapsed);
      time.className = 'countdown-sleeping';
      foot.textContent = 'Back online around ' + backAt + '.';
    } else {
      label.textContent = 'Sensor should be online';
      time.textContent = 'Checking…';
      time.className = 'countdown-sleeping';
      foot.textContent = 'Waiting for it to answer. This can take a minute.';
    }
  }

  async function loadPlant() {
    const box = document.getElementById('plant');
    try {
      const text = await (await api('/api/plant')).text();

      let data = null;
      try { data = JSON.parse(text); } catch (e) {}

      if (data && typeof data === 'object' && ('soil_percent' in data || 'plant_status' in data)) {
        lastPlant = data;
        renderPlant(box, data, false);
      } else if (data && typeof data === 'object') {
        // Unfamiliar readings: show each one with a readable name.
        const list = document.createElement('dl');
        for (const [key, value] of Object.entries(data)) {
          list.append(el('dt', null, humanize(key)), el('dd', null, value === null ? '–' : String(value)));
        }
        box.replaceChildren(list);
      } else {
        const plain = new DOMParser().parseFromString(text, 'text/html').body.textContent;
        box.textContent = plain.trim() || 'No readings yet.';
      }
    } catch (e) {
      if (lastPlant) {
        renderPlant(box, lastPlant, true);   // sensor is asleep: keep showing the last reading
      } else {
        box.innerHTML = '<p class="note">Plant monitor isn’t set up or isn’t responding. Set PLANT_URL in the hub code.</p>';
      }
    }
  }

  loadLights();
  loadPlant();
  // keep every light card in step with the real device (also catches changes made elsewhere)
  setInterval(() => document.querySelectorAll('#lights .device').forEach(c => c._refresh && c._refresh()), 30000);
  setInterval(loadPlant, 30000);   // refresh plant readings every 30 s
  setInterval(tickPlant, 1000);    // move the countdown every second
</script>
</body>
</html>
)rawliteral";