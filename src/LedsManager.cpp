#include "LedsManager.h"

LedsManager::LedsManager() : brightness(128) {}

void LedsManager::begin() {
    FastLED.addLeds<WS2812B, ledPin, GRB>(leds, numLeds).setCorrection(TypicalLEDStrip);
    FastLED.setBrightness(brightness);
    clear();
}

void LedsManager::setBrightness(uint8_t value) {
    brightness = value;
    FastLED.setBrightness(brightness);
}

void LedsManager::setColor(CHSV color) {
    fill_solid(leds, numLeds, color);
}

void LedsManager::clear() {
    FastLED.clear();
    FastLED.show();
}

void LedsManager::show() {
    FastLED.show();
}

void LedsManager::setSolidRGB(uint8_t r, uint8_t g, uint8_t b) {
    solidColor = CRGB(r, g, b);
}

void LedsManager::setSpeed(uint8_t s) {
    animSpeed = constrain(s, 1, 10);
}

void LedsManager::runSolid() {
    fill_solid(leds, numLeds, solidColor);
}

// ANIMACJA: Ogień — losowe "płomyki" w odcieniach czerwień/żółć
void LedsManager::runFire() {
    // Przesuń wszystko w górę i ostudź
    for (int i = numLeds - 1; i > 0; i--) {
        leds[i] = leds[i - 1];
    }
    // Losowy płomyk na początku paska
    uint8_t heat = random8(160, 255);
    leds[0] = CHSV(random8(0, 30), 255, heat); // odcień 0–30 = czerwień/pomarańcz
    
    // Lekkie wygaszanie środka
    EVERY_N_MILLISECONDS(1000 / (animSpeed * 2)) {
        fadeToBlackBy(leds, numLeds, 40);
    }
}

// ANIMACJA: Migotanie — losowe LEDy rozbłyskują białym/kolorowym
void LedsManager::runTwinkle() {
    // Wolno wygaszaj wszystko
    fadeToBlackBy(leds, numLeds, 20);
    
    // Co jakiś czas zapal losowy LED
    EVERY_N_MILLISECONDS(1100 / animSpeed) {
        int pos = random16(numLeds);
        leds[pos] = CHSV(random8(), 200, 255);
    }
}

// Zaktualizuj istniejące animacje o animSpeed:
void LedsManager::runRainbow() {
    fill_rainbow(leds, numLeds, gHue, 7);
    EVERY_N_MILLISECONDS(20 / animSpeed) { gHue++; }
}

void LedsManager::runCylon() {
    fadeToBlackBy(leds, numLeds, 20);
    int pos = beatsin16(animSpeed + 3, 0, numLeds - 1);
    leds[pos] = CHSV(gHue++, 255, 255);
}

// ANIMACJA 3: Oddychanie (płynne rozjaśnianie i ściemnianie)
void LedsManager::runBreathing(uint8_t hue) {
    float val = (exp(sin(millis() / 2000.0 * PI)) - 0.36787944) * 108.0; 
    fill_solid(leds, numLeds, CHSV(hue, 255, val));
}