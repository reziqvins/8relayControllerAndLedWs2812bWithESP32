unsigned long lastWifiCheck = 0;
const unsigned long wifiInterval = 600000; 

IPAddress local_IP(192, 168, 1, 202);
IPAddress gateway(192, 168, 1, 1);
IPAddress subnet(255, 255, 255, 0);

void setupWifi() {
  if (!WiFi.config(local_IP, gateway, subnet)) {
    Serial.println("STA Failed to configure");
  }
  
  WiFi.begin("DARUSMAN HOME", "23698000");
  Serial.print("Connecting to WiFi...");
  int retry = 0;
  while (WiFi.status() != WL_CONNECTED && retry < 20) {
    delay(500);
    Serial.print(".");
    retry++;
  }
  Serial.println(WiFi.localIP());
}

void checkWifi() {
  if (millis() - lastWifiCheck > wifiInterval) {
    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("Reconnecting to WiFi...");
      WiFi.disconnect();
      WiFi.begin("SSIDmu Bang", "Passwordnya bang");
    }
    lastWifiCheck = millis();
  }
}