 #ifndef LEDS_MANAGER_H
 #define LEDS_MANAGER_H
 #include <FastLED.h>


 class LedsManager{
    private:
      static const uint8_t numLeds = 20;
      static const uint8_t ledPin = 10;
      CRGB leds[numLeds];
      uint8_t brightness;
      uint8_t gHue = 0;

    public:
      LedsManager();
      void begin();
      void setBrightness(uint8_t value);
      void setColor(CHSV color);
      void clear();

      //Animacje
      void runRainbow();
      void runCylon();
      void runBreathing(uint8_t hue);

      void show(); //aktualizacja diod
 };
 #endif