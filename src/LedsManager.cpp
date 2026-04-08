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
    // Mapujemy surowe 0-44 z iPhone na 1-10 dla animacji
    animSpeed = map(s, 0, 44, 1, 10);
    
    if (animSpeed < 1) animSpeed = 1;
    if (animSpeed > 10) animSpeed = 10;
    
    Serial.print("Suwak RAW: "); Serial.print(s);
    Serial.print(" | Finalny animSpeed: "); Serial.println(animSpeed);
}
void LedsManager::setDefaultSolidIfEmpty() {
    // Jeśli kolor to czarny (0,0,0), ustaw na biały
    if (solidColor.r == 0 && solidColor.g == 0 && solidColor.b == 0) {
        solidColor = CRGB::White;
    }
}
void LedsManager::runSolid() {
    // Kluczowe: fill_solid musi wypełnić CAŁY pasek, 
    // żeby wyczyścić resztki po animacjach
    fill_solid(leds, numLeds, solidColor);
}

// ANIMACJA: Ogień — losowe "płomyki" w odcieniach czerwień/żółć
void LedsManager::runFire() {
    // 1. Chłodzenie: losowo wygaszaj piksele, aby ogień nie był statyczny.
    // animSpeed wpływa na to, jak szybko ogień "gaśnie"
    for (int i = 0; i < numLeds; i++) {
        leds[i].fadeToBlackBy(random8(0, ((50 / animSpeed) + 2)));
    }

    // 2. Dryf: przesuwanie ciepła w górę paska
    for (int k = numLeds - 1; k >= 2; k--) {
        leds[k] = leds[k - 1];
    }

    // 3. Iskrzenie: losowo zapalaj nowe płomyki u podstawy
    // animSpeed wpływa na częstotliwość pojawiania się iskier
    if (random8() < (animSpeed * 20)) {
        int y = random8(3); // Rozpalaj 1 z 3 pierwszych diod
        
        // Losowanie barwy: 0-10 (czerwony), 11-20 (pomarańczowy), 21-35 (żółty)
        uint8_t hue = random8(0, 35); 
        uint8_t val = random8(180, 255); // Jasność iskry
        
        leds[y] = CHSV(hue, 255, val);
    }
}

// ANIMACJA: Migotanie — losowe LEDy rozbłyskują białym/kolorowym
void LedsManager::runTwinkle() {
    // Szybkość wygaszania (ogonów) też zależy od prędkości
    fadeToBlackBy(leds, numLeds, 10 + (animSpeed * 2));
    
    // Szansa na zapalenie nowej diody (im wyższy animSpeed, tym częściej)
    if (random8() < (animSpeed * 5)) { 
        int pos = random16(numLeds);
        leds[pos] = CHSV(random8(), 150, 255);
    }
}

void LedsManager::runRainbow() {
    // gHue zmienia się płynnie w czasie
    // animSpeed 1-10 kontroluje szybkość "płynięcia" kolorów
    fill_rainbow(leds, numLeds, gHue, 7);
    
    static unsigned long lastUpdate = 0;
    int interval = 50 / animSpeed; // od 50ms (wolno) do 5ms (szybko)
    
    if (millis() - lastUpdate > interval) {
        gHue++;
        lastUpdate = millis();
    }
}

void LedsManager::runCylon() {
    // Dynamiczne wygaszanie: wolny ruch = długi ogon, szybki = krótki
    fadeToBlackBy(leds, numLeds, 15 + (animSpeed * 3));
    
    // Beatsin16(BPM, min, max)
    // Mapujemy animSpeed 1-10 na 10-60 uderzeń na minutę (BPM)
    uint8_t bpm = map(animSpeed, 1, 10, 10, 80);
    int pos = beatsin16(bpm, 0, numLeds - 1);
    
    leds[pos] = CHSV(gHue, 255, 255);
    
    // Powolna zmiana koloru samego "oka"
    EVERY_N_MILLISECONDS(30) { gHue++; }
}

// ANIMACJA 3: Oddychanie (płynne rozjaśnianie i ściemnianie)
void LedsManager::runBreathing(uint8_t hue) {
    float val = (exp(sin(millis() / 2000.0 * PI)) - 0.36787944) * 108.0; 
    fill_solid(leds, numLeds, CHSV(hue, 255, val));
}
void LedsManager::runStrobe() {
    int cycleTime = map(animSpeed, 1, 10, 500, 40); 
    int flashTime = cycleTime / 2; 

    if (millis() % cycleTime < flashTime) {
        fill_solid(leds, numLeds, solidColor);
    } else {
        fill_solid(leds, numLeds, CRGB::Black);
    }
}
void LedsManager::runPolice() {
    // Prędkość cyklu zależna od animSpeed
    // mapujemy animSpeed (1-10) na czas trwania fazy (ms)
    uint16_t period = map(animSpeed, 1, 10, 800, 200); 
    uint16_t halfPeriod = period / 2;
    
    // Sprawdzamy, w której części cyklu jesteśmy (0 - period)
    uint16_t ms = millis() % period;
    
    FastLED.clear(); // Czyścimy przed rysowaniem nowej klatki

    if (ms < halfPeriod) {
        // PIERWSZA POŁOWA CYKLU: Lewa strona (Czerwona)
        // Robimy efekt podwójnego błysku (stroboskop)
        if ((ms < halfPeriod / 4) || (ms > halfPeriod / 2 && ms < 3 * halfPeriod / 4)) {
            fill_solid(leds, numLeds / 2, CRGB::Red);
        }
    } else {
        // DRUGA POŁOWA CYKLU: Prawa strona (Niebieska)
        uint16_t secondMs = ms - halfPeriod;
        if ((secondMs < halfPeriod / 4) || (secondMs > halfPeriod / 2 && secondMs < 3 * halfPeriod / 4)) {
            fill_solid(leds + (numLeds / 2), numLeds / 2, CRGB::Blue);
        }
    }
}

void LedsManager::displayBatteryStatus(float voltage) {
    // Zakładamy: 3.2V = 0%, 4.2V = 100%
    float percentage = (voltage - 3.2) / (4.2 - 3.2) * 100.0;
    percentage = constrain(percentage, 0, 100);

    clear(); // Wyczyść poprzednie animacje

    // Określamy kolor na podstawie procentów
    CRGB color;
    if (percentage <= 30) color = CRGB::Red;
    else if (percentage <= 80) color = CRGB::Orange;
    else color = CRGB::Green;

    // Obliczamy ile diod z zakresu 20 (od 60 do 41) ma się świecić
    int numLedsToLight = (percentage / 100.0) * 20;

    // Wyświetlanie od tyłu: 60 to pierwsza dioda paska, 41 to ostatnia
    for (int i = 0; i < numLedsToLight; i++) {
        int ledIndex = 59 - i; // 59 to fizyczny indeks 60-tej diody
        if (ledIndex >= 40) {  // Nie wychodzimy poza indeks 40 (41 dioda)
            leds[ledIndex] = color;
        }
    }
    FastLED.show();
    delay(3000); // Pokazuj status przez 3 sekundy
    clear();
}