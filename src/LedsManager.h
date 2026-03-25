 #ifndef LEDS_MANAGER_H
 #define LEDS_MANAGER_H
 #include <FastLED.h>
 #include <Arduino.h>


 class LedsManager {
  private:
    static const uint8_t numLeds = 20;
    static const uint8_t ledPin = 10;
    CRGB leds[numLeds];
    uint8_t brightness;
    uint8_t gHue = 0;
    uint8_t animSpeed = 5;    // 1–10
    CRGB solidColor = CRGB::White;

  public:
    LedsManager();
    void begin();
    void setBrightness(uint8_t value);
    void setColor(CHSV color);
    void setSolidRGB(uint8_t r, uint8_t g, uint8_t b); // NOWE
    void setSpeed(uint8_t s);                           // NOWE
    void clear();
    void show();

    // Animacje
    void runRainbow();
    void runCylon();
    void runBreathing(uint8_t hue);
    void runFire();     // NOWE
    void runTwinkle();  // NOWE
    void runSolid();    // NOWE
};
 #endif