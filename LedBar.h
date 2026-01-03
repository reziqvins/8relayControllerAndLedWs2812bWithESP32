bool barOn = true;
int barBrightness = 128;
int colorTemp = 128; 
int barCountActive = 20;

void updateBar() {
    fill_solid(barLeds, BAR_COUNT, CRGB::Black); 

    if (barOn) {
        uint8_t r, g, b;
        
        r = map(colorTemp, 0, 255, 200, 255);
        g = map(colorTemp, 0, 255, 230, 140);
        b = map(colorTemp, 0, 255, 255, 20);

        CRGB finalColor = CRGB(r, g, b);
        
        finalColor.nscale8_video(barBrightness);

        for(int i = 0; i < barCountActive && i < BAR_COUNT; i++) {
            barLeds[i] = finalColor;
        }
    }
    FastLED.show();
}

void checkPhysicalSwitch() {
  static bool lastState = HIGH;
  bool currentState = digitalRead(PHYSICAL_SW_PIN);
  if (currentState == LOW && lastState == HIGH) {
    barOn = !barOn;
    updateBar();
    delay(200);
  }
  lastState = currentState;
}