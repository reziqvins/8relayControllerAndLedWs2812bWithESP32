#ifndef ANIMATIONS_H
#define ANIMATIONS_H

#include <FastLED.h>

void drawTwinkle(bool randomColor) {
  fadeToBlackBy(stripLeds, STRIP_COUNT, 10);
  if (random(100) < 10) {
    int pos = random(STRIP_COUNT);
    stripLeds[pos] = randomColor ? CHSV(random8(), 255, 255) : customColor;
  }
}

void animSolid() { fill_solid(stripLeds, STRIP_COUNT, customColor); }

void animBlink() {
  static bool on = true;
  EVERY_N_MILLISECONDS(500) { on = !on; }
  fill_solid(stripLeds, STRIP_COUNT, on ? customColor : CRGB::Black);
}

void animFlash() {
  fill_solid(stripLeds, STRIP_COUNT, (beat8(120) > 200) ? customColor : CRGB::Black);
}

void animBreathing() {
  uint8_t bri = beatsin8(15, 20, 255);
  fill_solid(stripLeds, STRIP_COUNT, customColor);
  FastLED.setBrightness(map(bri, 0, 255, 0, stripBrightness));
}

void animFadeIO(bool in) {
  uint8_t bri = in ? beat8(20) : 255 - beat8(20);
  fill_solid(stripLeds, STRIP_COUNT, customColor);
  FastLED.setBrightness(map(bri, 0, 255, 0, stripBrightness));
}

void animColorWipe(bool isRandom) {
  static uint16_t i = 0;
  static CRGB col;
  EVERY_N_MILLISECONDS(50) {
    if (i == 0) col = isRandom ? CHSV(random8(), 255, 255) : customColor;
    stripLeds[i] = col;
    i++;
    if (i >= STRIP_COUNT) {
      i = 0;
      fill_solid(stripLeds, STRIP_COUNT, CRGB::Black);
    }
  }
}

void animRainbows(int type) {
  static uint8_t hue = 0;
  if (type == 9) fill_rainbow(stripLeds, STRIP_COUNT, hue, 7);
  else if (type == 10) fill_rainbow(stripLeds, STRIP_COUNT, hue, 1);
  else fill_rainbow(stripLeds, STRIP_COUNT, hue, 7);
  EVERY_N_MILLISECONDS(20) { hue++; }
}

void animRainbowGlitter() {
  animRainbows(9);
  if (random8() < 80) stripLeds[random16(STRIP_COUNT)] += CRGB::White;
}

void animConfetti() {
  fadeToBlackBy(stripLeds, STRIP_COUNT, 10);
  int pos = random16(STRIP_COUNT);
  stripLeds[pos] += CHSV(random8(255), 200, 255);
}

void animSinelon() {
  fadeToBlackBy(stripLeds, STRIP_COUNT, 20);
  int pos = beatsin16(13, 0, STRIP_COUNT - 1);
  stripLeds[pos] += customColor;
}

void animJuggle() {
  fadeToBlackBy(stripLeds, STRIP_COUNT, 20);
  for (int i = 0; i < 8; i++) {
    stripLeds[beatsin16(i + 7, 0, STRIP_COUNT - 1)] |= CHSV(i * 32, 200, 255);
  }
}

void animBPM() {
  uint8_t beat = beatsin8(62, 64, 255);
  for (int i = 0; i < STRIP_COUNT; i++) {
    stripLeds[i] = ColorFromPalette(PartyColors_p, (i * 2) + beat8(10), beat - i * 10);
  }
}

#endif