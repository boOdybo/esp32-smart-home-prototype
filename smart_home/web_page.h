#pragma once

// ═══════════════════════════════════════════════════════
//  web_page.h — واجهة الويب كاملة مضمّنة في PROGMEM
// ═══════════════════════════════════════════════════════

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="ar" dir="rtl">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Smart Home Control</title>
<style>
:root{
  --bg:#0a0c10;--bg2:#0e1118;--bg3:#12181f;
  --card:#111720;--card2:#161e2a;
  --b:#1c2838;--bb:#243040;
  --t:#b8ccdf;--td:#4a6070;--tb:#dceeff;
  --c:#4af0c8;--red:#ff5555;--orange:#f5a623;
  --blue:#4488ff;--green:#22d67a;--warn:#f5b942;
  --purple:#9b72f0;
}
*{margin:0;padding:0;box-sizing:border-box;font-family:'Segoe UI',Arial,sans-serif}
body{background:var(--bg);color:var(--t);font-size:14px;min-height:100vh}

/* Header */
.hdr{background:var(--bg2);border-bottom:1px solid var(--bb);padding:12px 20px;
  display:flex;align-items:center;justify-content:space-between;position:sticky;top:0;z-index:100}
.hdr-logo{font-size:18px;font-weight:700;color:var(--tb);display:flex;align-items:center;gap:10px}
.hdr-logo span{font-size:22px}
.hdr-info{font-size:11px;font-family:monospace;color:var(--td)}
.warmup-bar{background:rgba(245,185,66,.15);border:1px solid rgba(245,185,66,.3);
  border-radius:4px;padding:4px 10px;color:var(--warn);font-size:11px;display:none}

/* Tabs */
.tabs{display:flex;background:var(--bg2);border-bottom:1px solid var(--b);overflow-x:auto}
.tab{padding:10px 18px;cursor:pointer;font-size:12.5px;font-weight:600;
  color:var(--td);border-bottom:2px solid transparent;white-space:nowrap;transition:.2s}
.tab:hover{color:var(--t)}
.tab.on{color:var(--c);border-bottom-color:var(--c)}

/* Content */
.pane{display:none;padding:20px;max-width:1400px;margin:0 auto}
.pane.on{display:block}
.sec{font-size:16px;font-weight:700;color:var(--tb);margin-bottom:14px;display:flex;align-items:center;gap:8px}

/* Grid */
.g2{display:grid;grid-template-columns:1fr 1fr;gap:14px}
.g3{display:grid;grid-template-columns:repeat(3,1fr);gap:14px}
.g4{display:grid;grid-template-columns:repeat(4,1fr);gap:12px}
.g5{display:grid;grid-template-columns:repeat(5,1fr);gap:12px}
@media(max-width:900px){.g4,.g5{grid-template-columns:repeat(2,1fr)}}
@media(max-width:600px){.g2,.g3,.g4,.g5{grid-template-columns:1fr}}

/* Cards */
.card{background:var(--card);border:1px solid var(--b);border-radius:10px;padding:16px}
.card-ttl{font-size:12px;font-weight:700;color:var(--tb);margin-bottom:10px;
  padding-bottom:8px;border-bottom:1px solid var(--b);display:flex;align-items:center;gap:6px}

/* Sensor value box */
.sval{background:var(--card2);border:1px solid var(--b);border-radius:8px;padding:12px;
  text-align:center;position:relative}
.sval-label{font-size:10px;color:var(--td);margin-bottom:4px}
.sval-num{font-size:22px;font-weight:700;font-family:monospace;color:var(--c)}
.sval-unit{font-size:10px;color:var(--td);margin-top:2px}
.sval.alert{border-color:var(--red)!important;background:rgba(255,85,85,.08)!important}
.sval.alert .sval-num{color:var(--red)}
.sval-bar{height:4px;background:var(--b);border-radius:2px;margin-top:8px;overflow:hidden}
.sval-bar-fill{height:100%;border-radius:2px;background:var(--c);transition:.5s;width:0%}

/* Relay card */
.rcard{background:var(--card);border:1px solid var(--b);border-radius:10px;padding:14px;
  display:flex;flex-direction:column;gap:8px;transition:.2s;position:relative}
.rcard.on-state{border-color:var(--c);background:rgba(74,240,200,.05)}
.rcard.alert-state{border-color:var(--red);background:rgba(255,85,85,.06)}
.rcard-name{font-size:12px;font-weight:700;color:var(--tb);display:flex;align-items:center;gap:6px}
.rcard-sensor{font-size:10px;color:var(--td)}
.rcard-state{display:flex;align-items:center;justify-content:space-between}
.led{width:10px;height:10px;border-radius:50%;background:var(--b);flex-shrink:0;transition:.3s}
.led.on{background:var(--c);box-shadow:0 0 8px var(--c)}
.led.alert{background:var(--red);box-shadow:0 0 8px var(--red)}
.mode-badge{font-size:9px;font-family:monospace;padding:2px 6px;border-radius:3px;
  background:rgba(74,240,200,.1);color:var(--c);border:1px solid rgba(74,240,200,.25)}
.mode-badge.manual{background:rgba(245,166,35,.1);color:var(--orange);border-color:rgba(245,166,35,.3)}
.rcard-btns{display:flex;gap:6px}

/* Buttons */
.btn{padding:6px 12px;border-radius:6px;border:none;cursor:pointer;font-size:11px;
  font-weight:600;transition:.2s;font-family:inherit}
.btn-on{background:rgba(74,240,200,.15);color:var(--c);border:1px solid rgba(74,240,200,.3)}
.btn-on:hover{background:rgba(74,240,200,.25)}
.btn-off{background:rgba(255,85,85,.12);color:var(--red);border:1px solid rgba(255,85,85,.25)}
.btn-off:hover{background:rgba(255,85,85,.22)}
.btn-auto{background:rgba(155,114,240,.12);color:var(--purple);border:1px solid rgba(155,114,240,.25);flex:1}
.btn-auto:hover{background:rgba(155,114,240,.22)}
.btn-manual{background:rgba(245,166,35,.12);color:var(--orange);border:1px solid rgba(245,166,35,.25);flex:1}
.btn-manual:hover{background:rgba(245,166,35,.22)}
.btn-danger{background:rgba(255,85,85,.15);color:var(--red);border:1px solid rgba(255,85,85,.3);padding:8px 20px}
.btn-primary{background:rgba(74,240,200,.15);color:var(--c);border:1px solid rgba(74,240,200,.3);padding:8px 20px}

/* Settings */
.setting-row{display:flex;align-items:center;justify-content:space-between;padding:10px 0;
  border-bottom:1px solid var(--b)}
.setting-row:last-child{border-bottom:none}
.setting-label{font-size:12.5px;color:var(--tb)}
.setting-desc{font-size:10px;color:var(--td)}
.setting-ctrl{display:flex;align-items:center;gap:10px}
.setting-ctrl input[type=range]{width:130px;accent-color:var(--c)}
.setting-ctrl input[type=number]{background:var(--bg3);border:1px solid var(--b);
  color:var(--tb);border-radius:4px;padding:4px 8px;width:70px;font-size:12px;text-align:center}
.setting-val{font-family:monospace;font-size:12px;color:var(--c);min-width:50px;text-align:center}

/* Voice */
.voice-wrap{text-align:center;padding:30px}
.mic-btn{width:80px;height:80px;border-radius:50%;border:2px solid var(--c);
  background:rgba(74,240,200,.1);color:var(--c);font-size:32px;cursor:pointer;
  transition:.3s;margin:0 auto 20px;display:flex;align-items:center;justify-content:center}
.mic-btn:hover{background:rgba(74,240,200,.2);box-shadow:0 0 20px rgba(74,240,200,.3)}
.mic-btn.listening{background:rgba(255,85,85,.2);border-color:var(--red);color:var(--red);
  animation:pulse 1s infinite}
@keyframes pulse{0%,100%{box-shadow:0 0 0 0 rgba(255,85,85,.4)}50%{box-shadow:0 0 0 15px rgba(255,85,85,0)}}
.voice-result{background:var(--card2);border:1px solid var(--b);border-radius:8px;
  padding:12px 16px;margin:10px 0;min-height:44px;font-family:monospace;font-size:13px}
.voice-cmd-list{text-align:right;background:var(--card);border:1px solid var(--b);
  border-radius:8px;padding:14px}
.voice-cmd-list li{font-size:12px;color:var(--td);padding:4px 0;
  border-bottom:1px solid var(--b)}
.voice-cmd-list li:last-child{border-bottom:none}
.voice-cmd-list code{color:var(--c);font-family:monospace}

/* Status bar */
.status-bar{display:flex;gap:8px;flex-wrap:wrap;margin-bottom:16px}
.stat-chip{background:var(--card2);border:1px solid var(--b);border-radius:6px;
  padding:6px 12px;font-size:11px;display:flex;align-items:center;gap:6px}
.stat-chip.ok{border-color:rgba(34,214,122,.3);color:var(--green)}
.stat-chip.warn{border-color:rgba(245,185,66,.3);color:var(--warn)}
.stat-chip.err{border-color:rgba(255,85,85,.3);color:var(--red)}

/* Separator */
.sep{height:1px;background:var(--b);margin:16px 0}

/* Connection indicator */
.conn-dot{width:8px;height:8px;border-radius:50%;background:var(--red);display:inline-block;margin-left:6px}
.conn-dot.ok{background:var(--green)}

/* Toast */
.toast{position:fixed;bottom:20px;left:50%;transform:translateX(-50%);
  background:var(--card);border:1px solid var(--c);border-radius:8px;
  padding:10px 20px;font-size:13px;color:var(--c);z-index:999;
  opacity:0;transition:.3s;pointer-events:none}
.toast.show{opacity:1}

::-webkit-scrollbar{width:5px;height:5px}
::-webkit-scrollbar-track{background:var(--bg2)}
::-webkit-scrollbar-thumb{background:var(--bb);border-radius:3px}
</style>
</head>
<body>

<!-- Header -->
<div class="hdr">
  <div class="hdr-logo">
    <span>🏠</span>
    Smart Home Control
    <span class="conn-dot" id="connDot"></span>
  </div>
  <div style="display:flex;align-items:center;gap:12px">
    <div class="warmup-bar" id="warmupBar">⏳ إحماء MQ5: <span id="warmupSec">60</span>s</div>
    <div class="hdr-info" id="hdrTime">--:--:--</div>
  </div>
</div>

<!-- Tabs -->
<div class="tabs">
  <div class="tab on" onclick="showTab('overview')">📊 نظرة عامة</div>
  <div class="tab" onclick="showTab('relays')">⚡ التحكم في الريليه</div>
  <div class="tab" onclick="showTab('sensors')">🌡️ الحساسات</div>
  <div class="tab" onclick="showTab('settings')">⚙️ الإعدادات</div>
  <div class="tab" onclick="showTab('voice')">🎤 التحكم الصوتي</div>
</div>

<!-- ═══════ OVERVIEW ═══════ -->
<div id="pane-overview" class="pane on">
  <div class="status-bar" id="statusBar">
    <div class="stat-chip" id="chipGas">💨 غاز: --</div>
    <div class="stat-chip" id="chipSmoke">🔥 دخان: --</div>
    <div class="stat-chip" id="chipTemp">🌡️ حرارة: --</div>
    <div class="stat-chip" id="chipHum">💧 رطوبة: --</div>
    <div class="stat-chip" id="chipRelays">⚡ ريليه: --</div>
  </div>

  <div class="g2">
    <div>
      <div class="sec">⚡ حالة الريليه السريعة</div>
      <div class="g2" id="quickRelays"></div>
    </div>
    <div>
      <div class="sec">🌡️ قراءات سريعة</div>
      <div class="g2" id="quickSensors"></div>
    </div>
  </div>

  <div class="sep"></div>
  <div style="display:flex;gap:10px;flex-wrap:wrap">
    <button class="btn btn-danger" onclick="allOff()">🔴 إيقاف الكل</button>
    <button class="btn btn-primary" onclick="allAuto()">🤖 كل الريليه — تلقائي</button>
  </div>
</div>

<!-- ═══════ RELAYS ═══════ -->
<div id="pane-relays" class="pane">
  <div class="sec">⚡ التحكم في الريليه — 14 قناة</div>
  <div style="font-size:11.5px;color:var(--td);margin-bottom:14px">
    الوضع التلقائي: يتحكم النظام حسب الحساسات | الوضع اليدوي: أنت تتحكم بغض النظر عن الحساسات
  </div>
  <div class="g4" id="relayGrid"></div>
</div>

<!-- ═══════ SENSORS ═══════ -->
<div id="pane-sensors" class="pane">
  <div class="sec">🌫️ حساسات الغاز والدخان — MQ5</div>
  <div class="g5" id="mq5Grid"></div>

  <div class="sep"></div>
  <div class="sec">🌡️ حرارة ورطوبة — DHT22</div>
  <div class="g4" id="dhtGrid"></div>

  <div class="sep"></div>
  <div class="sec">💡 حساسات الإضاءة — LDR</div>
  <div class="g5" id="ldrGrid"></div>

  <div class="sep"></div>
  <div class="sec">📡 حساسات المسافة — Ultrasonic</div>
  <div class="g3" id="usGrid"></div>
</div>

<!-- ═══════ SETTINGS ═══════ -->
<div id="pane-settings" class="pane">
  <div class="sec">⚙️ العتبات والإعدادات</div>
  <div class="card" style="margin-bottom:14px">
    <div class="card-ttl">🌫️ حساسات الغاز والدخان (MQ5)</div>
    <div class="setting-row">
      <div><div class="setting-label">عتبة الغاز — مطبخ</div><div class="setting-desc">MQ5 #1 | فوق هذا تشتغل مروحة المطبخ</div></div>
      <div class="setting-ctrl">
        <input type="range" min="0.5" max="3.3" step="0.05" id="sGasThr" oninput="syncSet('gasThr',this.value)">
        <span class="setting-val" id="vGasThr">1.5 V</span>
      </div>
    </div>
    <div class="setting-row">
      <div><div class="setting-label">عتبة الدخان — مضخات</div><div class="setting-desc">MQ5 #2-5 | فوق هذا تشتغل المضخات</div></div>
      <div class="setting-ctrl">
        <input type="range" min="0.5" max="3.3" step="0.05" id="sSmokeThr" oninput="syncSet('smokeThr',this.value)">
        <span class="setting-val" id="vSmokeThr">1.5 V</span>
      </div>
    </div>
  </div>

  <div class="card" style="margin-bottom:14px">
    <div class="card-ttl">🌡️ حرارة ورطوبة (DHT22)</div>
    <div class="setting-row">
      <div><div class="setting-label">عتبة درجة الحرارة</div><div class="setting-desc">فوق هذا تشتغل مراوح المناطق</div></div>
      <div class="setting-ctrl">
        <input type="range" min="20" max="45" step="0.5" id="sTempThr" oninput="syncSet('tempThr',this.value)">
        <span class="setting-val" id="vTempThr">30 °C</span>
      </div>
    </div>
    <div class="setting-row">
      <div><div class="setting-label">عتبة الرطوبة</div><div class="setting-desc">فوق هذا تشتغل مراوح المناطق</div></div>
      <div class="setting-ctrl">
        <input type="range" min="30" max="100" step="1" id="sHumThr" oninput="syncSet('humThr',this.value)">
        <span class="setting-val" id="vHumThr">70 %</span>
      </div>
    </div>
  </div>

  <div class="card" style="margin-bottom:14px">
    <div class="card-ttl">🏠 الإضاءة الذكية</div>
    <div class="setting-row">
      <div><div class="setting-label">عتبة الظلام (LDR)</div><div class="setting-desc">أقل من هذا = مظلم → إضاءة مسموح</div></div>
      <div class="setting-ctrl">
        <input type="range" min="0.1" max="3.0" step="0.05" id="sDarkThr" oninput="syncSet('darkThr',this.value)">
        <span class="setting-val" id="vDarkThr">1.0 V</span>
      </div>
    </div>
    <div class="setting-row">
      <div><div class="setting-label">مسافة الحضور (Ultrasonic)</div><div class="setting-desc">أقل من هذا = يوجد شخص في الغرفة</div></div>
      <div class="setting-ctrl">
        <input type="range" min="30" max="400" step="10" id="sDistThr" oninput="syncSet('distThr',this.value)">
        <span class="setting-val" id="vDistThr">150 cm</span>
      </div>
    </div>
  </div>

  <div style="display:flex;gap:10px">
    <button class="btn btn-primary" onclick="saveSettings()">💾 حفظ في الذاكرة</button>
    <button class="btn btn-danger" onclick="resetDefaults()">↩️ استعادة الافتراضي</button>
  </div>
</div>

<!-- ═══════ VOICE ═══════ -->
<div id="pane-voice" class="pane">
  <div class="sec">🎤 التحكم الصوتي</div>

  <div class="g2">
    <div class="card">
      <div class="card-ttl">🎙️ التعرف على الصوت</div>
      <div class="voice-wrap">
        <div class="mic-btn" id="micBtn" onclick="toggleVoice()">🎤</div>
        <div style="font-size:12px;color:var(--td);margin-bottom:10px">اضغط للتحدث</div>
        <div class="voice-result" id="voiceResult">في انتظار الأمر الصوتي...</div>
        <div class="voice-result" id="voiceAction" style="color:var(--c);margin-top:6px"></div>
      </div>
      <div style="display:flex;gap:8px;margin-top:4px">
        <select id="voiceLang" style="background:var(--bg3);border:1px solid var(--b);color:var(--t);border-radius:4px;padding:4px 8px;flex:1;font-family:inherit">
          <option value="ar-SA">عربي</option>
          <option value="en-US">English</option>
        </select>
      </div>
    </div>

    <div class="card">
      <div class="card-ttl">📋 الأوامر المتاحة</div>
      <ul class="voice-cmd-list">
        <li><code>تشغيل مروحة المطبخ</code> / <code>kitchen fan on</code></li>
        <li><code>وقف مروحة المطبخ</code> / <code>kitchen fan off</code></li>
        <li><code>تشغيل الأنوار</code> / <code>lights on</code></li>
        <li><code>وقف الأنوار</code> / <code>lights off</code></li>
        <li><code>تشغيل المراوح</code> / <code>fans on</code></li>
        <li><code>وقف المراوح</code> / <code>fans off</code></li>
        <li><code>تشغيل الريليه [رقم]</code> / <code>relay [N] on</code></li>
        <li><code>وقف الريليه [رقم]</code> / <code>relay [N] off</code></li>
        <li><code>ريليه [رقم] تلقائي</code> / <code>relay [N] auto</code></li>
        <li><code>إيقاف الكل</code> / <code>all off</code></li>
        <li><code>كل شيء تلقائي</code> / <code>all auto</code></li>
      </ul>
    </div>
  </div>
</div>

<!-- Toast -->
<div class="toast" id="toast"></div>

<script>
// ─── State ───
let ws = null;
let state = {sensors:{}, relays:[], cfg:{}, warmup:0};
let settings = {};
let recognition = null;
let voiceActive = false;

const RELAY_NAMES = [
  '', // 1-indexed
  'مروحة المطبخ', 'مضخة 1', 'مضخة 2', 'مضخة 3', 'مضخة 4',
  'مروحة 1', 'مروحة 2', 'مروحة 3', 'مروحة 4',
  'لمبة غرفة 1', 'لمبة غرفة 2', 'لمبة غرفة 3',
  'لمبة مطبخ', 'لمبة حمام'
];
const RELAY_ICONS = ['','🌀','💧','💧','💧','💧','💀','💀','💀','💀','💡','💡','💡','💡','💡'];
const RELAY_SENSOR = [
  '','MQ5#1 غاز','MQ5#2 دخان','MQ5#3 دخان','MQ5#4 دخان','MQ5#5 دخان',
  'DHT22#1','DHT22#2','DHT22#3','DHT22#4',
  'US#1+LDR#1','US#2+LDR#2','US#3+LDR#3','LDR#4','LDR#5'
];

// ─── WebSocket ───
function connect() {
  ws = new WebSocket('ws://' + location.hostname + '/ws');
  ws.onopen = () => {
    document.getElementById('connDot').classList.add('ok');
  };
  ws.onclose = () => {
    document.getElementById('connDot').classList.remove('ok');
    setTimeout(connect, 3000);
  };
  ws.onmessage = e => {
    try {
      const d = JSON.parse(e.data);
      if (d.type === 'state') handleState(d);
    } catch(err) {}
  };
}

function send(obj) {
  if (ws && ws.readyState === 1) ws.send(JSON.stringify(obj));
}

// ─── State Handler ───
function handleState(d) {
  state = d;
  settings = d.cfg || {};

  // Warmup
  const wb = document.getElementById('warmupBar');
  if (d.warmup > 0) {
    wb.style.display = 'block';
    document.getElementById('warmupSec').textContent = d.warmup;
  } else {
    wb.style.display = 'none';
  }

  // Time
  const now = new Date();
  document.getElementById('hdrTime').textContent = now.toLocaleTimeString('ar-SA');

  // Update UI
  updateStatusBar(d);
  updateRelayGrid(d.relays);
  updateSensors(d.sensors);
  updateSettings(d.cfg);
  updateQuick(d);
}

// ─── Status Bar ───
function updateStatusBar(d) {
  const s = d.sensors;
  const gasOk = s.mq5 && s.mq5[0] < (d.cfg.gasThr || 1.5);
  const smokeOk = s.mq5 && s.mq5.slice(1).every(v => v < (d.cfg.smokeThr || 1.5));
  const activeRelays = (d.relays || []).filter(r => r.state).length;

  const maxTemp = s.temp ? Math.max(...s.temp.filter(t=>t>0)) : 0;
  const maxHum = s.hum ? Math.max(...s.hum.filter(h=>h>0)) : 0;

  el('chipGas').className = 'stat-chip ' + (gasOk ? 'ok' : 'err');
  el('chipGas').textContent = '💨 غاز: ' + (s.mq5 ? s.mq5[0].toFixed(2)+'V' : '--');

  el('chipSmoke').className = 'stat-chip ' + (smokeOk ? 'ok' : 'err');
  el('chipSmoke').textContent = '🔥 دخان: ' + (smokeOk ? 'آمن' : 'تنبيه!');

  el('chipTemp').className = 'stat-chip ' + (maxTemp > (d.cfg.tempThr||30) ? 'warn' : 'ok');
  el('chipTemp').textContent = '🌡️ ' + (maxTemp>0 ? maxTemp.toFixed(1)+'°C' : '--');

  el('chipHum').className = 'stat-chip ' + (maxHum > (d.cfg.humThr||70) ? 'warn' : 'ok');
  el('chipHum').textContent = '💧 ' + (maxHum>0 ? maxHum.toFixed(0)+'%' : '--');

  el('chipRelays').className = 'stat-chip ' + (activeRelays>0 ? 'warn' : 'ok');
  el('chipRelays').textContent = '⚡ نشط: ' + activeRelays + '/14';
}

// ─── Quick Overview ───
function updateQuick(d) {
  const qr = el('quickRelays');
  qr.innerHTML = '';
  (d.relays||[]).slice(0,6).forEach(r => {
    qr.innerHTML += `<div class="sval ${r.state?'alert':''}">
      <div class="sval-label">${RELAY_ICONS[r.id]} ${RELAY_NAMES[r.id]}</div>
      <div class="sval-num" style="font-size:14px">${r.state?'تشغيل':'إيقاف'}</div>
      <div class="sval-unit">${r.mode?'يدوي':'تلقائي'}</div>
    </div>`;
  });

  const qs = el('quickSensors');
  qs.innerHTML = '';
  const s = d.sensors;
  if (s.mq5) qs.innerHTML += valBox('MQ5 مطبخ', s.mq5[0].toFixed(2), 'V', s.mq5[0]>(d.cfg.gasThr||1.5));
  if (s.temp && s.temp[0]>0) qs.innerHTML += valBox('حرارة 1', s.temp[0].toFixed(1), '°C', s.temp[0]>(d.cfg.tempThr||30));
  if (s.hum && s.hum[0]>0) qs.innerHTML += valBox('رطوبة 1', s.hum[0].toFixed(0), '%', s.hum[0]>(d.cfg.humThr||70));
  if (s.dist) qs.innerHTML += valBox('مسافة 1', s.dist[0]<0?'--':s.dist[0].toFixed(0), 'cm', false);
}

function valBox(label, val, unit, alert) {
  return `<div class="sval ${alert?'alert':''}">
    <div class="sval-label">${label}</div>
    <div class="sval-num">${val}</div>
    <div class="sval-unit">${unit}</div>
  </div>`;
}

// ─── Relay Grid ───
function updateRelayGrid(relays) {
  const g = el('relayGrid');
  if (!relays || !relays.length) return;
  g.innerHTML = '';
  relays.forEach(r => {
    const manual = r.mode === 1;
    g.innerHTML += `
    <div class="rcard ${r.state?(r.id<=5&&r.state?'alert-state':'on-state'):''}" id="rc${r.id}">
      <div class="rcard-name">
        <div class="led ${r.state?(r.id<=5?'alert':'on'):''}"></div>
        ${RELAY_ICONS[r.id]} R${r.id}: ${RELAY_NAMES[r.id]}
      </div>
      <div class="rcard-sensor" style="font-size:9px">${RELAY_SENSOR[r.id]}</div>
      <div class="rcard-state">
        <span style="font-size:11px;font-family:monospace;color:${r.state?'var(--c)':'var(--td)'}">
          ${r.state?'▶ تشغيل':'◼ إيقاف'}
        </span>
        <span class="mode-badge ${manual?'manual':''}">${manual?'يدوي':'تلقائي'}</span>
      </div>
      <div class="rcard-btns">
        <button class="btn ${manual?'btn-auto':'btn-manual'}" onclick="toggleMode(${r.id},${manual?0:1})">
          ${manual?'🤖 تلقائي':'🖐 يدوي'}
        </button>
      </div>
      ${manual ? `<div class="rcard-btns">
        <button class="btn btn-on" onclick="relaySet(${r.id},true)">تشغيل</button>
        <button class="btn btn-off" onclick="relaySet(${r.id},false)">إيقاف</button>
      </div>` : ''}
    </div>`;
  });
}

// ─── Sensors ───
function updateSensors(s) {
  if (!s) return;
  const cfg = state.cfg || {};

  // MQ5
  const mq5g = el('mq5Grid');
  if (s.mq5 && mq5g) {
    const labels = ['مطبخ (غاز)','دخان 1','دخان 2','دخان 3','دخان 4'];
    const thrs = [cfg.gasThr||1.5, cfg.smokeThr||1.5, cfg.smokeThr||1.5, cfg.smokeThr||1.5, cfg.smokeThr||1.5];
    mq5g.innerHTML = s.mq5.map((v,i)=>`
      <div class="sval ${v>thrs[i]?'alert':''}">
        <div class="sval-label">MQ5 #${i+1} ${labels[i]}</div>
        <div class="sval-num">${v.toFixed(3)}</div>
        <div class="sval-unit">Volt</div>
        <div class="sval-bar"><div class="sval-bar-fill ${v>thrs[i]?'':''}
          " style="width:${Math.min(v/3.3*100,100)}%;background:${v>thrs[i]?'var(--red)':'var(--c)'}"></div></div>
        <div style="font-size:9px;color:var(--td);margin-top:4px">عتبة: ${thrs[i].toFixed(2)}V</div>
      </div>`).join('');
  }

  // DHT
  const dhtg = el('dhtGrid');
  if (s.temp && dhtg) {
    dhtg.innerHTML = s.temp.map((t,i)=>`
      <div class="sval ${t>(cfg.tempThr||30)||s.hum[i]>(cfg.humThr||70)?'alert':''}">
        <div class="sval-label">DHT22 #${i+1}</div>
        <div class="sval-num">${t>0?t.toFixed(1):'--'}</div>
        <div class="sval-unit">°C</div>
        <div style="margin-top:4px;font-size:12px;color:var(--c)">${s.hum[i]>0?s.hum[i].toFixed(0)+'%':'--'} رطوبة</div>
      </div>`).join('');
  }

  // LDR
  const ldrg = el('ldrGrid');
  if (s.ldr && ldrg) {
    const ldrN = ['غرفة 1','غرفة 2','غرفة 3','مطبخ','حمام'];
    const dark = cfg.darkThr || 1.0;
    ldrg.innerHTML = s.ldr.map((v,i)=>`
      <div class="sval">
        <div class="sval-label">LDR #${i+1} ${ldrN[i]}</div>
        <div class="sval-num">${v.toFixed(3)}</div>
        <div class="sval-unit">Volt</div>
        <div style="margin-top:4px;font-size:10px;color:${v<dark?'var(--warn)':'var(--green)'}">
          ${v<dark?'🌑 مظلم':'☀️ مضيء'}
        </div>
      </div>`).join('');
  }

  // Ultrasonic
  const usg = el('usGrid');
  if (s.dist && usg) {
    const rooms = ['غرفة 1','غرفة 2','غرفة 3'];
    const dThr = cfg.distThr || 150;
    usg.innerHTML = s.dist.map((d,i)=>`
      <div class="sval ${d>0&&d<dThr?'alert':''}">
        <div class="sval-label">Ultrasonic ${rooms[i]}</div>
        <div class="sval-num">${d<0?'--':d.toFixed(0)}</div>
        <div class="sval-unit">cm</div>
        <div style="margin-top:4px;font-size:10px;color:${d>0&&d<dThr?'var(--warn)':'var(--td)'}">
          ${d>0&&d<dThr?'👤 يوجد شخص':'👻 فارغ'}
        </div>
      </div>`).join('');
  }
}

// ─── Settings ───
function updateSettings(cfg) {
  if (!cfg) return;
  const fields = {gasThr:'V',smokeThr:'V',tempThr:'°C',humThr:'%',darkThr:'V',distThr:'cm'};
  for (const [k,unit] of Object.entries(fields)) {
    const slider = el('s'+k.charAt(0).toUpperCase()+k.slice(1));
    const val = el('v'+k.charAt(0).toUpperCase()+k.slice(1));
    if (slider && cfg[k] !== undefined) {
      slider.value = cfg[k];
      val.textContent = parseFloat(cfg[k]).toFixed(k==='distThr'?0:2) + ' ' + unit;
    }
  }
}

function syncSet(key, value) {
  const capKey = key.charAt(0).toUpperCase() + key.slice(1);
  const units = {GasThr:'V',SmokeThr:'V',TempThr:'°C',HumThr:'%',DarkThr:'V',DistThr:'cm'};
  const u = units[capKey] || '';
  const decimals = key==='distThr'?0:key.endsWith('Thr')&&(key==='tempThr'||key==='humThr')?1:2;
  el('v'+capKey).textContent = parseFloat(value).toFixed(decimals) + ' ' + u;
}

function saveSettings() {
  const keys = ['gasThr','smokeThr','tempThr','humThr','darkThr','distThr'];
  const cfg = {};
  keys.forEach(k => {
    const el2 = document.getElementById('s'+k.charAt(0).toUpperCase()+k.slice(1));
    if (el2) cfg[k] = parseFloat(el2.value);
  });
  send({cmd:'cfg', data:cfg});
  toast('✅ تم الحفظ في الذاكرة');
}

function resetDefaults() {
  send({cmd:'cfgReset'});
  toast('↩️ تمت استعادة الافتراضيات');
}

// ─── Relay Control ───
function relaySet(id, state) {
  send({cmd:'relay', id, mode:1, state});
  toast(`R${id}: ${state?'تشغيل':'إيقاف'}`);
}

function toggleMode(id, mode) {
  send({cmd:'relay', id, mode, state: false});
  toast(`R${id}: ${mode?'يدوي':'تلقائي'}`);
}

function allOff() {
  send({cmd:'allOff'});
  toast('🔴 تم إيقاف الكل');
}

function allAuto() {
  send({cmd:'allAuto'});
  toast('🤖 كل الريليه في الوضع التلقائي');
}

function allLights(state) {
  [10,11,12,13,14].forEach(id => send({cmd:'relay',id,mode:1,state}));
  toast(`💡 أنوار: ${state?'تشغيل':'إيقاف'}`);
}

function allFans(state) {
  [1,6,7,8,9].forEach(id => send({cmd:'relay',id,mode:1,state}));
  toast(`🌀 مراوح: ${state?'تشغيل':'إيقاف'}`);
}

// ─── Voice ───
function toggleVoice() {
  if (!('webkitSpeechRecognition' in window || 'SpeechRecognition' in window)) {
    toast('⚠️ المتصفح لا يدعم التعرف الصوتي — استخدم Chrome');
    return;
  }
  if (voiceActive) { recognition && recognition.stop(); return; }
  startVoice();
}

function startVoice() {
  const SR = window.SpeechRecognition || window.webkitSpeechRecognition;
  recognition = new SR();
  recognition.lang = el('voiceLang').value;
  recognition.continuous = false;
  recognition.interimResults = false;

  recognition.onstart = () => {
    voiceActive = true;
    el('micBtn').classList.add('listening');
    el('voiceResult').textContent = '🎙️ يستمع...';
  };
  recognition.onresult = e => {
    const text = e.results[0][0].transcript;
    el('voiceResult').textContent = '"' + text + '"';
    processVoiceCommand(text.toLowerCase().trim());
  };
  recognition.onerror = e => {
    el('voiceResult').textContent = 'خطأ: ' + e.error;
  };
  recognition.onend = () => {
    voiceActive = false;
    el('micBtn').classList.remove('listening');
  };
  recognition.start();
}

function processVoiceCommand(text) {
  let action = null;

  // Arabic patterns
  if (/مروحة.*مطبخ.*تشغيل|تشغيل.*مروحة.*مطبخ/.test(text)) action = () => relaySet(1, true);
  else if (/مروحة.*مطبخ.*وقف|وقف.*مروحة.*مطبخ|إيقاف.*مروحة.*مطبخ/.test(text)) action = () => relaySet(1, false);
  else if (/تشغيل.*أنوار|أنوار.*تشغيل/.test(text)) action = () => allLights(true);
  else if (/وقف.*أنوار|إيقاف.*أنوار|أنوار.*وقف/.test(text)) action = () => allLights(false);
  else if (/تشغيل.*مراوح|مراوح.*تشغيل/.test(text)) action = () => allFans(true);
  else if (/وقف.*مراوح|إيقاف.*مراوح/.test(text)) action = () => allFans(false);
  else if (/إيقاف.*الكل|وقف.*الكل|الكل.*وقف/.test(text)) action = () => allOff();
  else if (/تلقائي/.test(text)) action = () => allAuto();

  // Number extraction for relay commands
  const numMap = {'واحد':1,'اثنين':2,'اتنين':2,'ثلاثة':3,'تلاتة':3,'أربعة':4,'اربعة':4,'خمسة':5,'ستة':6,'سبعة':7,'ثمانية':8,'تسعة':9,'عشرة':10,'احدعشر':11,'اثنعشر':12,'ثلثعشر':13,'اربعطاشر':14};
  const numWords = Object.keys(numMap).join('|');
  const arRelayOn = new RegExp(`تشغيل.*ريليه.*(${numWords}|\\d+)`);
  const arRelayOff = new RegExp(`(وقف|إيقاف).*ريليه.*(${numWords}|\\d+)`);

  let m;
  if (!action && (m = text.match(arRelayOn))) {
    const n = parseInt(m[2]) || numMap[m[2]];
    if (n >= 1 && n <= 14) action = () => relaySet(n, true);
  }
  if (!action && (m = text.match(arRelayOff))) {
    const n = parseInt(m[3]) || numMap[m[3]];
    if (n >= 1 && n <= 14) action = () => relaySet(n, false);
  }

  // English patterns
  if (!action && /kitchen fan on/.test(text)) action = () => relaySet(1, true);
  else if (!action && /kitchen fan off/.test(text)) action = () => relaySet(1, false);
  else if (!action && /lights? on/.test(text)) action = () => allLights(true);
  else if (!action && /lights? off/.test(text)) action = () => allLights(false);
  else if (!action && /fans? on/.test(text)) action = () => allFans(true);
  else if (!action && /fans? off/.test(text)) action = () => allFans(false);
  else if (!action && /all off/.test(text)) action = () => allOff();
  else if (!action && /all auto/.test(text)) action = () => allAuto();

  if (!action) {
    const enRelay = text.match(/relay (\d+) (on|off|auto)/);
    if (enRelay) {
      const id = parseInt(enRelay[1]);
      if (id >= 1 && id <= 14) {
        if (enRelay[2] === 'auto') action = () => toggleMode(id, 0);
        else action = () => relaySet(id, enRelay[2] === 'on');
      }
    }
  }

  if (action) {
    action();
    el('voiceAction').textContent = '✅ تم تنفيذ الأمر';
  } else {
    el('voiceAction').textContent = '❓ لم يتم التعرف على الأمر';
  }
}

// ─── Tabs ───
function showTab(id) {
  document.querySelectorAll('.pane').forEach(p => p.classList.remove('on'));
  document.querySelectorAll('.tab').forEach(t => t.classList.remove('on'));
  document.getElementById('pane-'+id).classList.add('on');
  event.currentTarget.classList.add('on');
}

// ─── Utils ───
function el(id) { return document.getElementById(id); }

function toast(msg, dur=2500) {
  const t = el('toast');
  t.textContent = msg;
  t.classList.add('show');
  setTimeout(() => t.classList.remove('show'), dur);
}

// ─── Init ───
connect();
</script>
</body>
</html>
)rawliteral";
