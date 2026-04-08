 #ifndef LEDS_MANAGER_H
 #define LEDS_MANAGER_H
 
#define FASTLED_ESP32_RMT_SERIAL_DEBUG
 #include <FastLED.h>
 #include <Arduino.h>


 class LedsManager {
  private:
    static const uint8_t numLeds = 60;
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
    void displayBatteryStatus(float voltage);
    void setDefaultSolidIfEmpty();

    // Animacje
    void runRainbow();
    void runCylon();
    void runBreathing(uint8_t hue);
    void runFire();     // NOWE
    void runTwinkle();  // NOWE
    void runSolid();    // NOWE
    void runStrobe();
    void runPolice();
};
 #endif