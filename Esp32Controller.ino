#include <WiFi.h>
#include <WebServer.h>
#include <FastLED.h>
#include <EEPROM.h>
#define EEPROM_SIZE 4 

// Konfigurasi Pin
#define RELAY_PIN_1 13 
#define RELAY_PIN_2 12
#define RELAY_PIN_3 14
#define RELAY_PIN_4 27
#define RELAY_PIN_5 26
#define RELAY_PIN_6 25
#define RELAY_PIN_7 33
#define RELAY_PIN_8 32

#define STRIP_PIN 5
#define BAR_PIN 18
#define STRIP_COUNT 30
#define BAR_COUNT 10
#define PHYSICAL_SW_PIN 19 

// Global Variables
CRGB stripLeds[STRIP_COUNT];
CRGB barLeds[BAR_COUNT];
WebServer server(80);

#include "WifiConfig.h"
#include "RelayControl.h"
#include "LedStrip.h"
#include "LedBar.h"
#include "WebInterface.h"

void setup() {
  Serial.begin(115200);
  EEPROM.begin(EEPROM_SIZE);
barCountActive = EEPROM.readInt(0); 
if (barCountActive <= 0 || barCountActive > 100) barCountActive = 10; 
  
  setupRelays();
  setupWifi();
  setupLeds();
  setupWebHandlers();
  
  server.begin();
  Serial.println("HTTP Server started");
}

void loop() {
  server.handleClient();
  checkWifi();         
  runAnimations();     
  checkPhysicalSwitch(); 