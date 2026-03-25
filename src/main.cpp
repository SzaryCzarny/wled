#include <Arduino.h>

#include <FastLED.h>

#define LED_PIN 2   // Pin, do którego podłączony jest pasek LED
#define NUM_LEDS 30 // Liczba diod w pasku
#define COLOR_ORDER GRB
#define BRIGHTNESS 255 // Maksymalna jasność

CRGB leds[NUM_LEDS]; // Tablica przechowująca stan diod

void setup() {
  Serial.begin(115200);
  FastLED.addLeds<WS2812, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS);
  FastLED.setBrightness(BRIGHTNESS);
  Serial.println("Pasek LED gotowy!");
}

void loop() {
  // Włącz wszystkie diody na kolor czerwony
  fill_solid(leds, NUM_LEDS, CRGB::Red);
  FastLED.show();
  delay(1000);

  // Włącz wszystkie diody na kolor zielony
  fill_solid(leds, NUM_LEDS, CRGB::Green);
  FastLED.show();
  delay(1000);

  // Włącz wszystkie diody na kolor niebieski
  fill_solid(leds, NUM_LEDS, CRGB::Blue);
  FastLED.show();
  delay(1000);

  // Migaj wszystkimi diodami
  for (int i = 0; i < NUM_LEDS; i++) {
    leds[i] = CRGB::White; // Włącz białą diodę
    FastLED.show();
    delay(50);
    leds[i] = CRGB::Black; // Wyłącz diodę
    FastLED.show();
    delay(50);
  }
  Serial.println("pierwsza zmiana");
}