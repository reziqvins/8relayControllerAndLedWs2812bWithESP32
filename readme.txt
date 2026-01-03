// Kode di sisi NodeMCU
#include <ESP8266HTTPClient.h>
#include <ESP8266WiFi.h>

void triggerRemoteBar() {
  HTTPClient http;
  http.begin("http://192.168.1.202/barToggle");
  int httpCode = http.GET();
  http.end();
}