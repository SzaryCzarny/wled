
#include <Arduino.h>
#include "BleManager.h"
#include "LedsManager.h"
#include <nvs_flash.h>
LedsManager leds;
BleManager ble;

int currentMode = 0; // 0: Solid, 1: Rainbow, 2: Cylon
int breathHue = 0; 
void setup() {
  // 1. Najpierw Serial
  Serial.begin(115200);
  uint8_t new_mac[] = {0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0x01}; // Nowy MAC
esp_base_mac_addr_set(new_mac);
  // 2. Czekaj na stabilizację (dla C3 to kluczowe)
  delay(10000); 
  Serial.println("\n\n--- TEST SERIAL MONITOR ---");
  Serial.println("Jeśli to widzisz, Serial działa.");

  // 3. Dopiero teraz LEDy
  leds.begin();
  leds.setBrightness(100);
  Serial.println("LEDy zainicjalizowane.");

  // 4. Na samym końcu BLE
  Serial.println("Startuje BLE...");
  ble.begin("ledy");
  Serial.println("System gotowy!");
}

void loop() {
    if (ble.hasNewMessage()) {
        String msg = ble.getMessage();
        msg.trim();
        Serial.print("Odebrano: "); Serial.println(msg);

        if (msg == "RAINBOW")       currentMode = 1;
        else if (msg == "CYLON")    currentMode = 2;
        else if (msg == "FIRE")     currentMode = 3;
        else if (msg == "TWINKLE")  currentMode = 4;
        else if (msg == "OFF")      { currentMode = 0; leds.clear(); }

        // SOLID #RRGGBB
        else if (msg.startsWith("SOLID #") && msg.length() == 13) {
            long hex = strtol(msg.substring(7).c_str(), NULL, 16);
            leds.setSolidRGB((hex >> 16) & 0xFF, (hex >> 8) & 0xFF, hex & 0xFF);
            currentMode = 5;
        }

        // BRIGHT 0-255
        else if (msg.startsWith("BRIGHT ")) {
            int val = msg.substring(7).toInt();
            leds.setBrightness(constrain(val, 0, 255));
        }

        // SPEED 1-10
        else if (msg.startsWith("SPEED ")) {
            int val = msg.substring(6).toInt();
            leds.setSpeed(val);
        }

        // HUE 0-255 (dla breathing)
        else if (msg.startsWith("HUE ")) {
            breathHue = msg.substring(4).toInt();
        }
    }

    switch (currentMode) {
        case 1: leds.runRainbow(); break;
        case 2: leds.runCylon();   break;
        case 3: leds.runFire();    break;
        case 4: leds.runTwinkle(); break;
        case 5: leds.runSolid();   break;
    }
    leds.show();
}