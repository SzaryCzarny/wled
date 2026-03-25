#include "BleManager.h"
#include "libLedsManager.h"
#include <Arduino.h>

LedsManager leds;
BleManager ble;

int currentMode = 0; // 0: Solid, 1: Rainbow, 2: Cylon

void setup() {
  Serial.begin(115200);
  leds.begin();
  ble.begin("ESP32-C3-LED"); // Taką nazwę zobaczysz w telefonie
}

void loop() {
  // 1. Sprawdź czy przyszły dane z Bluetooth
  if (ble.hasNewMessage()) {
    String msg = ble.getMessage();
    msg.trim();
    Serial.print("Odebrano: ");
    Serial.println(msg);

    // Prosty protokół sterowania:
    if (msg == "RAINBOW")
      currentMode = 1;
    else if (msg == "CYLON")
      currentMode = 2;
    else if (msg == "OFF") {
      currentMode = 0;
      leds.clear();
    } else if (msg.toInt() > 0) {
      leds.setBrightness(msg.toInt());
    } // Np. wyślij "100"
  }

  // 2. Wykonaj aktualną animację
  switch (currentMode) {
  case 1:
    leds.runRainbow();
    break;
  case 2:
    leds.runCylon();
    break;
  }

  leds.show();
}