int stripBrightness = 128;
int currentAnimation = 0; 
CRGB customColor = CRGB::White;

void setupLeds() {
  FastLED.addLeds<WS2812B, STRIP_PIN, GRB>(stripLeds, STRIP_COUNT);
  FastLED.addLeds<WS2812B, BAR_PIN, GRB>(barLeds, BAR_COUNT);
  pinMode(PHYSICAL_SW_PIN, INPUT_PULLUP);
}
void setHexColor(String hex) {
  long number = strtol(hex.c_str(), NULL, 16);
  customColor.r = number >> 16;
  customColor.g = number >> 8 & 0xFF;
  customColor.b = number & 0xFF;
  currentAnimation = 0; 
}


void animRainbow() {
  static uint8_t hue = 0;
  fill_rainbow(stripLeds, STRIP_COUNT, hue++, 7);
}
#include "Animations.h"
void runAnimations() {
  switch (currentAnimation) {
    case 0: animSolid(); break;
    case 1: animBlink(); break;
    case 2: animFlash(); break;
    case 3: animBreathing(); break;
    case 4: animFadeIO(true); break;  
    case 5: animFadeIO(false); break; 
    case 6: animColorWipe(false); break;
    case 7: animColorWipe(true); break;
    case 8: animRainbows(9); break;
    case 9: animRainbows(10); break;
    case 10: animRainbows(11); break;
    case 11: animRainbowGlitter(); break;
    case 12: animConfetti(); break;
    case 13: animSinelon(); break;
    case 14: animJuggle(); break;
    case 15: animBPM(); break;
    case 16: drawTwinkle(false); break; 
    case 17: drawTwinkle(true); break;  
  }
  
  FastLED.setBrightness(stripBrightness);
  FastLED.show();
}