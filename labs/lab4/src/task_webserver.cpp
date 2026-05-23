#include "task_webserver.h"
#include "global.h"
#include <WiFi.h>
#include <WebServer.h>
#include <ArduinoJson.h>

static WebServer server(80);

static const char INDEX_HTML[] PROGMEM = R"rawhtml(<!DOCTYPE html><html lang='vi'><head><meta charset='UTF-8'>
<meta name='viewport' content='width=device-width,initial-scale=1'>
<title>YoloUNO Lab 4</title>
<style>body{font-family:Arial,sans-serif;background:#1a1a2e;color:#eee;margin:0;padding:16px}
h1{color:#e94560;text-align:center}
.row{display:flex;gap:12px;flex-wrap:wrap;margin:12px 0}
.card{background:#16213e;border-radius:10px;padding:16px;flex:1;min-width:120px}
.lbl{color:#a0a0b0;font-size:13px}.val{font-size:1.8em;font-weight:bold;color:#e94560}
button{background:#e94560;color:#fff;border:none;padding:10px 20px;border-radius:8px;cursor:pointer;font-size:15px;margin:4px}
button:hover{background:#c73652}
input{padding:9px;border-radius:8px;border:1px solid #444;background:#0f3460;color:#eee;width:100%;box-sizing:border-box;margin:4px 0}
.badge{display:inline-block;padding:3px 10px;border-radius:20px;font-size:12px;font-weight:bold}
.on{background:#4ecca3;color:#000}.off{background:#555;color:#eee}
#msg{color:#4ecca3;margin-top:8px}</style></head><body>
<h1>YoloUNO Lab 4</h1>
<div class='row'>
<div class='card'><div class='lbl'>Nhiet do</div><div class='val' id='t'>--</div><div class='lbl'>C</div></div>
<div class='card'><div class='lbl'>Do am</div><div class='val' id='h'>--</div><div class='lbl'>%</div></div>
<div class='card'><div class='lbl'>TinyML</div><div class='val' id='ai'>--</div><div class='lbl'>anomaly</div></div>
</div>
<div class='card' style='margin:8px 0'>
<span class='lbl'>WiFi: </span><span id='wf' class='badge off'>Chua ket noi</span>
&nbsp;<span class='lbl'>LED GPIO48: </span><span id='ls' class='badge off'>TAT</span>
</div>
<div class='card' style='margin:8px 0'>
<button onclick='tled()'>Bat/Tat LED</button>
</div>
<div class='card' style='margin:8px 0'>
<div class='lbl'>Ket noi WiFi de gui CoreIOT</div>
<input id='ss' placeholder='Ten WiFi (SSID)'>
<input id='pw' type='password' placeholder='Mat khau'>
<button onclick='cwifi()'>Ket noi</button>
<div id='msg'></div>
</div>
<script>
function upd(){fetch('/data').then(r=>r.json()).then(d=>{
document.getElementById('t').textContent=d.temperature.toFixed(1);
document.getElementById('h').textContent=d.humidity.toFixed(1);
document.getElementById('ai').textContent=d.anomaly_score.toFixed(4);
document.getElementById('wf').className='badge '+(d.wifi_connected?'on':'off');
document.getElementById('wf').textContent=d.wifi_connected?'Da ket noi':'Chua ket noi';
document.getElementById('ls').className='badge '+(d.led_toggle?'on':'off');
document.getElementById('ls').textContent=d.led_toggle?'BAT':'TAT';
}).catch(()=>{});}
function tled(){fetch('/toggle_led').then(r=>r.text()).then(t=>{document.getElementById('msg').textContent=t;upd();});}
function cwifi(){
var s=document.getElementById('ss').value,p=document.getElementById('pw').value;
document.getElementById('msg').textContent='Dang ket noi...';
fetch('/wifi?ssid='+encodeURIComponent(s)+'&pass='+encodeURIComponent(p))
.then(r=>r.text()).then(t=>{document.getElementById('msg').textContent=t;upd();});}
upd();setInterval(upd,3000);
</script></body></html>)rawhtml";

void TaskWebServer(void *pvParameters) {
    WiFi.mode(WIFI_AP_STA);
    WiFi.softAP("YoloUNO_Lab4", "123456789");
    vTaskDelay(pdMS_TO_TICKS(1000));
    Serial.print("AP IP: ");
    Serial.println(WiFi.softAPIP());

    server.on("/", HTTP_GET, []() {
        server.send_P(200, "text/html", INDEX_HTML);
    });

    server.on("/data", HTTP_GET, []() {
        JsonDocument doc;
        doc["temperature"]    = g_temperature;
        doc["humidity"]       = g_humidity;
        doc["anomaly_score"]  = g_anomaly_score;
        doc["wifi_connected"] = g_wifi_connected;
        doc["led_toggle"]     = g_led_toggle;
        String json;
        serializeJson(doc, json);
        server.send(200, "application/json", json);
    });

    server.on("/toggle_led", HTTP_GET, []() {
        g_led_toggle = !g_led_toggle;
        server.send(200, "text/plain", g_led_toggle ? "LED ON" : "LED OFF");
    });

    server.on("/wifi", HTTP_GET, []() {
        if (server.hasArg("ssid") && server.hasArg("pass")) {
            String ssid = server.arg("ssid");
            String pass = server.arg("pass");
            g_wifi_ssid = ssid;
            g_wifi_pass = pass;
            WiFi.begin(ssid.c_str(), pass.c_str());
            int tries = 0;
            while (WiFi.status() != WL_CONNECTED && tries < 20) {
                vTaskDelay(pdMS_TO_TICKS(500));
                tries++;
            }
            if (WiFi.status() == WL_CONNECTED) {
                g_wifi_connected = true;
                Serial.print("WiFi connected: ");
                Serial.println(WiFi.localIP());
                server.send(200, "text/plain", "Da ket noi: " + WiFi.localIP().toString());
            } else {
                g_wifi_connected = false;
                server.send(200, "text/plain", "Ket noi that bai!");
            }
        } else {
            server.send(400, "text/plain", "Thieu ssid hoac pass");
        }
    });

    server.begin();
    Serial.println("Web server started at 192.168.4.1");

    while (1) {
        server.handleClient();
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}
