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

// ANIMACJA 1: Płynna tęcza
void LedsManager::runRainbow() {
    fill_rainbow(leds, numLeds, gHue, 7);
    EVERY_N_MILLISECONDS(20) { gHue++; } 
}

// ANIMACJA 2: "Cylon" - biegający punkt z ogonem
void LedsManager::runCylon() {
    fadeToBlackBy(leds, numLeds, 20); // Wygaszanie ogona
    int pos = beatsin16(13, 0, numLeds - 1);
    leds[pos] = CHSV(gHue++, 255, 255);
}

// ANIMACJA 3: Oddychanie (płynne rozjaśnianie i ściemnianie)
void LedsManager::runBreathing(uint8_t hue) {
    float val = (exp(sin(millis() / 2000.0 * PI)) - 0.36787944) * 108.0; 
    fill_solid(leds, numLeds, CHSV(hue, 255, val));
}