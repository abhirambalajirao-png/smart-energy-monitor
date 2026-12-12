#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>

const char* ssid = "Iphone2";
const char* pass = "Abhi2006";
const char* url  = "http://192.168.x.x:5678/webhook-test/energy"; // your PC IP

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nConnected: " + WiFi.localIP().toString());
}

void loop() {
  WiFiClient client;
  HTTPClient http;
  http.begin(client, url);
  http.addHeader("Content-Type", "application/json");
  String body = "{\"device\":\"esp12-01\",\"vrms\":230.1,\"irms\":1.25,\"power\":287.6}";
  int code = http.POST(body);
  Serial.println("HTTP " + String(code));
  http.end();
  delay(5000);
}