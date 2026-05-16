#include <WiFi.h>
#include <WebServer.h>

const char* apSSID = "LampMaster";
const char* apPASS = "12345678";

IPAddress slave1IP(192, 168, 4, 101);
IPAddress slave2IP(192, 168, 4, 102);
IPAddress slave3IP(192, 168, 4, 103);

WebServer server(80);

int s1Warm = 0;
int s1Cold = 0;
int s2Warm = 0;
int s2Cold = 0;
int s3Warm = 0;
int s3Cold = 0;

String slave1Status = "nie wyslano";
String slave2Status = "nie wyslano";
String slave3Status = "nie wyslano";

bool sendToSlave(IPAddress ip, int warm, int cold, String &status) {
  WiFiClient client;

  if (!client.connect(ip, 80)) {
    status = "brak polaczenia";
    return false;
  }

  String request = "GET /set?w=" + String(warm) + "&c=" + String(cold) + " HTTP/1.1\r\n";
  request += "Host: " + ip.toString() + "\r\n";
  request += "Connection: close\r\n\r\n";

  client.print(request);

  unsigned long timeout = millis();

  while (client.connected() && !client.available()) {
    if (millis() - timeout > 1500) {
      client.stop();
      status = "timeout";
      return false;
    }
    delay(10);
  }

  while (client.available()) {
    client.read();
  }

  client.stop();
  status = "OK";
  return true;
}

String makePage() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html lang="pl">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Sterownik LED</title>
  <style>
    body {
      font-family: Arial, sans-serif;
      background: #111;
      color: #eee;
      margin: 0;
      padding: 20px;
    }
    .box {
      max-width: 760px;
      margin: 0 auto;
      background: #1c1c1c;
      padding: 20px;
      border-radius: 14px;
    }
    h1 {
      margin-top: 0;
      font-size: 24px;
    }
    h2 {
      margin-top: 30px;
      font-size: 20px;
      border-bottom: 1px solid #333;
      padding-bottom: 8px;
    }
    .row {
      margin: 20px 0;
    }
    input[type=range] {
      width: 100%;
    }
    .value {
      font-size: 22px;
      font-weight: bold;
      margin-top: 6px;
    }
    button {
      background: #2d6cdf;
      color: white;
      border: none;
      padding: 12px 16px;
      border-radius: 10px;
      font-size: 15px;
      cursor: pointer;
      margin-right: 8px;
      margin-bottom: 8px;
    }
    .small {
      color: #aaa;
      font-size: 14px;
    }
    .status {
      color: #ddd;
      font-size: 14px;
      margin-bottom: 10px;
    }
    .group {
      background: #242424;
      padding: 14px;
      border-radius: 12px;
      margin-top: 16px;
    }
  </style>
</head>
<body>
<div class="box">
  <h1>Sterownik LED</h1>

  <div class="small">Wi-Fi: <b>LampMaster</b></div>
  <div class="small">Panel: <b>192.168.4.1</b></div>

  <div class="group">
    <h2>Slave 1</h2>
    <div class="status">Status: <span id="s1status">%S1STATUS%</span></div>

    <div class="row">
      <label>LED cieply</label>
      <input type="range" id="s1w" min="0" max="100" value="%S1W%">
      <div class="value"><span id="s1wVal">%S1W%</span>%</div>
    </div>

    <div class="row">
      <label>LED zimny</label>
      <input type="range" id="s1c" min="0" max="100" value="%S1C%">
      <div class="value"><span id="s1cVal">%S1C%</span>%</div>
    </div>

    <button onclick="setSlave(1)">Ustaw Slave 1</button>
    <button onclick="quickSet(1,0,0)">OFF</button>
    <button onclick="quickSet(1,100,0)">Cieply 100%</button>
    <button onclick="quickSet(1,0,100)">Zimny 100%</button>
    <button onclick="quickSet(1,50,50)">Oba 50%</button>
    <button onclick="quickSet(1,100,100)">Oba 100%</button>
  </div>

  <div class="group">
    <h2>Slave 2</h2>
    <div class="status">Status: <span id="s2status">%S2STATUS%</span></div>

    <div class="row">
      <label>LED cieply</label>
      <input type="range" id="s2w" min="0" max="100" value="%S2W%">
      <div class="value"><span id="s2wVal">%S2W%</span>%</div>
    </div>

    <div class="row">
      <label>LED zimny</label>
      <input type="range" id="s2c" min="0" max="100" value="%S2C%">
      <div class="value"><span id="s2cVal">%S2C%</span>%</div>
    </div>

    <button onclick="setSlave(2)">Ustaw Slave 2</button>
    <button onclick="quickSet(2,0,0)">OFF</button>
    <button onclick="quickSet(2,100,0)">Cieply 100%</button>
    <button onclick="quickSet(2,0,100)">Zimny 100%</button>
    <button onclick="quickSet(2,50,50)">Oba 50%</button>
    <button onclick="quickSet(2,100,100)">Oba 100%</button>
  </div>

  <div class="group">
    <h2>Slave 3</h2>
    <div class="status">Status: <span id="s3status">%S3STATUS%</span></div>

    <div class="row">
      <label>LED cieply</label>
      <input type="range" id="s3w" min="0" max="100" value="%S3W%">
      <div class="value"><span id="s3wVal">%S3W%</span>%</div>
    </div>

    <div class="row">
      <label>LED zimny</label>
      <input type="range" id="s3c" min="0" max="100" value="%S3C%">
      <div class="value"><span id="s3cVal">%S3C%</span>%</div>
    </div>

    <button onclick="setSlave(3)">Ustaw Slave 3</button>
    <button onclick="quickSet(3,0,0)">OFF</button>
    <button onclick="quickSet(3,100,0)">Cieply 100%</button>
    <button onclick="quickSet(3,0,100)">Zimny 100%</button>
    <button onclick="quickSet(3,50,50)">Oba 50%</button>
    <button onclick="quickSet(3,100,100)">Oba 100%</button>
  </div>

  <h2>Wspolne</h2>
  <button onclick="allOff()">Wszystko OFF</button>
  <button onclick="allFull()">Wszystko 100%</button>
  <button onclick="allBalanced()">Wszystko 50/50</button>
  <button onclick="allWarm()">Wszystko cieple</button>
  <button onclick="allCold()">Wszystko zimne</button>
</div>

<script>
function bindSlider(id) {
  const slider = document.getElementById(id);
  const val = document.getElementById(id + 'Val');

  slider.addEventListener('input', () => {
    val.textContent = slider.value;
  });
}

bindSlider('s1w');
bindSlider('s1c');
bindSlider('s2w');
bindSlider('s2c');
bindSlider('s3w');
bindSlider('s3c');

async function setSlave(n) {
  const w = document.getElementById('s' + n + 'w').value;
  const c = document.getElementById('s' + n + 'c').value;
  const statusEl = document.getElementById('s' + n + 'status');

  try {
    const r = await fetch('/setSlave?n=' + n + '&w=' + w + '&c=' + c);
    const txt = await r.text();
    statusEl.textContent = txt;
  } catch(e) {
    statusEl.textContent = 'blad';
  }
}

function quickSet(n, w, c) {
  document.getElementById('s' + n + 'w').value = w;
  document.getElementById('s' + n + 'c').value = c;
  document.getElementById('s' + n + 'wVal').textContent = w;
  document.getElementById('s' + n + 'cVal').textContent = c;
  setSlave(n);
}

function allOff() {
  quickSet(1,0,0);
  quickSet(2,0,0);
  quickSet(3,0,0);
}

function allFull() {
  quickSet(1,100,100);
  quickSet(2,100,100);
  quickSet(3,100,100);
}

function allBalanced() {
  quickSet(1,50,50);
  quickSet(2,50,50);
  quickSet(3,50,50);
}

function allWarm() {
  quickSet(1,100,0);
  quickSet(2,100,0);
  quickSet(3,100,0);
}

function allCold() {
  quickSet(1,0,100);
  quickSet(2,0,100);
  quickSet(3,0,100);
}
</script>
</body>
</html>
)rawliteral";

  html.replace("%S1W%", String(s1Warm));
  html.replace("%S1C%", String(s1Cold));
  html.replace("%S2W%", String(s2Warm));
  html.replace("%S2C%", String(s2Cold));
  html.replace("%S3W%", String(s3Warm));
  html.replace("%S3C%", String(s3Cold));

  html.replace("%S1STATUS%", slave1Status);
  html.replace("%S2STATUS%", slave2Status);
  html.replace("%S3STATUS%", slave3Status);

  return html;
}

void handleRoot() {
  server.send(200, "text/html; charset=utf-8", makePage());
}

void handleSetSlave() {
  if (!server.hasArg("n") || !server.hasArg("w") || !server.hasArg("c")) {
    server.send(400, "text/plain", "brak parametru");
    return;
  }

  int n = server.arg("n").toInt();
  int w = constrain(server.arg("w").toInt(), 0, 100);
  int c = constrain(server.arg("c").toInt(), 0, 100);

  bool ok = false;

  if (n == 1) {
    s1Warm = w;
    s1Cold = c;
    ok = sendToSlave(slave1IP, s1Warm, s1Cold, slave1Status);
    server.send(ok ? 200 : 500, "text/plain", slave1Status);
  } 
  else if (n == 2) {
    s2Warm = w;
    s2Cold = c;
    ok = sendToSlave(slave2IP, s2Warm, s2Cold, slave2Status);
    server.send(ok ? 200 : 500, "text/plain", slave2Status);
  } 
  else if (n == 3) {
    s3Warm = w;
    s3Cold = c;
    ok = sendToSlave(slave3IP, s3Warm, s3Cold, slave3Status);
    server.send(ok ? 200 : 500, "text/plain", slave3Status);
  } 
  else {
    server.send(400, "text/plain", "bledny numer slave");
  }
}

void setup() {
  Serial.begin(115200);
  delay(500);

  WiFi.mode(WIFI_AP);
  bool apOk = WiFi.softAP(apSSID, apPASS);

  Serial.println();
  Serial.println("=== MASTER START ===");
  Serial.print("AP started: ");
  Serial.println(apOk ? "YES" : "NO");
  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/setSlave", handleSetSlave);
  server.begin();

  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
}
