#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "LampMaster";
const char* password = "12345678";

IPAddress local_IP(192, 168, 4, 102);
IPAddress gateway(192, 168, 4, 1);
IPAddress subnet(255, 255, 255, 0);

WebServer server(80);

const int warmPwmPin = 5;
const int coldPwmPin = 6;

const int pwmFreq = 1000;
const int pwmResolution = 8;

int warmPercent = 0;
int coldPercent = 0;

int warmPWM = 0;
int coldPWM = 0;

int percentToPWM(int percent) {
  percent = constrain(percent, 0, 100);
  return map(percent, 0, 100, 0, 255);
}

void setWarm(int percent) {
  warmPercent = constrain(percent, 0, 100);
  warmPWM = percentToPWM(warmPercent);
  ledcWrite(warmPwmPin, warmPWM);

  Serial.print("SLAVE 2 - LED cieply: ");
  Serial.print(warmPercent);
  Serial.print("% | PWM: ");
  Serial.println(warmPWM);
}

void setCold(int percent) {
  coldPercent = constrain(percent, 0, 100);
  coldPWM = percentToPWM(coldPercent);
  ledcWrite(coldPwmPin, coldPWM);

  Serial.print("SLAVE 2 - LED zimny: ");
  Serial.print(coldPercent);
  Serial.print("% | PWM: ");
  Serial.println(coldPWM);
}

void setBoth(int warm, int cold) {
  setWarm(warm);
  setCold(cold);
}

void handleRoot() {
  String msg = "ESP Slave 2\n";
  msg += "IP: " + WiFi.localIP().toString() + "\n";
  msg += "LED cieply: " + String(warmPercent) + "% | PWM: " + String(warmPWM) + "\n";
  msg += "LED zimny: " + String(coldPercent) + "% | PWM: " + String(coldPWM) + "\n";

  server.send(200, "text/plain; charset=utf-8", msg);
}

void handleSet() {
  if (!server.hasArg("w") || !server.hasArg("c")) {
    server.send(400, "text/plain", "brak parametru w lub c");
    return;
  }

  int w = constrain(server.arg("w").toInt(), 0, 100);
  int c = constrain(server.arg("c").toInt(), 0, 100);

  setBoth(w, c);
  server.send(200, "text/plain", "OK");
}

void setup() {
  Serial.begin(115200);
  delay(500);

  Serial.println();
  Serial.println("=== SLAVE 2 START ===");

  bool warmOk = ledcAttach(warmPwmPin, pwmFreq, pwmResolution);
  bool coldOk = ledcAttach(coldPwmPin, pwmFreq, pwmResolution);

  if (!warmOk) Serial.println("BLAD: ledcAttach LED cieply");
  if (!coldOk) Serial.println("BLAD: ledcAttach LED zimny");

  setBoth(0, 0);

  WiFi.mode(WIFI_STA);
  WiFi.config(local_IP, gateway, subnet);
  WiFi.begin(ssid, password);

  Serial.print("Laczenie z WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.print("Polaczono. IP: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/set", handleSet);
  server.begin();

  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
}
