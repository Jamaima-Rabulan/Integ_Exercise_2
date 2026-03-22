#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "YOTC-E3ACAF";
const char* password = "KAPALNGMUKHAMO";

WebServer server(80);

const int ledPin = 2;
bool ledState = false;

void handleRoot() {
  String html = "<!DOCTYPE html><html><head>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<title>ESP32 LED</title></head>";
  html += "<body style='text-align:center;font-family:Arial;'>";
  html += "<h2>ESP32 LED Control</h2>";
  html += "<p>Status: <b>";
  html += (ledState ? "ON" : "OFF");
  html += "</b></p>";
  html += "<a href='/on'><button style='padding:15px;background:green;color:white;'>ON</button></a><br><br>";
  html += "<a href='/off'><button style='padding:15px;background:red;color:white;'>OFF</button></a>";
  html += "</body></html>";
  server.send(200, "text/html", html);
}

void handleOn() {
  ledState = true;
  digitalWrite(ledPin, HIGH);
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleOff() {
  ledState = false;
  digitalWrite(ledPin, LOW);
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  delay(2000);
  Serial.begin(9600);

  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  Serial.println("Connected");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);

  server.begin();
}

void loop() {
  server.handleClient();
}
