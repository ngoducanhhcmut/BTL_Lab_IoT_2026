#include "task_webserver.h"
#include "shared_data.h"
#include <WiFi.h>
#include <WebServer.h>
#include <ArduinoJson.h>

static WebServer server(80);

// Dashboard voi SVG gauge, line chart lich su, animated alert
static const char INDEX_HTML[] PROGMEM = R"rawhtml(
<!DOCTYPE html><html lang='vi'><head>
<meta charset='UTF-8'>
<meta name='viewport' content='width=device-width,initial-scale=1'>
<title>YoloUNO Dashboard</title>
<style>
*{box-sizing:border-box;margin:0;padding:0}
body{font-family:Arial,sans-serif;background:#0d1117;color:#e6edf3;padding:10px}
h1{color:#58a6ff;text-align:center;font-size:1.3em;padding:8px 0 2px}
.sub{color:#8b949e;text-align:center;font-size:11px;margin-bottom:10px}
.g2{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin-bottom:8px}
.card{background:#161b22;border:1px solid #30363d;border-radius:10px;padding:12px}
.ctitle{color:#8b949e;font-size:10px;font-weight:bold;text-transform:uppercase;letter-spacing:1px;margin-bottom:6px}
/* SVG Gauge */
.gauge-svg{display:block;width:100%;height:auto}
.gval{font-size:16px;font-weight:bold;fill:#e6edf3}
.gunit{font-size:9px;fill:#8b949e}
/* State box */
.sbox{border-radius:10px;padding:12px;text-align:center;transition:background .5s}
.slbl{font-size:10px;color:rgba(255,255,255,.6);margin-bottom:4px}
.sval{font-size:1.9em;font-weight:bold}
@keyframes pulse{0%,100%{opacity:1;transform:scale(1)}50%{opacity:.5;transform:scale(.95)}}
.crit{animation:pulse .7s infinite}
/* Anomaly bar */
.bbar{background:#21262d;border-radius:4px;height:10px;margin-top:6px;overflow:hidden}
.bfill{height:100%;border-radius:4px;background:linear-gradient(90deg,#238636 0%,#d29922 50%,#f85149 100%);transition:width .8s}
.brow{display:flex;justify-content:space-between;font-size:10px;color:#8b949e;margin-top:3px}
/* Chart */
.chart-wrap{width:100%;height:72px;margin-top:4px}
.chart-wrap svg{width:100%;height:100%}
/* Devices */
.drow{display:flex;align-items:center;justify-content:space-between;padding:7px 0;border-bottom:1px solid #21262d}
.drow:last-child{border-bottom:none}
.dname{font-size:12px}
.badge{display:inline-block;padding:2px 9px;border-radius:20px;font-size:11px;font-weight:bold;margin-top:3px}
.on{background:#238636;color:#fff}.off{background:#21262d;color:#8b949e}
.btn{background:#21262d;color:#cdd9e5;border:1px solid #444c56;padding:5px 12px;border-radius:6px;cursor:pointer;font-size:12px}
.btn:hover{background:#30363d}
.aval{font-size:1.5em;font-weight:bold;color:#d29922;margin-top:2px}
.footer{display:flex;justify-content:space-between;font-size:10px;color:#8b949e;padding:4px 8px;background:#161b22;border-radius:8px;margin-top:8px}
.legend{display:flex;gap:10px;font-size:10px;color:#8b949e;margin-top:4px}
.ldot{display:inline-block;width:8px;height:3px;border-radius:2px;margin-right:3px;vertical-align:middle}
</style>
</head><body>
<h1>YoloUNO — IoT Dashboard</h1>
<p class='sub'>FreeRTOS 6 Tasks | Mutex | TinyML | <span id='upd'>...</span></p>

<!-- Gauges -->
<div class='g2'>
  <div class='card'>
    <div class='ctitle'>Nhiet do</div>
    <svg class='gauge-svg' viewBox='0 0 120 68'>
      <path d='M12,64 A52,52 0 0,1 108,64' fill='none' stroke='#21262d' stroke-width='10' stroke-linecap='round'/>
      <path id='tgauge' d='M12,64 A52,52 0 0,1 108,64' fill='none' stroke='#58a6ff' stroke-width='10' stroke-linecap='round' stroke-dasharray='0 163.4' style='transition:stroke-dasharray .8s,stroke .5s'/>
      <text id='tval' x='60' y='60' text-anchor='middle' class='gval'>--</text>
      <text x='60' y='70' text-anchor='middle' class='gunit'>°C</text>
    </svg>
  </div>
  <div class='card'>
    <div class='ctitle'>Do am</div>
    <svg class='gauge-svg' viewBox='0 0 120 68'>
      <path d='M12,64 A52,52 0 0,1 108,64' fill='none' stroke='#21262d' stroke-width='10' stroke-linecap='round'/>
      <path id='hgauge' d='M12,64 A52,52 0 0,1 108,64' fill='none' stroke='#3fb950' stroke-width='10' stroke-linecap='round' stroke-dasharray='0 163.4' style='transition:stroke-dasharray .8s,stroke .5s'/>
      <text id='hval' x='60' y='60' text-anchor='middle' class='gval'>--</text>
      <text x='60' y='70' text-anchor='middle' class='gunit'>%</text>
    </svg>
  </div>
</div>

<!-- State + Anomaly -->
<div class='g2'>
  <div class='sbox' id='stbox' style='background:#1c2b1c'>
    <div class='slbl'>Trang thai he thong</div>
    <div class='sval' id='stval' style='color:#3fb950'>--</div>
  </div>
  <div class='card'>
    <div class='ctitle'>TinyML Anomaly</div>
    <div class='aval' id='aval'>--</div>
    <div class='bbar'><div class='bfill' id='abar' style='width:0'></div></div>
    <div class='brow'><span>0.0 binh thuong</span><span>1.0 bat thuong</span></div>
  </div>
</div>

<!-- History chart -->
<div class='card' style='margin-bottom:8px'>
  <div class='ctitle'>Xu huong 20 lan doc gan nhat</div>
  <div class='chart-wrap'>
    <svg viewBox='0 0 200 64' preserveAspectRatio='none'>
      <defs>
        <linearGradient id='tgrad' x1='0' y1='0' x2='0' y2='1'>
          <stop offset='0%' stop-color='#58a6ff' stop-opacity='.3'/>
          <stop offset='100%' stop-color='#58a6ff' stop-opacity='0'/>
        </linearGradient>
        <linearGradient id='hgrad' x1='0' y1='0' x2='0' y2='1'>
          <stop offset='0%' stop-color='#3fb950' stop-opacity='.3'/>
          <stop offset='100%' stop-color='#3fb950' stop-opacity='0'/>
        </linearGradient>
      </defs>
      <!-- grid lines -->
      <line x1='0' y1='16' x2='200' y2='16' stroke='#21262d' stroke-width='.5'/>
      <line x1='0' y1='32' x2='200' y2='32' stroke='#21262d' stroke-width='.5'/>
      <line x1='0' y1='48' x2='200' y2='48' stroke='#21262d' stroke-width='.5'/>
      <polygon id='tarea' points='' fill='url(#tgrad)'/>
      <polygon id='harea' points='' fill='url(#hgrad)'/>
      <polyline id='tline' points='' fill='none' stroke='#58a6ff' stroke-width='1.8' stroke-linejoin='round'/>
      <polyline id='hline' points='' fill='none' stroke='#3fb950' stroke-width='1.8' stroke-linejoin='round'/>
    </svg>
  </div>
  <div class='legend'>
    <span><span class='ldot' style='background:#58a6ff'></span>Nhiet do (15-45°C)</span>
    <span><span class='ldot' style='background:#3fb950'></span>Do am (0-100%)</span>
  </div>
</div>

<!-- Devices -->
<div class='card' style='margin-bottom:8px'>
  <div class='ctitle'>Dieu khien thiet bi</div>
  <div class='drow'>
    <div><div class='dname'>Den Board (GPIO48)</div><span class='badge off' id='s1'>TAT</span></div>
    <button class='btn' onclick='tgl1()'>BAT / TAT</button>
  </div>
  <div class='drow'>
    <div><div class='dname'>Den Module (D5 — GPIO5)</div><span class='badge off' id='s2'>TAT</span></div>
    <button class='btn' onclick='tgl2()'>BAT / TAT</button>
  </div>
</div>

<div class='footer'>
  <span>WiFi CoreIOT: <b id='wf'>--</b></span>
  <span>AP: YoloUNO_BTL | 192.168.4.1</span>
</div>

<script>
var ARC = 163.4; // pi * 52 (ban kinh gauge)
var hist = [];

function setGauge(id, pct, c) {
  var el = document.getElementById(id);
  var v = Math.min(1, Math.max(0, pct));
  el.setAttribute('stroke-dasharray', (v * ARC).toFixed(1) + ' ' + ARC);
  el.setAttribute('stroke', c);
}

function drawChart() {
  var n = hist.length;
  if (n < 2) return;
  var W = 200, H = 64, pad = 4;
  var tpts = '', hpts = '';
  var tarea = '', harea = '';
  var baseY = H - pad;
  for (var i = 0; i < n; i++) {
    var x = pad + i / (n - 1) * (W - 2*pad);
    // T: 15-45 range
    var ty = H - pad - (Math.min(45, Math.max(15, hist[i].t)) - 15) / 30 * (H - 2*pad);
    // H: 0-100 range
    var hy = H - pad - Math.min(100, Math.max(0, hist[i].h)) / 100 * (H - 2*pad);
    tpts += x.toFixed(1) + ',' + ty.toFixed(1) + ' ';
    hpts += x.toFixed(1) + ',' + hy.toFixed(1) + ' ';
    if (i === 0) {
      tarea = x.toFixed(1) + ',' + baseY + ' ' + x.toFixed(1) + ',' + ty.toFixed(1) + ' ';
      harea = x.toFixed(1) + ',' + baseY + ' ' + x.toFixed(1) + ',' + hy.toFixed(1) + ' ';
    } else {
      tarea += x.toFixed(1) + ',' + ty.toFixed(1) + ' ';
      harea += x.toFixed(1) + ',' + hy.toFixed(1) + ' ';
    }
    if (i === n - 1) {
      tarea += x.toFixed(1) + ',' + baseY;
      harea += x.toFixed(1) + ',' + baseY;
    }
  }
  document.getElementById('tline').setAttribute('points', tpts);
  document.getElementById('hline').setAttribute('points', hpts);
  document.getElementById('tarea').setAttribute('points', tarea);
  document.getElementById('harea').setAttribute('points', harea);
}

var ST_BG    = ['#1c2b1c','#2d2600','#2d1010'];
var ST_COLOR = ['#3fb950','#d29922','#f85149'];
var ST_LABEL = ['NORMAL','WARNING','CRITICAL'];

function upd() {
  fetch('/data').then(function(r){return r.json();}).then(function(d){
    var now = new Date();
    document.getElementById('upd').textContent =
      'Cap nhat ' + String(now.getHours()).padStart(2,'0') + ':' +
      String(now.getMinutes()).padStart(2,'0') + ':' +
      String(now.getSeconds()).padStart(2,'0');

    var t = d.temperature, h = d.humidity;
    document.getElementById('tval').textContent = t.toFixed(1);
    document.getElementById('hval').textContent = h.toFixed(1);

    // Gauges: T 15-45, H 0-100
    var tPct = (t - 15) / 30;
    var tColor = tPct > 0.8 ? '#f85149' : tPct > 0.5 ? '#d29922' : '#58a6ff';
    setGauge('tgauge', tPct, tColor);
    var hPct = h / 100;
    var hColor = hPct > 0.75 ? '#f85149' : hPct > 0.6 ? '#d29922' : '#3fb950';
    setGauge('hgauge', hPct, hColor);

    // State
    var s = d.state || 0;
    var sb = document.getElementById('stbox');
    var sv = document.getElementById('stval');
    sb.style.background = ST_BG[s];
    sv.textContent = ST_LABEL[s];
    sv.style.color = ST_COLOR[s];
    sv.className = 'sval' + (s === 2 ? ' crit' : '');

    // Anomaly
    var a = d.anomaly;
    document.getElementById('aval').textContent = a.toFixed(4);
    document.getElementById('abar').style.width = Math.min(100, a * 100).toFixed(1) + '%';
    document.getElementById('aval').style.color = a > 0.7 ? '#f85149' : a > 0.4 ? '#d29922' : '#3fb950';

    // LEDs
    var b1 = document.getElementById('s1');
    b1.className = 'badge ' + (d.led48 ? 'on' : 'off');
    b1.textContent = d.led48 ? 'BAT' : 'TAT';
    var b2 = document.getElementById('s2');
    b2.className = 'badge ' + (d.led_module ? 'on' : 'off');
    b2.textContent = d.led_module ? 'BAT' : 'TAT';

    document.getElementById('wf').textContent = d.wifi ? 'Da ket noi' : 'Chua ket noi';
  }).catch(function(){});

  fetch('/history').then(function(r){return r.json();}).then(function(arr){
    hist = arr;
    drawChart();
  }).catch(function(){});
}

function tgl1(){fetch('/toggle_led48').then(function(){upd();});}
function tgl2(){fetch('/toggle_led_module').then(function(){upd();});}

upd();
setInterval(upd, 3000);
</script>
</body></html>
)rawhtml";

// ============================================================
// TASK 4: TaskWebServer
// AP mode: SSID "YoloUNO_BTL", pass "12345678", IP 192.168.4.1
// Endpoints:
//   GET /              -> Dashboard HTML
//   GET /data          -> JSON trang thai hien tai
//   GET /history       -> JSON array lich su 20 diem
//   GET /toggle_led48       -> bat/tat Den Board
//   GET /toggle_led_module  -> bat/tat Den Module
// ============================================================
void TaskWebServer(void *pvParameters) {
    WiFi.softAP("YoloUNO_BTL", "12345678");
    vTaskDelay(pdMS_TO_TICKS(1000));
    Serial.print("AP IP: ");
    Serial.println(WiFi.softAPIP());

    server.on("/", HTTP_GET, []() {
        server.send_P(200, "text/html", INDEX_HTML);
    });

    server.on("/data", HTTP_GET, []() {
        float t = 25.0f, h = 60.0f;
        sd_get_sensor(&t, &h);
        JsonDocument doc;
        doc["temperature"] = t;
        doc["humidity"]    = h;
        doc["anomaly"]     = sd_get_anomaly();
        doc["led48"]       = sd_get_led48();
        doc["led_module"]  = sd_get_led_module();
        doc["wifi"]        = sd_get_wifi_connected();
        doc["state"]       = sd_get_state();
        String json;
        serializeJson(doc, json);
        server.send(200, "application/json", json);
    });

    server.on("/history", HTTP_GET, []() {
        SensorPoint buf[HISTORY_SIZE];
        int cnt = sd_get_history(buf, HISTORY_SIZE);
        JsonDocument doc;
        JsonArray arr = doc.to<JsonArray>();
        for (int i = 0; i < cnt; i++) {
            JsonObject pt = arr.add<JsonObject>();
            pt["t"] = buf[i].t;
            pt["h"] = buf[i].h;
        }
        String json;
        serializeJson(doc, json);
        server.send(200, "application/json", json);
    });

    server.on("/toggle_led48", HTTP_GET, []() {
        sd_set_led48(!sd_get_led48());
        server.send(200, "text/plain", sd_get_led48() ? "LED48 ON" : "LED48 OFF");
    });

    server.on("/toggle_led_module", HTTP_GET, []() {
        sd_set_led_module(!sd_get_led_module());
        server.send(200, "text/plain", sd_get_led_module() ? "LED Module ON" : "LED Module OFF");
    });

    server.begin();
    Serial.println("Web server: http://192.168.4.1");

    while (1) {
        server.handleClient();
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}
