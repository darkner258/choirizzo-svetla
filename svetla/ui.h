// Vygenerovano z web/*.html - webove stranky ovladace
#pragma once
#include <pgmspace.h>
const char INDEX_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="cs">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1, maximum-scale=1, user-scalable=no">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
<meta name="mobile-web-app-capable" content="yes">
<title>Světla</title>
<style>
  :root {
    --bg:#16161a; --panel:#222228; --line:#34343c; --text:#f2f2f5; --muted:#8c8c99;
    --accent:#3d7bff; --ok:#38c172; --warn:#ffb020; --bad:#ff4d4d;
    --gap:10px; --r:12px;
  }
  * { box-sizing:border-box; -webkit-tap-highlight-color:transparent; }
  html,body { margin:0; height:100%; background:var(--bg); color:var(--text);
    font:16px/1.2 -apple-system, "SF Pro Text", "Segoe UI", Roboto, sans-serif;
    -webkit-user-select:none; user-select:none; overscroll-behavior:none; touch-action:manipulation;
    -webkit-touch-callout:none; -webkit-text-size-adjust:100%; }
  body { display:flex; flex-direction:column; padding:var(--gap); gap:var(--gap); }
  /* on the iPad the board never scrolls, bounces or zooms: it is pinned to the screen
     (a phone in portrait keeps scrolling, the board does not fit there) */
  @media (min-width: 821px) {
    html { position:fixed; inset:0; overflow:hidden; }
    body { position:fixed; inset:0; overflow:hidden; }
  }
  button { -webkit-touch-callout:none; }

  header { display:flex; align-items:center; gap:14px; padding:0 4px; min-height:36px; }
  header h1 { font-size:20px; margin:0; font-weight:700; letter-spacing:.02em; }
  .tab { background:var(--panel); border:1px solid var(--line); color:var(--muted); border-radius:999px;
    padding:7px 16px; font:inherit; font-size:15px; font-weight:600; }
  .tab.on { background:var(--text); color:#111; border-color:var(--text); }
  .status { margin-left:auto; display:flex; align-items:center; gap:10px; color:var(--muted); font-size:14px; }
  .pill { padding:4px 10px; border-radius:999px; background:var(--panel); border:1px solid var(--line); }
  .pill.ok { color:var(--ok); } .pill.warn { color:var(--warn); } .pill.bad { color:var(--bad); }

  /* song bar */
  .songBar { display:flex; align-items:center; gap:8px; min-width:0; }
  .songBar button { background:var(--panel); border:1px solid var(--line); color:var(--text); font:inherit;
    border-radius:10px; height:40px; cursor:pointer; }
  .songBar .nav { width:48px; font-size:18px; }
  .songBar .nav:disabled { opacity:.3; }
  #songBtn { padding:0 14px; font-size:17px; font-weight:700; max-width:42vw; white-space:nowrap; overflow:hidden;
    text-overflow:ellipsis; display:flex; align-items:center; gap:8px; }
  #songBtn .sub { color:var(--muted); font-weight:500; font-size:14px; }
  .songBar .tab { height:40px; }
  #nextName { color:var(--muted); font-size:14px; max-width:16vw; white-space:nowrap; overflow:hidden; text-overflow:ellipsis; }
  #songBtn { max-width:30vw; }

  /* effect speed */
  .speed { display:grid; grid-template-columns:repeat(4, minmax(0,1fr)); gap:6px; height:46px; flex:none; }
  .speed .btn { background:#2c2c36; font-size:17px; font-weight:700; color:var(--muted); }
  .speed .btn.on { background:var(--accent); color:#fff; }
  .speedLbl { color:var(--muted); font-size:13px; text-align:center; margin-bottom:-4px; }

  /* lost connection */
  #lost { position:fixed; left:0; right:0; top:0; z-index:20; display:none; background:var(--bad); color:#fff;
    font-size:22px; font-weight:800; text-align:center; padding:14px 10px; box-shadow:0 4px 30px rgba(255,0,0,.5); }
  #lost small { display:block; font-size:15px; font-weight:500; opacity:.9; margin-top:2px; }
  #lost.show { display:block; animation:pulse 1.2s infinite; }

  /* song picker */
  #picker { position:fixed; inset:0; background:var(--bg); z-index:8; display:none; flex-direction:column;
    padding:var(--gap); gap:var(--gap); }
  #picker.show { display:flex; }
  #picker .top { display:flex; align-items:center; gap:12px; padding:0 4px; min-height:40px; }
  #picker h2 { margin:0; font-size:20px; }
  #picker .top #pickerClose { margin-left:auto; }
  .navMode { display:flex; gap:6px; margin-left:18px; }
  .navMode .tab { height:40px; }
  .navMode.hidden { display:none; }
  #cards { flex:1; min-height:0; overflow-y:auto; display:grid; gap:var(--gap);
    grid-template-columns:repeat(5, minmax(0,1fr)); align-content:start; }
  .card { background:var(--panel); border:1px solid var(--line); border-radius:var(--r); color:var(--text); font:inherit;
    text-align:left; padding:10px 12px 18px; position:relative; height:110px; display:flex; flex-direction:column; gap:4px; cursor:pointer; }
  .card .no { color:var(--muted); font-size:13px; }
  .card .nm { font-size:18px; font-weight:700; line-height:1.15; overflow:hidden; display:-webkit-box;
    -webkit-line-clamp:2; -webkit-box-orient:vertical; }
  .card .bp { color:var(--muted); font-size:14px; margin-top:auto; }
  .card .dots { position:absolute; left:12px; right:12px; bottom:9px; height:6px; border-radius:3px; }
  .card.on { border-color:#fff; box-shadow:inset 0 0 0 2px #fff; }
  .card.none { color:var(--muted); justify-content:center; text-align:center; }
  .card.rest { opacity:.8; }
  .cardsHead { grid-column:1 / -1; color:var(--muted); font-size:14px; text-transform:uppercase; letter-spacing:.06em;
    padding:10px 4px 0; align-self:end; }
  .btn .sub { position:absolute; left:8px; right:8px; top:8px; font-size:13px; font-weight:500; opacity:.75;
    white-space:nowrap; overflow:hidden; text-overflow:ellipsis; }

  .view { flex:1; min-height:0; }
  .hidden { display:none !important; }

  #viewCtl { display:grid; gap:var(--gap); grid-template-columns: minmax(0,1fr) 110px 260px; }
  .panel { background:var(--panel); border:1px solid var(--line); border-radius:var(--r); padding:var(--gap); min-height:0; }

  /* looks + effects */
  #looksPanel { display:flex; flex-direction:column; }
  .grid { display:grid; gap:var(--gap); grid-template-columns:repeat(4, minmax(0,1fr)); flex:1; min-height:0;
    grid-auto-rows:minmax(72px,1fr); overflow-y:auto; align-content:stretch; }
  .btn .dots { position:absolute; left:10px; right:10px; bottom:9px; height:6px; border-radius:3px; }
  .btn { border:0; border-radius:10px; color:#fff; font:inherit; font-size:18px; font-weight:600; cursor:pointer;
    display:flex; align-items:center; justify-content:center; text-align:center; padding:6px;
    position:relative; transition:transform .06s, box-shadow .12s, filter .12s; min-height:0; }
  .btn:active { transform:scale(.97); }
  .look { box-shadow:inset 0 0 0 1px rgba(255,255,255,.12); filter:saturate(.85) brightness(.8); }
  .look { text-shadow:0 1px 3px rgba(0,0,0,.75), 0 0 8px rgba(0,0,0,.5); }   /* readable on two-colour looks */
  .look.darkText { text-shadow:0 0 6px rgba(255,255,255,.7); }
  /* ring drawn inside the button, so the edge of the panel never cuts it off */
  .look.on { filter:none; box-shadow:inset 0 0 0 4px #fff, inset 0 0 18px rgba(255,255,255,.35); }
  .fx { background:#3a3a46; }

  /* brightness slider */
  #brightPanel { display:flex; flex-direction:column; align-items:center; gap:8px; }
  #brightVal { font-size:20px; font-weight:700; font-variant-numeric:tabular-nums; }
  #track { position:relative; flex:1; width:64px; border-radius:12px; background:#15151a; border:1px solid var(--line);
    overflow:hidden; touch-action:none; }
  #fill { position:absolute; left:0; right:0; bottom:0; background:linear-gradient(#ffe08a,#ff9f1a); }
  #brightPanel .lbl { color:var(--muted); font-size:14px; }

  /* tempo */
  #tempoPanel { display:flex; flex-direction:column; gap:var(--gap); }
  .bpmRow { display:flex; align-items:center; justify-content:center; gap:10px; }
  #bpm { font-size:54px; font-weight:800; font-variant-numeric:tabular-nums; min-width:3ch; text-align:center; }
  .bpmUnit { color:var(--muted); font-size:16px; margin-top:18px; }
  #beat { width:22px; height:22px; border-radius:50%; background:#3a1a1a; border:2px solid #5a2a2a; transition:background .05s; }
  #beat.on { background:var(--bad); border-color:#ff8a8a; box-shadow:0 0 14px var(--bad); }
  #tap { flex:1; background:var(--accent); font-size:36px; letter-spacing:.08em; border-radius:12px; }
  .pm { display:grid; grid-template-columns:1fr 1fr; gap:var(--gap); height:70px; }
  .pm .btn { background:#3a3a46; font-size:36px; }

  /* bottom row */
  #bottom { display:grid; grid-template-columns:repeat(3, minmax(0,1fr)); gap:var(--gap); height:130px; flex:none; }
  #bottom .btn { font-size:24px; letter-spacing:.04em; }
  #strobe { background:#e8e8ee; color:#111; }
  #strobe.on { background:#fff; box-shadow:0 0 0 4px var(--accent), 0 0 30px #fff; }
  #blackout { background:#0c0c0f; color:var(--bad); box-shadow:inset 0 0 0 1px #333; }
  #blackout.on { background:var(--bad); color:#fff; animation:pulse 1s infinite; }
  #stop { background:#6a0d0d; }
  @keyframes pulse { 50% { filter:brightness(1.35); } }

  #overlay { position:fixed; inset:0; background:rgba(10,10,14,.82); display:none; align-items:center; justify-content:center;
    text-align:center; font-size:22px; z-index:10; padding:30px; }
  #overlay.show { display:flex; }
  #overlay small { display:block; color:var(--muted); font-size:15px; margin-top:8px; }

  /* phones / portrait */
  @media (max-width: 820px) {
    body { height:auto; min-height:100%; }
    #viewCtl { grid-template-columns:90px 1fr; }
    #looksPanel { grid-column:1 / -1; }
    .grid { grid-auto-rows:64px; grid-template-columns:repeat(3, minmax(0,1fr)); }
    #brightPanel { min-height:260px; }
    #bottom { height:90px; }
    #bottom .btn { font-size:18px; }
    #bpm { font-size:44px; }
    #cards { grid-template-columns:repeat(2, minmax(0,1fr)); }
    #songBtn { max-width:52vw; }
    .pad { display:none; }
  }
  a.navlink { color:inherit; text-decoration:none; padding:7px 14px; }
</style>
</head>
<body>
<header>
  <h1>Světla</h1>
  <div class="songBar">
    <button class="nav" id="prevSong" title="Předchozí skladba">◀</button>
    <button id="songBtn">Skladby</button>
    <button class="nav" id="nextSong" title="Další skladba">▶</button>
    <span id="nextName"></span>
    <button class="tab" id="tabSong">Skladba</button>
    <button class="tab" id="tabAll">Vše</button>
  </div>
  <div class="status">
    <a class="pill navlink" href="/nahled">Náhled</a>
    <a class="pill navlink" href="/upravit">Úpravy</a>
    <span id="src" class="pill">…</span>
    <span id="conn" class="pill">připojuji…</span>
  </div>
</header>

<main class="view" id="viewCtl">
  <section class="panel" id="looksPanel">
    <div class="grid" id="grid"></div>
  </section>

  <section class="panel" id="brightPanel">
    <div id="brightVal">100%</div>
    <div id="track"><div id="fill" style="height:100%"></div></div>
    <div class="lbl">Jas</div>
  </section>

  <section class="panel" id="tempoPanel">
    <div class="bpmRow"><div id="beat"></div><div id="bpm">120</div><div class="bpmUnit">BPM</div></div>
    <button class="btn" id="tap">TAP</button>
    <div class="pm"><button class="btn" id="minus">−</button><button class="btn" id="plus">+</button></div>
    <div class="speedLbl">rychlost efektů</div>
    <div class="speed" id="speed">
      <button class="btn" data-v="0.25">0,25×</button><button class="btn" data-v="0.5">0,5×</button>
      <button class="btn" data-v="1">1×</button><button class="btn" data-v="2">2×</button>
    </div>
  </section>
</main>


<div id="bottom">
  <button class="btn" id="strobe">STROBO (drž)</button>
  <button class="btn" id="blackout">BLACKOUT</button>
  <button class="btn" id="stop">STOP</button>
</div>

<div id="picker">
  <div class="top"><h2>Skladby</h2>
    <div class="navMode" id="navMode">
      <button class="tab" data-m="set">Setlist</button><button class="tab" data-m="all">Celý repertoár</button>
    </div>
    <button class="tab" id="pickerClose">Zavřít</button></div>
  <div id="cards"></div>
</div>

<div id="lost">Krabička nedostupná<small>Světla drží poslední stav. Zkontroluj Wi-Fi iPadu a napájení krabičky.</small></div>

<div id="overlay"><div>Světla řídí QLC+ přes Art-Net<small>Ovládání se vrátí sem, jakmile QLC+ přestane vysílat.</small></div></div>

<script>
// Looks and effects come from the ESP (/config), edited at /upravit
const EFFECT_ID_BASE = 100;
// "Název=Popisek@střih#134" -> body + optional flag / bpm (suffixes in any order)
function parseSuffix(p) {
  let body = p, flag = "", bpm = 0;
  for (;;) {
    const i = Math.max(body.lastIndexOf("@"), body.lastIndexOf("#"));
    if (i < 0) break;
    const v = body.slice(i + 1).trim();
    if (body[i] === "@") flag = v; else bpm = parseFloat(v) || 0;
    body = body.slice(0, i);
  }
  return { body, flag, bpm };
}
function parseConfig(text) {
  const looks = [], effects = [], songs = [], setNames = [];
  const byName = (nm) => {
    const i = looks.findIndex((l) => l.name === nm);
    if (i >= 0) return i;
    const k = effects.findIndex((e) => e.name === nm);
    return k >= 0 ? EFFECT_ID_BASE + k : -1;
  };
  for (const raw of text.split("\n")) {
    const f = raw.trim().split("|");
    if (f[0] === "L" && f.length === 4) looks.push({ name:f[1], a:f[2], b:f[3] });
    else if (f[0] === "E" && f.length === 6) effects.push({ name:f[1], type:f[2], colors:f[5] ? f[5].split(",") : [] });
    else if (f[0] === "S" && f.length === 4) {
      const parts = [];
      for (const p of f[3].split(",")) {
        const sfx = parseSuffix(p);
        const [nm, label] = sfx.body.split("=").map((x) => (x || "").trim());
        const id = nm ? byName(nm) : -1;
        const fade = sfx.flag === "prolnout" ? 1 : sfx.flag === "střih" ? 0 : undefined;
        if (id >= 0) parts.push({ id, label:label || "", fade, bpm:sfx.bpm });
      }
      songs.push({ name:f[1], bpm:parseFloat(f[2]) || 0, parts });
    }
    else if (f[0] === "P" && f.length === 2) setNames.push(f[1].trim());
  }
  const setlist = setNames.map((nm) => songs.findIndex((s) => s.name === nm)).filter((i) => i >= 0);
  return { looks, effects, songs, setlist };
}
// RRGGBBWW -> css colour as the eye would see it (white LED adds to all)
function cssColor(hex, k = 1) {
  const v = (i) => parseInt(hex.substr(i, 2), 16) || 0;
  const w = v(6);
  const c = (x) => Math.round(Math.min(255, x + w) * k);
  return `rgb(${c(v(0))},${c(v(2))},${c(v(4))})`;
}
function isLight(hex) {
  const v = (i) => parseInt(hex.substr(i, 2), 16) || 0;
  const w = v(6), r = Math.min(255, v(0) + w), g = Math.min(255, v(2) + w), b = Math.min(255, v(4) + w);
  return 0.299 * r + 0.587 * g + 0.114 * b > 170;
}

const $ = (id) => document.getElementById(id);
const state = { look:-1, song:-1, view:"song", speed:1, bpm:120, bright:255, blackout:false, src:"esp", fx:4, ch:8, addr:1, cfg:-1 };
let holdBrightUntil = 0, holdBpmUntil = 0, holdSpeedUntil = 0;

// ---------- network ----------
// Commands and state go over a WebSocket (port 81): one open connection, a tap
// reaches the box in a few ms. Plain HTTP is the fallback while it reconnects.
let ws = null, wsOpen = false;
function wsConnect() {
  try { ws = new WebSocket(`ws://${location.hostname}:81/`); } catch (e) { setTimeout(wsConnect, 2000); return; }
  ws.onopen = () => { wsOpen = true; };
  ws.onmessage = (e) => {
    if (e.data.startsWith("S:")) { try { applyState(JSON.parse(e.data.slice(2))); render(); } catch (err) {} }
  };
  ws.onclose = () => { wsOpen = false; setTimeout(wsConnect, 1000); };
  ws.onerror = () => { try { ws.close(); } catch (e) {} };
}
setInterval(() => { if (wsOpen) ws.send("p"); }, 5000);   // keep-alive
wsConnect();

function cmd(params) {
  const q = new URLSearchParams(params).toString();
  if (wsOpen) { try { ws.send(q); return Promise.resolve(); } catch (e) {} }
  return fetch("/cmd?" + q, { cache:"no-store" }).catch(() => {});
}

let failures = 0;
async function poll() {
  if (!wsOpen) {
    try {
      const r = await fetch("/state", { cache:"no-store" });
      applyState(await r.json());
    } catch (e) {
      if (++failures > 2) setConn(false);
    }
  }
  render();
  setTimeout(poll, 300);
}
let lastStateAt = performance.now() + 3000;   // grace period while the page connects
function applyState(s) {
    failures = 0;
    const now = performance.now();
    lastStateAt = now;
    if (s.speed !== undefined && now > holdSpeedUntil) state.speed = s.speed;
    state.look = s.look;
    if (s.song !== undefined && s.song !== state.song) { state.song = s.song; state.view = "song"; buildGrid(); }
    state.blackout = !!s.blackout; state.src = s.src;
    if (s.fx) { state.fx = s.fx; state.ch = s.ch; state.addr = s.addr; }
    if (s.cfg !== state.cfg) { state.cfg = s.cfg; loadConfig(); }
    if (now > holdBpmUntil) state.bpm = s.bpm;
    if (now > holdBrightUntil) state.bright = s.bright;
    state.beatRef = now - s.beatMs;
    setConn(true, s);
}

function setConn(ok, s) {
  const c = $("conn");
  if (!ok) { c.textContent = "offline"; c.className = "pill bad"; return; }
  c.textContent = s.rssi ? `Wi-Fi ${s.rssi} dBm` : "AP";
  c.className = "pill " + (!s.rssi || s.rssi > -70 ? "ok" : "warn");
  const src = $("src");
  src.textContent = s.src === "artnet" ? "QLC+ (Art-Net)" : "ESP";
  src.className = "pill " + (s.src === "artnet" ? "warn" : "ok");
  $("overlay").classList.toggle("show", s.src === "artnet");
}

// ---------- UI build ----------
function makeBtn(label, cls, onTap) {
  const b = document.createElement("button");
  b.className = "btn " + cls; b.textContent = label;
  b.addEventListener("pointerdown", (e) => { e.preventDefault(); onTap(); });
  return b;
}
const grid = $("grid");
let lookBtns = {};
let conf = { looks:[], effects:[], songs:[], setlist:[] };
// play order for ◀ ▶: the setlist, or the whole repertoire when there is none
// "set" = arrows and cards follow the setlist, "all" = the whole repertoire.
// Remembered on this iPad; with an empty setlist it is always the whole repertoire.
let navMode = "set";
try { navMode = localStorage.getItem("svetla.nav") || "set"; } catch (e) {}
const useSetlist = () => navMode === "set" && conf.setlist.length > 0;
const order = () => useSetlist() ? conf.setlist : conf.songs.map((_, i) => i);
document.querySelectorAll("#navMode .tab").forEach((b) => b.addEventListener("click", () => {
  navMode = b.dataset.m;
  try { localStorage.setItem("svetla.nav", navMode); } catch (e) {}
  buildCards();
}));
async function loadConfig() {
  try {
    const text = await (await fetch("/config", { cache:"no-store" })).text();
    conf = parseConfig(text);
    buildGrid(); buildCards();
  } catch (e) {}
}
function effectStrip(f) {
  return f.type === "rainbow"
    ? "linear-gradient(90deg,#f00,#ff0,#0f0,#0ff,#00f,#f0f,#f00)"
    : (f.colors.length > 1
        ? `linear-gradient(90deg, ${f.colors.map((c, k) => `${cssColor(c)} ${k / f.colors.length * 100}% ${(k + 1) / f.colors.length * 100}%`).join(",")})`
        : cssColor(f.colors[0] || "00000000"));
}
function idColor(id) {             // one colour per look/effect for song strips
  if (id < EFFECT_ID_BASE) { const l = conf.looks[id]; return l ? cssColor(l.a) : "#000"; }
  const f = conf.effects[id - EFFECT_ID_BASE];
  return !f ? "#000" : f.type === "rainbow" ? "#c040ff" : cssColor(f.colors[0] || "00000000");
}
// a button for look/effect `id`; `label` overrides the name (song parts)
let lastPressed = null;   // a look can sit in a song twice: highlight only the part that was pressed
// tapping the active button again turns it off; the same look in another part of the song switches to it
function pressPart(b, id, fade, bpm) {
  const again = state.look === id && ((lookBtns[id] || []).length < 2 || lastPressed === b);
  lastPressed = b;
  selectLook(id, fade, bpm, !again);
}
function itemBtn(id, label, fade, bpm) {
  if (id < EFFECT_ID_BASE) {
    const l = conf.looks[id];
    const b = makeBtn(label || l.name, "look", () => pressPart(b, id, fade, bpm));
    b.style.background = l.a === l.b
      ? `linear-gradient(135deg, ${cssColor(l.a)}, ${cssColor(l.a, 0.7)})`
      : `linear-gradient(135deg, ${cssColor(l.a)} 50%, ${cssColor(l.b)} 50%)`;
    if (isLight(l.a) && isLight(l.b)) { b.style.color = "#111"; b.classList.add("darkText"); }
    if (label || bpm) { const s = document.createElement("div"); s.className = "sub"; s.textContent = (label ? l.name : "") + (bpm ? (label ? " · " : "") + Math.round(bpm) + " BPM" : ""); b.appendChild(s); }
    return b;
  }
  const f = conf.effects[id - EFFECT_ID_BASE];
  const b = makeBtn(label || f.name, "look fx", () => pressPart(b, id, fade, bpm));
  const dots = document.createElement("div"); dots.className = "dots";
  dots.style.background = effectStrip(f);
  b.appendChild(dots);
  if (label || bpm) { const s = document.createElement("div"); s.className = "sub"; s.textContent = (label ? f.name : "") + (bpm ? (label ? " · " : "") + Math.round(bpm) + " BPM" : ""); b.appendChild(s); }
  return b;
}
function songMode() { return state.view === "song" && conf.songs[state.song]; }
function buildGrid() {
  grid.innerHTML = ""; lookBtns = {};
  const song = songMode();
  if (song) {
    song.parts.forEach((p) => {
      const b = itemBtn(p.id, p.label, p.fade, p.bpm);
      grid.appendChild(b); (lookBtns[p.id] = lookBtns[p.id] || []).push(b);
    });
  } else {
    conf.looks.forEach((l, i) => { const b = itemBtn(i); grid.appendChild(b); lookBtns[i] = [b]; });
    for (let i = conf.looks.length; i % 4 !== 0; i++) { const d = document.createElement("div"); d.className = "pad"; grid.appendChild(d); }
    conf.effects.forEach((f, i) => { const id = EFFECT_ID_BASE + i; const b = itemBtn(id); grid.appendChild(b); lookBtns[id] = [b]; });
  }
  // every button always fits: rows share the panel height (no scrolling on the iPad)
  const rows = Math.max(2, Math.ceil(grid.children.length / 4));
  grid.style.gridTemplateRows = window.innerWidth > 820 ? `repeat(${rows}, minmax(0,1fr))` : "";
  render();
}

// ---------- songs ----------
function buildCards() {
  const cards = $("cards"); cards.innerHTML = "";
  const head = (t) => { const h = document.createElement("div"); h.className = "cardsHead"; h.textContent = t; cards.appendChild(h); };
  const none = document.createElement("button");
  none.className = "card none"; none.textContent = "Bez skladby – všechny nálady a efekty";
  none.addEventListener("click", () => selectSong(-1));
  none.dataset.song = -1;
  cards.appendChild(none);
  const ord = order();
  const rest = conf.songs.map((_, i) => i).filter((i) => !ord.includes(i));
  ord.forEach((i, pos) => addCard(i, pos + 1));
  if (useSetlist() && rest.length) { head("Ostatní z repertoáru"); rest.forEach((i) => addCard(i, 0)); }
  $("navMode").classList.toggle("hidden", !conf.setlist.length);
  document.querySelectorAll("#navMode .tab").forEach((b) => b.classList.toggle("on", b.dataset.m === (useSetlist() ? "set" : "all")));
  render();
}
function addCard(i, no) {
  const cards = $("cards"), s = conf.songs[i];
  {
    const c = document.createElement("button");
    c.className = "card" + (no ? "" : " rest"); c.dataset.song = i;
    c.innerHTML = `<span class="no">${no ? no + "." : "&nbsp;"}</span><span class="nm"></span><span class="bp">${s.bpm ? Math.round(s.bpm) + " BPM" : "tempo beze změny"} · ${s.parts.length}×</span><div class="dots"></div>`;
    c.querySelector(".nm").textContent = s.name;
    const cols = s.parts.map((p) => idColor(p.id));
    c.querySelector(".dots").style.background = cols.length
      ? `linear-gradient(90deg, ${cols.map((col, k) => `${col} ${k / cols.length * 100}% ${(k + 1) / cols.length * 100}%`).join(",")})` : "#333";
    c.addEventListener("click", () => selectSong(i));
    cards.appendChild(c);
  }
}
function selectSong(i) {
  $("picker").classList.remove("show");
  state.song = i; state.view = "song";
  const s = conf.songs[i];
  if (s && s.bpm) { state.bpm = s.bpm; holdBpmUntil = performance.now() + 1500; }
  buildGrid();
  cmd({ c:"song", v:i });
}
$("songBtn").addEventListener("click", () => { $("picker").classList.add("show"); render(); });
$("pickerClose").addEventListener("click", () => $("picker").classList.remove("show"));
function step(d) {
  const ord = order(), pos = ord.indexOf(state.song);
  const next = pos < 0 ? (d > 0 ? ord[0] : undefined) : ord[pos + d];   // off-list song: ▶ jumps to the start
  if (next !== undefined) selectSong(next);
}
$("prevSong").addEventListener("click", () => step(-1));
$("nextSong").addEventListener("click", () => step(+1));
$("tabSong").addEventListener("click", () => { state.view = "song"; buildGrid(); });
$("tabAll").addEventListener("click", () => { state.view = "all"; buildGrid(); });

function selectLook(id, fade, bpm, force) {
  const next = state.look === id && !force ? -1 : id;   // tap the active one again = off
  state.look = next; render();
  const q = { c:"look", v:next };
  if (next >= 0 && fade !== undefined) q.f = fade;   // song part's own transition
  if (next >= 0 && bpm) { q.b = bpm; state.bpm = bpm; holdBpmUntil = performance.now() + 1500; }   // and own tempo
  cmd(q);
}

// ---------- brightness ----------
const track = $("track");
let lastBrightSend = 0, brightTimer = null;
function setBrightFromY(clientY) {
  const r = track.getBoundingClientRect();
  const v = Math.round(Math.min(1, Math.max(0, (r.bottom - clientY) / r.height)) * 255);
  state.bright = v; holdBrightUntil = performance.now() + 1200; render();
  const now = performance.now();
  clearTimeout(brightTimer);
  if (now - lastBrightSend > 80) { lastBrightSend = now; cmd({ c:"bright", v }); }
  else brightTimer = setTimeout(() => { lastBrightSend = performance.now(); cmd({ c:"bright", v:state.bright }); }, 90);
}
track.addEventListener("pointerdown", (e) => { track.setPointerCapture(e.pointerId); setBrightFromY(e.clientY); });
track.addEventListener("pointermove", (e) => { if (e.buttons || e.pointerType === "touch") setBrightFromY(e.clientY); });

// ---------- tempo ----------
let taps = [];
$("tap").addEventListener("pointerdown", (e) => {
  e.preventDefault();
  const t = performance.now();
  if (taps.length && t - taps[taps.length - 1] > 2000) taps = [];
  taps.push(t); if (taps.length > 9) taps.shift();
  const p = { c:"tap" };
  if (taps.length >= 2) {
    const avg = (taps[taps.length - 1] - taps[0]) / (taps.length - 1);
    const bpm = Math.min(300, Math.max(30, 60000 / avg));
    state.bpm = bpm; holdBpmUntil = t + 1500; p.bpm = bpm.toFixed(2);
  }
  state.beatRef = t; render();
  cmd(p);
});

function nudge(delta) {
  const bpm = Math.min(300, Math.max(30, Math.round(state.bpm) + delta));
  state.bpm = bpm; holdBpmUntil = performance.now() + 1500; render();
  cmd({ c:"bpm", v:bpm });
}
function repeater(el, fn) {
  let t1 = null, t2 = null;
  const stop = () => { clearTimeout(t1); clearInterval(t2); };
  el.addEventListener("pointerdown", (e) => { e.preventDefault(); fn(); t1 = setTimeout(() => { t2 = setInterval(fn, 90); }, 450); });
  ["pointerup", "pointerleave", "pointercancel"].forEach((ev) => el.addEventListener(ev, stop));
}
repeater($("minus"), () => nudge(-1));
repeater($("plus"),  () => nudge(+1));

// ---------- strobe (hold, with keep-alive so it can never get stuck on) ----------
let strobeTimer = null;
const strobeEl = $("strobe");
function strobeOn(e) { e.preventDefault(); if (strobeTimer) return; strobeEl.classList.add("on");
  cmd({ c:"strobe", v:1 }); strobeTimer = setInterval(() => cmd({ c:"strobe", v:1 }), 250); }
function strobeOff() { if (!strobeTimer) return; clearInterval(strobeTimer); strobeTimer = null;
  strobeEl.classList.remove("on"); cmd({ c:"strobe", v:0 }); }
strobeEl.addEventListener("pointerdown", strobeOn);
["pointerup", "pointerleave", "pointercancel"].forEach((ev) => strobeEl.addEventListener(ev, strobeOff));
document.addEventListener("visibilitychange", strobeOff);

$("blackout").addEventListener("pointerdown", (e) => { e.preventDefault();
  state.blackout = !state.blackout; render(); cmd({ c:"blackout", v:state.blackout ? 1 : 0 }); });
$("stop").addEventListener("pointerdown", (e) => { e.preventDefault();
  state.look = -1; render(); cmd({ c:"stop" }); });

// ---------- effect speed ----------
document.querySelectorAll("#speed .btn").forEach((b) => b.addEventListener("pointerdown", (e) => {
  e.preventDefault();
  state.speed = Number(b.dataset.v); holdSpeedUntil = performance.now() + 1500; render();
  cmd({ c:"speed", v:b.dataset.v });
}));

// ---------- keyboard / Bluetooth foot pedal ----------
// → / PageDown další část · ← / PageUp předchozí část · ↓ další skladba · ↑ předchozí skladba
// mezerník / Enter TAP · B blackout · S (drž) strobo · Esc STOP
function press(el, type = "pointerdown") { el.dispatchEvent(new PointerEvent(type, { bubbles:true, cancelable:true })); }
function stepPart(d) {
  const btns = [...grid.querySelectorAll(".btn")];
  if (!btns.length) return;
  let i = btns.indexOf(lastPressed);
  if (i < 0) i = btns.findIndex((b) => b.classList.contains("on"));
  const next = i < 0 ? (d > 0 ? 0 : btns.length - 1) : Math.min(btns.length - 1, Math.max(0, i + d));
  if (next !== i) press(btns[next]);
}
document.addEventListener("keydown", (e) => {
  if (e.metaKey || e.ctrlKey || e.altKey) return;
  const k = e.key, handled = () => e.preventDefault();
  if (k === "ArrowRight" || k === "PageDown") { handled(); if (!e.repeat) stepPart(+1); }
  else if (k === "ArrowLeft" || k === "PageUp") { handled(); if (!e.repeat) stepPart(-1); }
  else if (k === "ArrowDown") { handled(); if (!e.repeat) step(+1); }
  else if (k === "ArrowUp") { handled(); if (!e.repeat) step(-1); }
  else if (k === " " || k === "Enter") { handled(); if (!e.repeat) press($("tap")); }
  else if (k === "b" || k === "B") { handled(); if (!e.repeat) press($("blackout")); }
  else if (k === "s" || k === "S") { handled(); if (!e.repeat) press(strobeEl); }
  else if (k === "Escape") { handled(); press($("stop")); }
});
document.addEventListener("keyup", (e) => { if (e.key === "s" || e.key === "S") press(strobeEl, "pointerup"); });

// ---------- page pinned to the screen; screen stays on ----------
document.addEventListener("gesturestart", (e) => e.preventDefault());          // pinch zoom (Safari)
document.addEventListener("touchmove", (e) => {                                 // no scrolling, except the song cards
  if (window.innerWidth > 820 && !e.target.closest("#cards")) e.preventDefault();
}, { passive:false });
document.addEventListener("dblclick", (e) => e.preventDefault());
document.addEventListener("contextmenu", (e) => e.preventDefault());
let wakeLock = null;
async function keepAwake() {
  if (!("wakeLock" in navigator) || wakeLock || document.visibilityState !== "visible") return;
  try { wakeLock = await navigator.wakeLock.request("screen"); wakeLock.addEventListener("release", () => { wakeLock = null; }); }
  catch (e) {}
}
document.addEventListener("visibilitychange", keepAwake);
document.addEventListener("pointerdown", keepAwake, { capture:true });            // some browsers want a tap first
keepAwake();
setInterval(render, 500);                                                       // keeps the lost-connection banner honest

// ---------- render ----------
function render() {
  for (const id in lookBtns) {
    const list = lookBtns[id], pick = list.length > 1 && list.includes(lastPressed) ? lastPressed : null;
    list.forEach((b) => b.classList.toggle("on", Number(id) === state.look && (!pick || b === pick)));
  }
  const song = conf.songs[state.song];
  const sb = $("songBtn");
  sb.innerHTML = "";
  if (song) {
    const pos = order().indexOf(state.song);
    sb.append(pos >= 0 ? `${pos + 1}. ${song.name}` : song.name);
    const sub = document.createElement("span"); sub.className = "sub";
    sub.textContent = song.bpm ? Math.round(song.bpm) + " BPM" : ""; sb.append(sub);
  } else sb.append(conf.songs.length ? "♪ Vybrat skladbu" : "♪ Skladby");
  const ord = order(), pos = ord.indexOf(state.song);
  const nxt = conf.songs[pos < 0 ? ord[0] : ord[pos + 1]];
  $("nextName").textContent = nxt ? "Další: " + nxt.name : "";
  document.querySelectorAll("#speed .btn").forEach((b) => b.classList.toggle("on", Math.abs(Number(b.dataset.v) - state.speed) < 0.01));
  $("lost").classList.toggle("show", performance.now() - lastStateAt > 2500);
  $("prevSong").disabled = !(pos > 0);
  $("nextSong").disabled = !(ord.length && pos < ord.length - 1);
  $("tabSong").classList.toggle("hidden", !song); $("tabAll").classList.toggle("hidden", !song);
  $("tabSong").classList.toggle("on", !!songMode()); $("tabAll").classList.toggle("on", !songMode());
  document.querySelectorAll("#cards .card").forEach((c) => c.classList.toggle("on", Number(c.dataset.song) === state.song));
  $("bpm").textContent = Math.round(state.bpm);
  const pct = Math.round(state.bright / 255 * 100);
  $("brightVal").textContent = pct + "%";
  $("fill").style.height = pct + "%";
  $("blackout").classList.toggle("on", state.blackout);
}

function beatLoop() {
  if (state.beatRef !== undefined && state.bpm > 0) {
    const len = 60000 / state.bpm;
    const phase = ((performance.now() - state.beatRef) % len + len) % len;
    $("beat").classList.toggle("on", phase < Math.min(120, len * 0.3));
  }
  requestAnimationFrame(beatLoop);
}

document.addEventListener("contextmenu", (e) => e.preventDefault());
document.addEventListener("gesturestart", (e) => e.preventDefault());
render(); poll(); beatLoop();
</script>
</body>
</html>
)rawliteral";
const char EDIT_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="cs">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1, maximum-scale=1">
<meta name="apple-mobile-web-app-capable" content="yes">
<title>Světla – úpravy</title>
<style>
  :root { --bg:#16161a; --panel:#222228; --line:#34343c; --text:#f2f2f5; --muted:#8c8c99;
    --accent:#3d7bff; --ok:#38c172; --warn:#ffb020; --bad:#ff4d4d; }
  * { box-sizing:border-box; -webkit-tap-highlight-color:transparent; }
  html,body { margin:0; background:var(--bg); color:var(--text);
    font:16px/1.3 -apple-system, "SF Pro Text", "Segoe UI", Roboto, sans-serif; }
  header { position:sticky; top:0; z-index:5; background:rgba(22,22,26,.96); border-bottom:1px solid var(--line);
    display:flex; align-items:center; gap:10px; padding:10px 14px; flex-wrap:wrap; }
  header h1 { font-size:20px; margin:0 8px 0 0; }
  header a { color:var(--muted); text-decoration:none; font-size:15px; }
  #status { color:var(--muted); font-size:14px; margin-left:auto; }
  #status.dirty { color:var(--warn); } #status.ok { color:var(--ok); } #status.err { color:var(--bad); }
  button, select, input[type=text] { font:inherit; color:var(--text); background:#2e2e36; border:1px solid var(--line);
    border-radius:8px; padding:8px 12px; }
  button { cursor:pointer; }
  button.primary { background:var(--accent); border-color:var(--accent); font-weight:600; }
  button.ghost { background:transparent; }
  .orderRow { display:grid; grid-template-columns:repeat(auto-fit, minmax(170px, 1fr)); gap:8px; margin-bottom:8px; }
  .orderCell { display:flex; flex-direction:column; gap:6px; margin:0; }
  .orderCell.bad { border-color:#ff4d4d; }
  button.icon { padding:8px 10px; min-width:40px; }
  button:disabled { opacity:.35; }
  main { max-width:1100px; margin:0 auto; padding:14px; }
  h2 { font-size:15px; text-transform:uppercase; letter-spacing:.06em; color:var(--muted); margin:22px 4px 10px; }
  .hint { color:var(--muted); font-size:14px; margin:-4px 4px 10px; }
  .row { background:var(--panel); border:1px solid var(--line); border-radius:12px; padding:10px; margin-bottom:8px;
    display:flex; align-items:center; gap:10px; flex-wrap:wrap; }
  .row input[type=text] { width:190px; }
  .field { display:flex; align-items:center; gap:6px; color:var(--muted); font-size:14px; }
  .sw { width:46px; height:40px; border-radius:8px; border:2px solid #555; padding:0; position:relative; }
  .sw.add { background:#2e2e36; color:var(--muted); font-size:22px; border-style:dashed; }
  .colors { display:flex; gap:6px; flex-wrap:wrap; align-items:center; }
  .tools { margin-left:auto; display:flex; gap:6px; }
  .addRow { width:100%; padding:12px; border-style:dashed; background:transparent; color:var(--muted); }
  label.chk { display:flex; align-items:center; gap:6px; color:var(--muted); font-size:14px; }

  /* colour dialog */
  #dlg { position:fixed; inset:0; background:rgba(0,0,0,.6); display:none; align-items:center; justify-content:center; z-index:10; }
  #dlg.show { display:flex; }
  #dlg .box { background:var(--panel); border:1px solid var(--line); border-radius:14px; padding:18px; width:min(360px, 92vw);
    display:grid; gap:14px; }
  #dlgPrev { height:70px; border-radius:10px; border:1px solid var(--line); }
  #dlg input[type=color] { width:100%; height:48px; border:0; background:none; padding:0; }
  #dlg input[type=range] { width:100%; }
  .presets { display:grid; grid-template-columns:repeat(8, 1fr); gap:6px; }
  .presets button { height:32px; padding:0; border-radius:6px; }
  .dlgBtns { display:flex; gap:8px; justify-content:flex-end; }

  /* songs */
  input[type=number] { font:inherit; color:var(--text); background:#2e2e36; border:1px solid var(--line);
    border-radius:8px; padding:8px 10px; width:84px; }
  .song { flex-direction:column; align-items:stretch; }
  .song .head { display:flex; align-items:center; gap:10px; flex-wrap:wrap; }
  .song .no { color:var(--muted); min-width:28px; text-align:right; }
  .partList { display:flex; gap:8px; flex-wrap:wrap; }
  .part { display:flex; align-items:center; gap:4px; background:#2a2a31; border:1px solid var(--line); border-radius:10px; padding:4px; }
  .part select { max-width:170px; padding:6px 8px; }
  .part input[type=text] { width:110px !important; padding:6px 8px; }
  .part input.partBpm { width:64px; padding:6px 6px; }
  .part .fadeChk { display:flex; align-items:center; gap:4px; font-size:13px; color:var(--muted); padding:0 4px; cursor:pointer; }
  .part .fadeChk input { width:16px; height:16px; accent-color:var(--accent, #3b82f6); }
  .part .x { padding:6px 9px; background:transparent; border:0; color:var(--muted); }
  .part .mv { padding:6px 7px; background:transparent; border:0; color:var(--muted); }
  .setRow { padding:6px 10px; }
  .setRow .no { color:var(--muted); min-width:28px; text-align:right; }
  .setRow .nm { font-weight:600; }
  .setRow .bp { color:var(--muted); font-size:14px; }
  .setAdd { display:flex; gap:8px; align-items:center; flex-wrap:wrap; margin:6px 0 4px; }
  .setAdd select { min-width:260px; }
  button.inSet { color:var(--ok); border-color:#2d5a3d; }
  textarea { width:100%; min-height:260px; font:13px/1.45 ui-monospace, Menlo, monospace; color:var(--text);
    background:#111115; border:1px solid var(--line); border-radius:10px; padding:10px; }
  details { background:var(--panel); border:1px solid var(--line); border-radius:12px; padding:10px 12px; }
  details summary { cursor:pointer; color:var(--muted); font-size:15px; }
  .txtBtns { display:flex; gap:8px; margin-top:8px; flex-wrap:wrap; align-items:center; }
</style>
</head>
<body>
<header>
  <h1>Úpravy</h1>
  <a href="/">← ovládání</a>
  <a href="/nahled">Náhled</a>
  <span id="status">načítám…</span>
  <button id="btnReset" class="ghost">Výchozí</button>
  <button id="btnUndo" class="ghost">Zahodit změny</button>
  <button id="btnSave" class="primary">Uložit do ESP</button>
</header>

<main>
  <h2>Nálady (pevné barvy)</h2>
  <p class="hint">Při přepnutí se plynule prolnou (0,7 s). Druhá barva platí pro světla 2 a 4 (sudá/lichá).</p>
  <div id="looks"></div>
  <button class="addRow" id="addLook">+ Přidat náladu</button>

  <h2>Efekty (v rytmu tempa)</h2>
  <p class="hint">Krok a přechod jsou v dobách. Střih barev, střídání a běžící světlo naskočí okamžitě, prolínání a duha se prolnou.</p>
  <div id="effects"></div>
  <button class="addRow" id="addFx">+ Přidat efekt</button>

  <h2>Pořadí světel</h2>
  <p class="hint">Jak světla stojí na pódiu zleva doprava (z pohledu publika). Efekty (běh, vlna, vnitřní/vnější) i náhled se podle toho řídí. Tlačítkem Najdi se vybrané světlo na 4 s rozsvítí bíle, ostatní zhasnou.</p>
  <div id="order" class="orderRow"></div>

  <h2>Setlist</h2>
  <p class="hint">Pořadí skladeb na koncert. Na ovládání po něm jdou šipky ◀ ▶, ostatní skladby z repertoáru zůstanou v kartách pod setlistem. Prázdný setlist = šipky jdou po celém repertoáru.</p>
  <div id="setlist"></div>
  <div class="setAdd">
    <select id="setPick"></select>
    <button id="setAddBtn">+ Do setlistu</button>
    <button id="setClear" class="ghost">Vyprázdnit setlist</button>
  </div>

  <h2>Repertoár</h2>
  <p class="hint">Všechny skladby. Výběrem skladby na ovládání se nastaví její tempo a ukážou jen její nálady a efekty, s vlastními popisky (Sloka, Refrén…).</p>
  <div id="songs"></div>
  <button class="addRow" id="addSong">+ Přidat skladbu</button>

  <h2>Text nastavení</h2>
  <details id="txtBox">
    <summary>Celé nastavení jako text – zkopíruj a pošli, nebo vlož upravený a dej „Použít text“</summary>
    <textarea id="txt" spellcheck="false"></textarea>
    <div class="txtBtns">
      <button id="txtCopy">Kopírovat</button>
      <button id="txtApply">Použít text</button>
      <button id="bkDown">Stáhnout zálohu</button>
      <button id="bkUp">Nahrát zálohu…</button>
      <input type="file" id="bkFile" accept=".txt,text/plain" hidden>
      <span id="txtMsg" class="hint" style="margin:0"></span>
    </div>
  </details>

  <h2>Firmware</h2>
  <p class="hint">Krabička si stáhne poslední verzi z GitHubu. Musí být na WiFi s internetem. Během nahrávání světla zhasnou a krabička se restartuje (asi minutu).</p>
  <div class="txtBtns">
    <span id="fwCur" class="hint" style="margin:0">Verze v krabičce: …</span>
    <button id="fwCheck">Zkontrolovat</button>
    <button id="fwGo" class="primary" hidden>Aktualizovat</button>
    <span id="fwMsg" class="hint" style="margin:0"></span>
  </div>
</main>

<div id="dlg"><div class="box">
  <div id="dlgPrev"></div>
  <div class="field" style="justify-content:space-between"><span>Barva (R, G, B)</span></div>
  <input type="color" id="dlgRgb">
  <div class="presets" id="dlgPresets"></div>
  <div class="field" style="justify-content:space-between"><span>Bílá dioda</span><span id="dlgWv">0</span></div>
  <input type="range" id="dlgW" min="0" max="255" step="1">
  <div class="dlgBtns">
    <button id="dlgDel" class="ghost" style="margin-right:auto">Odebrat</button>
    <button id="dlgCancel" class="ghost">Zrušit</button>
    <button id="dlgOk" class="primary">OK</button>
  </div>
</div></div>

<script>
const $ = (id) => document.getElementById(id);
const EFFECT_ID_BASE = 100, MAX_LOOKS = 16, MAX_EFFECTS = 20, MAX_COLORS = 8, MAX_SONGS = 60, MAX_PARTS = 8;
const TYPES = [
  { id:"fade",    name:"Plynulé prolínání", min:2 },
  { id:"chase",   name:"Střih barev",       min:2 },
  { id:"alt",     name:"Střídání sudá/lichá", min:2, max:2 },
  { id:"run",     name:"Běžící světlo",     min:2, max:2 },
  { id:"rainbow", name:"Duha",              min:0, max:0 },
  { id:"inout",   name:"Střídání vnitřní/vnější", min:2, max:2 },
  { id:"pulse",   name:"Puls na dobu",      min:1 },
  { id:"pingpong",name:"Ping-pong",         min:2, max:2 },
  { id:"wave",    name:"Vlna",              min:2 },
  { id:"center",  name:"Ze středu ven",     min:2, max:2 },
  { id:"fill",    name:"Zaplňování",        min:2, max:2 },
];
const HAS_FADE = (t) => t === "fade" || t === "wave";
const STEPS = [0.25, 0.5, 1, 2, 4, 8, 16, 32];
const STEP_LABEL = (v) => String(v).replace(".", ",");

let data = { looks:[], effects:[], songs:[] };
let savedText = "";

// ---------- config text <-> data ----------
// Song parts point at look/effect objects, so renaming, reordering or deleting
// a look keeps songs right. In the text they are written by name.
function parse(text, problems = []) {
  const d = { looks:[], effects:[], songs:[], setlist:[], order:null };
  // A line that does not start with "L|", "E|", "S|" or "P|" continues the previous one:
  // copying long lines from a chat or a note often breaks them in the middle.
  const rows = [];
  for (const r0 of text.replace(/\u00a0/g, " ").split(/\r?\n/)) {
    const r = r0.trim();
    if (!r || r.startsWith("#")) continue;
    if (/^[LESPO]\|/.test(r) || !rows.length) rows.push(r);
    else rows[rows.length - 1] = (rows[rows.length - 1] + " " + r).replace(/\s*([,=|@#])\s*/g, "$1").replace(/ {2,}/g, " ");
  }
  for (const raw of rows) {
    const f = raw.split("|");
    if (f[0] === "L" && f.length === 4) d.looks.push({ name:f[1], a:f[2].toUpperCase(), b:f[3].toUpperCase() });
    else if (f[0] === "E" && f.length === 6)
      d.effects.push({ name:f[1], type:f[2], step:parseFloat(f[3]) || 1, fade:parseFloat(f[4]) || 0,
                       colors:f[5] ? f[5].split(",").map((c) => c.toUpperCase()) : [] });
    else if (f[0] === "O" && f.length === 2) {
      const o = f[1].split(",").map((x) => parseInt(x, 10));
      if (o.every((x) => x >= 1) && new Set(o).size === o.length) d.order = o;
      else problems.push(`Pořadí světel: ${f[1]} – čísla 1… bez opakování`);
    }
    else if (f[0] !== "S" && f[0] !== "P") problems.push(`Nerozumím řádku: ${raw}`);
  }
  const find = (nm) => d.looks.find((l) => l.name === nm) || d.effects.find((e) => e.name === nm);
  for (const raw of rows) {
    const f = raw.split("|");
    if (f[0] !== "S") continue;
    if (f.length !== 4) { problems.push(`Nerozumím řádku: ${raw}`); continue; }
    const song = { name:f[1], bpm:Math.round(parseFloat(f[2]) || 0), parts:[] };
    for (const p of f[3].split(",")) {
      let body = p, flag = "", pbpm = 0;
      for (;;) {                                 // suffixes @flag / #bpm, any order
        const k = Math.max(body.lastIndexOf("@"), body.lastIndexOf("#"));
        if (k < 0) break;
        const v = body.slice(k + 1).trim();
        if (body[k] === "@") flag = v;
        else { pbpm = Math.round(parseFloat(v) || 0); if (pbpm < 30 || pbpm > 300) problems.push(`Skladba „${song.name}“: za # patří tempo 30–300`); }
        body = body.slice(0, k);
      }
      const [nm, label] = body.split("=").map((x) => (x || "").trim());
      if (!nm) continue;
      const ref = find(nm);
      const fade = flag === "prolnout" ? true : flag === "střih" ? false : null;
      if (flag && fade === null) problems.push(`Skladba „${song.name}“: za @ patří prolnout nebo střih`);
      if (ref) song.parts.push({ ref, label:label || "", fade, bpm:pbpm });
      else problems.push(`Skladba „${song.name}“: neznám náladu/efekt „${nm}“`);
    }
    d.songs.push(song);
  }
  for (const raw of rows) {
    const f = raw.split("|");
    if (f[0] !== "P") continue;
    const song = d.songs.find((x) => x.name === (f[1] || "").trim());
    if (song) d.setlist.push(song);
    else problems.push(`Setlist: neznám skladbu „${(f[1] || "").trim()}“`);
  }
  return d;
}
const clean = (s) => s.replace(/[|\n\r,=@#]/g, " ").replace(/\s+/g, " ").trim().slice(0, 30);
const cleanLabel = (s) => s.replace(/[|\n\r,=@#]/g, " ").replace(/\s+/g, " ").trim().slice(0, 20);
// default transition into a look/effect: looks, crossfade and rainbow fade, cut effects jump
const defaultFade = (ref) => !data.effects.includes(ref) || ref.type === "fade" || ref.type === "rainbow" || ref.type === "wave";
const partFade = (p) => p.fade === null || p.fade === undefined ? defaultFade(p.ref) : p.fade;
const lookName = (l) => clean(l.name) || "Nálada";
const fxName = (e) => clean(e.name) || "Efekt";
const songName = (s) => clean(s.name) || "Skladba";
function serialize(d) {
  const lines = [];
  d.looks.forEach((l) => lines.push(`L|${lookName(l)}|${l.a}|${l.b}`));
  d.effects.forEach((e) => lines.push(`E|${fxName(e)}|${e.type}|${e.step}|${HAS_FADE(e.type) ? Math.min(e.fade, e.step) : 0}|${e.type === "rainbow" ? "" : e.colors.join(",")}`));
  d.songs.forEach((s) => {
    const parts = s.parts.filter((p) => d.looks.includes(p.ref) || d.effects.includes(p.ref))
      .map((p) => {
        const lb = cleanLabel(p.label);
        const nm = d.looks.includes(p.ref) ? lookName(p.ref) : fxName(p.ref);
        const fl = p.fade === true ? "@prolnout" : p.fade === false ? "@střih" : "";
        const pb = p.bpm >= 30 && p.bpm <= 300 ? `#${Math.round(p.bpm)}` : "";
        return (lb ? `${nm}=${lb}` : nm) + pb + fl;
      });
    const bpm = Math.min(300, Math.max(0, Math.round(s.bpm) || 0));
    lines.push(`S|${songName(s)}|${bpm && bpm < 30 ? 30 : bpm}|${parts.join(",")}`);
  });
  d.setlist.filter((s) => d.songs.includes(s)).forEach((s) => lines.push(`P|${songName(s)}`));
  if (d.order && d.order.some((v, i) => v !== i + 1)) lines.push(`O|${d.order.join(",")}`);
  return lines.join("\n") + "\n";
}
function validate(d) {
  const names = [...d.looks.map(lookName), ...d.effects.map(fxName)];
  const dup = names.find((n, i) => names.indexOf(n) !== i);
  if (dup) return `Název „${dup}“ je použitý dvakrát – nálady a efekty musí mít různé názvy (skladby na ně odkazují jménem).`;
  const sn = d.songs.map(songName);
  const sdup = sn.find((n, i) => sn.indexOf(n) !== i);
  if (sdup) return `Skladba „${sdup}“ je v repertoáru dvakrát – názvy skladeb musí být různé (setlist na ně odkazuje jménem).`;
  if (d.order && new Set(d.order).size !== d.order.length) return "Pořadí světel: každé světlo může být jen na jednom místě.";
  for (const e of d.effects) {
    const t = TYPES.find((x) => x.id === e.type);
    if (e.colors.length < t.min && e.type !== "rainbow") return `Efekt „${e.name}“ potřebuje aspoň ${t.min} barvy.`;
  }
  return null;
}

// ---------- colours ----------
const hx = (n) => n.toString(16).padStart(2, "0").toUpperCase();
const parts = (h) => [0, 2, 4, 6].map((i) => parseInt(h.substr(i, 2), 16) || 0);
function css(h) { const [r, g, b, w] = parts(h); const c = (x) => Math.min(255, x + w); return `rgb(${c(r)},${c(g)},${c(b)})`; }

let dlgCb = null;
const PRESETS = ["FF000000","FF5A0000","FFC80000","00FF2800","00C8FF00","001EFF00","8C00FF00","FF00C800",
                 "000000FF","A03C0046","FF0000FF","00000080","001E7800","FF141400","00FFB400","00000000"];
PRESETS.forEach((p) => { const b = document.createElement("button"); b.style.background = css(p);
  b.addEventListener("click", () => setDlg(p)); $("dlgPresets").appendChild(b); });
function setDlg(h) {
  const [r, g, b, w] = parts(h);
  $("dlgRgb").value = "#" + (hx(r) + hx(g) + hx(b)).toLowerCase();
  $("dlgW").value = w; $("dlgWv").textContent = w;
  $("dlgPrev").style.background = css(h);
}
function dlgValue() { return $("dlgRgb").value.slice(1).toUpperCase() + hx(parseInt($("dlgW").value, 10)); }
function openColor(hex, canDelete, cb) {
  setDlg(hex); dlgCb = cb;
  $("dlgDel").style.visibility = canDelete ? "visible" : "hidden";
  $("dlg").classList.add("show");
}
["input", "change"].forEach((ev) => {
  $("dlgRgb").addEventListener(ev, () => $("dlgPrev").style.background = css(dlgValue()));
  $("dlgW").addEventListener(ev, () => { $("dlgWv").textContent = $("dlgW").value; $("dlgPrev").style.background = css(dlgValue()); });
});
$("dlgOk").addEventListener("click", () => { $("dlg").classList.remove("show"); dlgCb && dlgCb(dlgValue()); });
$("dlgCancel").addEventListener("click", () => $("dlg").classList.remove("show"));
$("dlgDel").addEventListener("click", () => { $("dlg").classList.remove("show"); dlgCb && dlgCb(null); });

// ---------- rendering ----------
function el(tag, props = {}, ...kids) {
  const e = document.createElement(tag);
  for (const [k, v] of Object.entries(props)) {
    if (k.startsWith("on")) e.addEventListener(k.slice(2), v); else if (k === "style") e.style.cssText = v; else e[k] = v;
  }
  kids.forEach((k) => e.append(k));
  return e;
}
function swatch(hex, onChange, canDelete) {
  const b = el("button", { className:"sw", style:`background:${css(hex)}`, title:"Změnit barvu" });
  b.addEventListener("click", () => openColor(hex, canDelete, onChange));
  return b;
}
function moveTools(list, i) {
  return el("div", { className:"tools" },
    el("button", { className:"icon", textContent:"▲", disabled:i === 0, onclick:() => { [list[i - 1], list[i]] = [list[i], list[i - 1]]; changed(); } }),
    el("button", { className:"icon", textContent:"▼", disabled:i === list.length - 1, onclick:() => { [list[i + 1], list[i]] = [list[i], list[i + 1]]; changed(); } }),
    el("button", { className:"icon", textContent:"🗑", title:"Smazat", onclick:() => { list.splice(i, 1); changed(); } }));
}
function tryBtn(id) {
  return el("button", { textContent:"▶ Vyzkoušet", onclick:async () => { if (await save()) cmd({ c:"look", v:id }); } });
}

function render() {
  const L = $("looks"); L.innerHTML = "";
  data.looks.forEach((l, i) => {
    const two = l.a !== l.b;
    const row = el("div", { className:"row" },
      el("input", { type:"text", value:l.name, maxLength:30, oninput:(e) => { l.name = e.target.value; changed(false); } }),
      swatch(l.a, (h) => { if (h) { if (!two) l.b = h; l.a = h; changed(); } }, false),
      el("label", { className:"chk" },
        el("input", { type:"checkbox", checked:two, onchange:(e) => { l.b = e.target.checked ? "001EFF00" : l.a; changed(); } }),
        "sudá/lichá jinak"),
      ...(two ? [swatch(l.b, (h) => { if (h) { l.b = h; changed(); } }, false)] : []),
      tryBtn(i),
      moveTools(data.looks, i));
    L.appendChild(row);
  });
  $("addLook").disabled = data.looks.length >= MAX_LOOKS;

  const E = $("effects"); E.innerHTML = "";
  data.effects.forEach((f, i) => {
    const t = TYPES.find((x) => x.id === f.type) || TYPES[0];
    const typeSel = el("select", { onchange:(e) => {
      f.type = e.target.value; const nt = TYPES.find((x) => x.id === f.type);
      if (nt.max !== undefined && f.colors.length > nt.max) f.colors = f.colors.slice(0, nt.max);
      while (f.colors.length < nt.min) f.colors.push(f.colors.length ? "001EFF00" : "FF000000");
      if (f.type === "rainbow" && f.step < 4) f.step = 16;
      if (f.type === "wave" && f.step < 2) f.step = 4;
      if (HAS_FADE(f.type) && !(f.fade > 0)) f.fade = f.step;
      if (["run", "pingpong", "center", "fill"].includes(f.type)) f.colors = [f.colors[0] || "FF000000", "00000000"];   // background dark
      changed(); } });
    TYPES.forEach((x) => typeSel.appendChild(el("option", { value:x.id, textContent:x.name, selected:x.id === f.type })));
    const stepSel = el("select", { onchange:(e) => { f.step = parseFloat(e.target.value); if (f.fade > f.step) f.fade = f.step; changed(); } });
    const steps = STEPS.includes(f.step) ? STEPS : [...STEPS, f.step].sort((a, b) => a - b);
    steps.forEach((v) => stepSel.appendChild(el("option", { value:v, textContent:STEP_LABEL(v), selected:v === f.step })));

    const items = [
      el("input", { type:"text", value:f.name, maxLength:30, oninput:(e) => { f.name = e.target.value; changed(false); } }),
      typeSel,
      el("span", { className:"field" }, f.type === "rainbow" ? "oběh" : "krok", stepSel, "dob"),
    ];
    if (HAS_FADE(f.type)) {
      const fadeSel = el("select", { onchange:(e) => { f.fade = parseFloat(e.target.value); changed(); } });
      STEPS.filter((v) => v <= f.step).forEach((v) => fadeSel.appendChild(el("option", { value:v, textContent:STEP_LABEL(v), selected:v === f.fade })));
      items.push(el("span", { className:"field" }, "přechod", fadeSel, "dob"));
    }
    if (f.type !== "rainbow") {
      const cs = el("div", { className:"colors" });
      if (f.type === "alt") cs.append(el("span", { className:"field" }, "světla 1+3 / 2+4:"));
      if (f.type === "run" || f.type === "pingpong") cs.append(el("span", { className:"field" }, "běží / pozadí:"));
      if (f.type === "inout") cs.append(el("span", { className:"field" }, "světla 2+3 / 1+4:"));
      if (f.type === "center" || f.type === "fill") cs.append(el("span", { className:"field" }, "barva / pozadí:"));
      f.colors.forEach((c, k) => cs.appendChild(swatch(c, (h) => {
        if (h) f.colors[k] = h; else if (f.colors.length > t.min) f.colors.splice(k, 1);
        changed(); }, f.colors.length > t.min)));
      if (t.max === undefined && f.colors.length < MAX_COLORS)
        cs.appendChild(el("button", { className:"sw add", textContent:"+", title:"Přidat barvu",
          onclick:() => openColor("FFFFFF00", false, (h) => { if (h) { f.colors.push(h); changed(); } }) }));
      items.push(cs);
    }
    items.push(tryBtn(EFFECT_ID_BASE + i), moveTools(data.effects, i));
    E.appendChild(el("div", { className:"row" }, ...items));
  });
  $("addFx").disabled = data.effects.length >= MAX_EFFECTS;

  const S = $("songs"); S.innerHTML = "";
  data.songs.forEach((song, i) => {
    // drop parts whose look/effect was deleted
    song.parts = song.parts.filter((p) => data.looks.includes(p.ref) || data.effects.includes(p.ref));
    const parts = el("div", { className:"partList" });
    song.parts.forEach((p, k) => {
      const sel = el("select", { onchange:(e) => { const [kind, idx] = e.target.value.split(":"); p.ref = (kind === "L" ? data.looks : data.effects)[+idx]; p.fade = null; changed(); } });
      const gL = el("optgroup", { label:"Nálady" }), gE = el("optgroup", { label:"Efekty" });
      data.looks.forEach((l, j) => gL.appendChild(el("option", { value:"L:" + j, textContent:lookName(l), selected:p.ref === l })));
      data.effects.forEach((f, j) => gE.appendChild(el("option", { value:"E:" + j, textContent:fxName(f), selected:p.ref === f })));
      sel.append(gL, gE);
      parts.appendChild(el("div", { className:"part" },
        el("button", { className:"mv", textContent:"‹", title:"Posunout doleva", disabled:k === 0,
          onclick:() => { [song.parts[k - 1], song.parts[k]] = [song.parts[k], song.parts[k - 1]]; changed(); } }),
        sel,
        el("input", { type:"text", value:p.label, maxLength:20, placeholder:"popisek",
          oninput:(e) => { p.label = e.target.value; changed(false); } }),
        el("input", { type:"number", className:"partBpm", min:30, max:300, step:1, value:p.bpm || "", placeholder:"BPM",
          title:"Vlastní tempo této části (prázdné = nechat aktuální)",
          oninput:(e) => { p.bpm = parseInt(e.target.value, 10) || 0; changed(false); } }),
        el("label", { className:"fadeChk", title:"Při přepnutí na tuto část prolnout za 0,7 s (jinak okamžitě)" },
          el("input", { type:"checkbox", checked:partFade(p),
            onchange:(e) => { p.fade = e.target.checked === defaultFade(p.ref) ? null : e.target.checked; changed(); } }),
          "fade"),
        el("button", { className:"x", textContent:"✕", title:"Odebrat", onclick:() => { song.parts.splice(k, 1); changed(); } })));
    });
    if (song.parts.length < MAX_PARTS && (data.looks.length || data.effects.length))
      parts.appendChild(el("button", { textContent:"+ část", onclick:() => {
        const last = song.parts[song.parts.length - 1];
        song.parts.push({ ref:last ? last.ref : (data.looks[0] || data.effects[0]), label:"" }); changed(); } }));
    S.appendChild(el("div", { className:"row song" },
      el("div", { className:"head" },
        el("input", { type:"text", value:song.name, maxLength:30, oninput:(e) => { song.name = e.target.value; changed(false); } }),
        el("span", { className:"field" },
          el("input", { type:"number", min:0, max:300, step:1, value:song.bpm || "", placeholder:"–",
            oninput:(e) => { song.bpm = parseInt(e.target.value, 10) || 0; changed(false); } }), "BPM"),
        el("button", { textContent:"▶ Vybrat", onclick:async () => { if (await save()) cmd({ c:"song", v:i }); } }),
        data.setlist.includes(song)
          ? el("button", { className:"inSet", textContent:`✓ v setlistu (${data.setlist.indexOf(song) + 1}.)`, title:"Odebrat ze setlistu",
              onclick:() => { data.setlist.splice(data.setlist.indexOf(song), 1); changed(); } })
          : el("button", { textContent:"+ setlist", onclick:() => { data.setlist.push(song); changed(); } }),
        moveTools(data.songs, i)),
      parts));
  });
  $("addSong").disabled = data.songs.length >= MAX_SONGS;

  data.setlist = data.setlist.filter((s) => data.songs.includes(s));
  const SL = $("setlist"); SL.innerHTML = "";
  data.setlist.forEach((song, i) => {
    SL.appendChild(el("div", { className:"row setRow" },
      el("span", { className:"no", textContent:(i + 1) + "." }),
      el("span", { className:"nm", textContent:songName(song) }),
      el("span", { className:"bp", textContent:song.bpm ? song.bpm + " BPM" : "" }),
      moveTools(data.setlist, i)));
  });
  if (!data.setlist.length) SL.appendChild(el("p", { className:"hint", textContent:"Setlist je prázdný." }));
  const pick = $("setPick"); pick.innerHTML = "";
  const free = data.songs.filter((s) => !data.setlist.includes(s));
  free.forEach((s) => pick.appendChild(el("option", { value:data.songs.indexOf(s), textContent:songName(s) })));
  pick.disabled = $("setAddBtn").disabled = !free.length;
  $("setClear").disabled = !data.setlist.length;
  renderOrder();
  if (document.activeElement !== $("txt")) $("txt").value = serialize(data);
}

let numFix = 4;
function renderOrder() {
  if (!data.order || data.order.length !== numFix) data.order = Array.from({ length:numFix }, (_, i) => i + 1);
  const O = $("order"); O.innerHTML = "";
  const dupes = data.order.filter((v, i) => data.order.indexOf(v) !== i);
  data.order.forEach((v, p) => {
    const sel = el("select", { onchange:(e) => { data.order[p] = +e.target.value; changed(); } });
    for (let k = 1; k <= numFix; k++)
      sel.appendChild(el("option", { value:k, selected:k === v, textContent:`Světlo ${k} (d${String(1 + (k - 1) * 8).padStart(3, "0")})` }));
    O.appendChild(el("div", { className:"row orderCell" + (dupes.includes(v) ? " bad" : "") },
      el("span", { className:"hint", style:"margin:0", textContent:p === 0 ? "vlevo" : p === numFix - 1 ? "vpravo" : `${p + 1}.` }),
      sel,
      el("button", { textContent:"Najdi", onclick:() => cmd({ c:"ident", v:v - 1 }) })));
  });
}

function setStatus(text, cls) { const s = $("status"); s.textContent = text; s.className = cls || ""; }
function changed(rerender = true) {
  const dirty = serialize(data) !== savedText;
  setStatus(dirty ? "neuložené změny" : "uloženo", dirty ? "dirty" : "ok");
  if (rerender) render();
}

$("addLook").addEventListener("click", () => { data.looks.push({ name:"Nová nálada", a:"FFFFFF00", b:"FFFFFF00" }); changed(); });
$("setAddBtn").addEventListener("click", () => {
  const s = data.songs[parseInt($("setPick").value, 10)];
  if (s && !data.setlist.includes(s)) { data.setlist.push(s); changed(); }
});
$("setClear").addEventListener("click", () => { if (confirm("Vyprázdnit setlist? Skladby v repertoáru zůstanou.")) { data.setlist = []; changed(); } });
$("addSong").addEventListener("click", () => {
  const first = data.looks[0] || data.effects[0];
  data.songs.push({ name:"Nová skladba", bpm:120, parts:first ? [{ ref:first, label:"" }] : [] }); changed(); });
$("txtCopy").addEventListener("click", async () => {
  const t = $("txt"); t.value = serialize(data); t.select();
  try { await navigator.clipboard.writeText(t.value); $("txtMsg").textContent = "zkopírováno"; }
  catch (e) { document.execCommand("copy"); $("txtMsg").textContent = "zkopírováno"; }
});
// backup: the same text as a file (on the iPad it lands in Files)
$("bkDown").addEventListener("click", () => {
  const blob = new Blob([serialize(data)], { type:"text/plain;charset=utf-8" });
  const a = document.createElement("a");
  a.href = URL.createObjectURL(blob);
  a.download = `svetla-zaloha-${new Date().toISOString().slice(0, 10)}.txt`;
  document.body.appendChild(a); a.click(); a.remove();
  setTimeout(() => URL.revokeObjectURL(a.href), 5000);
});
$("bkUp").addEventListener("click", () => $("bkFile").click());
$("bkFile").addEventListener("change", async (e) => {
  const f = e.target.files[0]; e.target.value = "";
  if (!f) return;
  $("txtBox").open = true;
  $("txt").value = await f.text();
  $("txtApply").click();          // same checks as pasted text; saving stays a separate step
});
$("txtApply").addEventListener("click", () => {
  const problems = [];
  const d = parse($("txt").value, problems);
  if (problems.length) { $("txtMsg").textContent = problems.slice(0, 3).join(" · "); $("txtMsg").style.color = "var(--bad)"; return; }
  data = d; $("txtMsg").textContent = "použito – zkontroluj a dej Uložit do ESP"; $("txtMsg").style.color = "";
  $("txt").blur(); changed();
});
$("addFx").addEventListener("click", () => { data.effects.push({ name:"Nový efekt", type:"chase", step:1, fade:0, colors:["FF000000", "001EFF00"] }); changed(); });

// ---------- server ----------
function cmd(params) { return fetch("/cmd?" + new URLSearchParams(params), { cache:"no-store" }).catch(() => {}); }
fetch("/state", { cache:"no-store" }).then((r) => r.json()).then((s) => { if (s.fx && s.fx !== numFix) { numFix = s.fx; render(); } }).catch(() => {});
async function load() {
  try {
    savedText = await (await fetch("/config", { cache:"no-store" })).text();
    data = parse(savedText); savedText = serialize(data);
    render(); setStatus("uloženo", "ok");
  } catch (e) { setStatus("ESP nedostupné", "err"); }
}
async function save() {
  const text = serialize(data);
  if (text === savedText) return true;
  const problem = validate(data);
  if (problem) { setStatus(problem, "err"); return false; }
  try {
    const r = await fetch("/config", { method:"POST", body:text, headers:{ "Content-Type":"text/plain" } });
    if (!r.ok) { setStatus("Chyba: " + await r.text(), "err"); return false; }
    savedText = text; setStatus("uloženo", "ok"); return true;
  } catch (e) { setStatus("ESP nedostupné", "err"); return false; }
}
$("btnSave").addEventListener("click", save);
$("btnUndo").addEventListener("click", () => { data = parse(savedText); changed(); });
$("btnReset").addEventListener("click", async () => {
  if (!confirm("Vrátit nálady, efekty a skladby na výchozí z kódu? Tvoje úpravy se smažou.")) return;
  await fetch("/config?reset=1", { method:"POST" }).catch(() => {});
  load();
});
window.addEventListener("beforeunload", (e) => { if (serialize(data) !== savedText) { e.preventDefault(); e.returnValue = ""; } });
load();

// ---------- firmware z GitHubu ----------
let fwLatest = "";
async function fwInfo(check) {
  const r = await fetch("/fw" + (check ? "?check=1" : ""), { cache:"no-store" });
  return r.json();
}
function fwShow(j) {
  $("fwCur").textContent = "Verze v krabičce: " + j.cur;
  if (j.status && j.status !== "nahrávám") $("fwMsg").textContent = j.status;
}
fwInfo(false).then(fwShow).catch(() => {});
$("fwCheck").addEventListener("click", async () => {
  $("fwMsg").textContent = "Zjišťuji…"; $("fwGo").hidden = true;
  try {
    const j = await fwInfo(true); fwShow(j);
    if (j.err) { $("fwMsg").textContent = "Nejde ověřit: " + j.err; return; }
    fwLatest = j.latest;
    if (!fwLatest) { $("fwMsg").textContent = "Na GitHubu zatím žádná verze není."; return; }
    if (fwLatest === j.cur) { $("fwMsg").textContent = "Máš nejnovější verzi."; return; }
    $("fwMsg").textContent = "Nová verze: " + fwLatest;
    $("fwGo").hidden = false;
  } catch (e) { $("fwMsg").textContent = "Krabička neodpovídá."; }
});
$("fwGo").addEventListener("click", async () => {
  if (serialize(data) !== savedText && !confirmSaveLoss()) return;
  $("fwGo").hidden = true; $("fwCheck").disabled = true;
  $("fwMsg").textContent = "Nahrávám… světla zhasnou, krabička se restartuje.";
  try { await fetch("/fw", { method:"POST" }); } catch (e) {}
  const t0 = Date.now();
  const poll = async () => {
    try {
      const j = await fwInfo(false);
      if (j.cur === fwLatest) { $("fwMsg").textContent = "Hotovo, verze " + j.cur + ". Obnovuji stránku…"; setTimeout(() => location.reload(), 1500); return; }
      if (j.status.startsWith("chyba")) { $("fwMsg").textContent = j.status; $("fwCheck").disabled = false; return; }
    } catch (e) {}
    if (Date.now() - t0 > 180000) { $("fwMsg").textContent = "Krabička se nevrátila do 3 minut. Zkontroluj ji a obnov stránku."; $("fwCheck").disabled = false; return; }
    setTimeout(poll, 3000);
  };
  setTimeout(poll, 5000);
});
function confirmSaveLoss() {
  $("fwMsg").textContent = "Nejdřív ulož změny (Uložit do ESP), jinak se při restartu ztratí.";
  return false;
}
</script>
</body>
</html>
)rawliteral";
const char NAHLED_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="cs">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1, maximum-scale=1, user-scalable=no">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="mobile-web-app-capable" content="yes">
<title>Světla – náhled</title>
<style>
  * { box-sizing:border-box; -webkit-tap-highlight-color:transparent; }
  html,body { margin:0; height:100%; background:#050507; color:#f2f2f5; overflow:hidden;
    font:15px/1.2 -apple-system, "SF Pro Text", "Segoe UI", Roboto, sans-serif;
    -webkit-user-select:none; user-select:none; overscroll-behavior:none; }
  canvas { position:fixed; inset:0; width:100%; height:100%; display:block; }
  .box { position:absolute; background:rgba(20,20,26,.85); border:1px solid #34343c; border-radius:10px; padding:10px 12px; }
  #info { left:10px; top:10px; display:flex; gap:12px; align-items:center; }
  #info b { font-size:17px; }
  .pill { padding:3px 9px; border-radius:999px; border:1px solid #34343c; color:#8c8c99; font-size:13px; }
  .pill.ok { color:#38c172; } .pill.warn { color:#ffb020; } .pill.bad { color:#ff4d4d; }
  .hidden { display:none !important; }
  a.navlink { color:#f2f2f5; text-decoration:none; }
</style>
</head>
<body>
<canvas id="cv"></canvas>
<div id="info" class="box"><a class="pill navlink" href="/">← ovládání</a><a class="pill navlink" href="/upravit">Úpravy</a><b>Náhled</b><span id="src" class="pill">…</span><span id="bo" class="pill bad hidden">BLACKOUT</span><span id="st" class="pill hidden">STROBO</span></div>
<script>
const $ = (id) => document.getElementById(id);
const state = { fx:4, ch:8, order:[0, 1, 2, 3] };

const cfg = { space:1.4, dist:1.0 };   // rozestup a vzdálenost od zdi (m)

// ---------- data from the ESP ----------
function showState(s) {
    state.fx = s.fx || 4; state.ch = s.ch || 8;
    const o = (s.order || "").split(",").map((x) => parseInt(x, 10) - 1).filter((x) => x >= 0 && x < state.fx);
    state.order = o.length === state.fx ? o : Array.from({ length:state.fx }, (_, i) => i);
    $("src").textContent = s.src === "artnet" ? "QLC+ (Art-Net)" : "ESP";
    $("src").className = "pill " + (s.src === "artnet" ? "warn" : "ok");
    $("bo").classList.toggle("hidden", !s.blackout);
}
async function pollState() {
  if (!wsOpen) {
    try { showState(await (await fetch("/state", { cache:"no-store" })).json()); }
    catch (e) { $("src").textContent = "offline"; $("src").className = "pill bad"; }
  }
  setTimeout(pollState, 1000);
}
// The ESP is polled ~15–20× a second; between samples the browser blends
// from the previous to the newest sample at 60 fps, so fades look smooth.
// (Costs one sample of delay, ~60 ms.)
const POLL_MS = 40;
let from = new Float32Array(0), to = new Float32Array(0), out = new Float32Array(0);
let tRecv = 0, tChange = 0, span = 80, lastHex = "";
// Preferred: the box pushes the output ~30× a second over a WebSocket.
let ws = null, wsOpen = false;
function wsConnect() {
  try { ws = new WebSocket(`ws://${location.hostname}:81/`); } catch (e) { setTimeout(wsConnect, 2000); return; }
  ws.onopen = () => { wsOpen = true; ws.send("sub=dmx"); };
  ws.onmessage = (e) => {
    if (e.data.startsWith("D:")) gotDmx(e.data.slice(2));
    else if (e.data.startsWith("S:")) { try { showState(JSON.parse(e.data.slice(2))); } catch (err) {} }
  };
  ws.onclose = () => { wsOpen = false; setTimeout(wsConnect, 1000); };
  ws.onerror = () => { try { ws.close(); } catch (e) {} };
}
setInterval(() => { if (wsOpen) ws.send("p"); }, 5000);
async function pollDmx() {
  if (!document.hidden && !wsOpen) {
    try {
      gotDmx(await (await fetch("/dmx", { cache:"no-store" })).text());
    } catch (e) {}
  }
  setTimeout(pollDmx, document.hidden ? 500 : POLL_MS);
}
function gotDmx(t) {
  {
    {
      const now = performance.now();
      span = Math.min(250, Math.max(30, span * 0.8 + (now - tRecv) * 0.2));   // measured sample interval
      tRecv = now;
      if (t !== lastHex) {
        lastHex = t;
        const n = t.length >> 1;
        if (out.length !== n) { out = new Float32Array(n); from = new Float32Array(n); to = new Float32Array(n); }
        from = out.slice();                              // start from what is on screen now
        for (let i = 0; i < n; i++) to[i] = parseInt(t.substr(i * 2, 2), 16);
        tChange = now;                                   // blend starts at the change, not at every reply
        anim = true;
      }
    }
  }
}
let anim = false;
function frame() {
  if (anim) {
    const k = Math.min(1, (performance.now() - tChange) / span);
    for (let i = 0; i < out.length; i++) out[i] = from[i] + (to[i] - from[i]) * k;
    if (k >= 1) anim = false;
    draw();
  }
  requestAnimationFrame(frame);
}

// ---------- drawing ----------
const cv = $("cv"), ctx = cv.getContext("2d");
const WALL_W = 6, WALL_H = 3.5;        // metres
const TAN = Math.tan(15 * Math.PI / 180);   // half of the 30° beam
let W = 0, H = 0, dpr = 1;

function resize() {
  dpr = Math.min(window.devicePixelRatio || 1, 2);
  W = innerWidth; H = innerHeight;
  cv.width = W * dpr; cv.height = H * dpr;
}
addEventListener("resize", () => { resize(); draw(); });

function fixture(i) {
  const b = i * state.ch;
  const v = (k) => (out.length > b + k ? out[b + k] : 0) / 255;
  const dim = v(0), w = v(4);
  return { r:Math.min(1, v(1) + w), g:Math.min(1, v(2) + w), b:Math.min(1, v(3) + w), lvl:dim, strobe:v(5) > 0 };
}

function draw() {
  ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
  ctx.globalCompositeOperation = "source-over";
  ctx.fillStyle = "#050507"; ctx.fillRect(0, 0, W, H);

  // wall placement: fit 6 x 3.5 m with margins
  const sc = Math.min(W * 0.86 / WALL_W, H * 0.72 / WALL_H);
  const wx = (W - WALL_W * sc) / 2, wy = (H - WALL_H * sc) / 2 - H * 0.03;
  const ww = WALL_W * sc, wh = WALL_H * sc, floorY = wy + wh;

  ctx.fillStyle = "#16171c"; ctx.fillRect(wx, wy, ww, wh);          // backdrop
  ctx.fillStyle = "#0b0b0e"; ctx.fillRect(0, floorY, W, H - floorY); // floor

  const n = state.fx;
  let anyStrobe = false;
  for (let i = 0; i < n; i++) if (fixture(i).strobe) anyStrobe = true;
  $("st").classList.toggle("hidden", !anyStrobe);
  ctx.save();
  ctx.beginPath(); ctx.rect(wx, wy, ww, wh); ctx.clip();
  ctx.globalCompositeOperation = "lighter";                          // colours add up like light
  for (let p = 0; p < n; p++) {
    const f = fixture(state.order[p] ?? p);                          // p = pozice zleva
    if (f.lvl <= 0.002) continue;
    const xm = (p - (n - 1) / 2) * cfg.space;                       // metres from centre
    const cx = wx + ww / 2 + xm * sc;
    // pool: grows wider the further the light stands from the wall
    const width = Math.max(0.35, 2 * TAN * (cfg.dist + 1.2)) * sc;
    const hotY = floorY - Math.min(wh * 0.55, (0.25 + cfg.dist * 0.45) * sc);  // brightest spot
    const len = wh * 1.15;                                           // pool reaches up the wall
    const col = (a) => `rgba(${Math.round(f.r * 255)},${Math.round(f.g * 255)},${Math.round(f.b * 255)},${a})`;

    ctx.save();
    ctx.translate(cx, hotY);
    ctx.scale(width / len, 1);                                       // tall, narrow pool
    const g = ctx.createRadialGradient(0, -len * 0.02, 0, 0, -len * 0.42, len * 0.6);
    const a = f.lvl;
    g.addColorStop(0.00, col(0.95 * a));
    g.addColorStop(0.18, col(0.75 * a));
    g.addColorStop(0.55, col(0.32 * a));
    g.addColorStop(1.00, col(0));
    ctx.fillStyle = g;
    ctx.beginPath(); ctx.arc(0, -len * 0.42, len * 0.6, 0, Math.PI * 2); ctx.fill();
    ctx.restore();
  }
  ctx.restore();

  // fixtures on the floor (lens shows colour)
  ctx.globalCompositeOperation = "source-over";
  for (let p = 0; p < n; p++) {
    const fi = state.order[p] ?? p;
    const f = fixture(fi);
    const cx = wx + ww / 2 + (p - (n - 1) / 2) * cfg.space * sc;
    const fy = floorY + Math.min(40, cfg.dist * sc * 0.18);
    const rw = Math.max(10, 0.13 * sc), rh = rw * 0.38;
    ctx.fillStyle = "#1c1c21";
    ctx.beginPath(); ctx.ellipse(cx, fy + rh * 0.9, rw, rh * 1.4, 0, 0, Math.PI * 2); ctx.fill();
    const L = f.lvl;
    ctx.fillStyle = `rgb(${Math.round(30 + f.r * 225 * L)},${Math.round(30 + f.g * 225 * L)},${Math.round(30 + f.b * 225 * L)})`;
    ctx.beginPath(); ctx.ellipse(cx, fy, rw * 0.85, rh, 0, 0, Math.PI * 2); ctx.fill();
    ctx.fillStyle = "#8c8c99"; ctx.font = "600 13px -apple-system, sans-serif"; ctx.textAlign = "center";
    ctx.fillText(String(fi + 1), cx, fy + rh * 1.4 + 18);           // číslo světla (adresa)
  }
}

document.addEventListener("contextmenu", (e) => e.preventDefault());
document.addEventListener("gesturestart", (e) => e.preventDefault());
resize(); draw(); pollState(); pollDmx(); wsConnect(); requestAnimationFrame(frame);
</script>
</body>
</html>
)rawliteral";
