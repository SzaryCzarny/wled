
#include <Arduino.h>
#include "driver/rtc_io.h"
#include "driver/gpio.h"
#include "driver/rtc_cntl.h"
#include <Adafruit_INA219.h>
#include <Wire.h>
#include "BleManager.h"
#include "LedsManager.h"
#include <nvs_flash.h>
LedsManager leds;
BleManager ble;

#define BUTTON_PIN 5
// Zmienne do obsługi przerwania
unsigned long lastInterruptTime = 0;
bool buttonPressed = false;

int currentMode = 0; // 0: Solid, 1: Rainbow, 2: Cylon
int breathHue = 0; 
unsigned long lastInaRead = 0;

unsigned long buttonDownTime = 0;
unsigned long lastClickTime = 0;
int clickCount = 0;
bool isButtonPressed = false;
Adafruit_INA219 ina219;

// Funkcja przerwania - musi być w IRAM
void IRAM_ATTR handleButtonInterrupt() {
    unsigned long interruptTime = millis();
    // Prosty debouncing: ignoruj przerwania częściej niż co 200ms
    if (interruptTime - lastInterruptTime > 200) {
        buttonPressed = true;
        lastInterruptTime = interruptTime;
    }
}
void goToSleep();

void setup() {
  gpio_hold_dis((gpio_num_t)BUTTON_PIN);
  // 1. Najpierw Serial
  Serial.begin(115200);
  
 // Sprawdzamy, czy to był "Wakeup"
   if (esp_sleep_get_wakeup_cause() == ESP_SLEEP_WAKEUP_GPIO) {
        Serial.println(">>> WYBUDZONO PRZYCISKIEM! <<<");
    }
    pinMode(BUTTON_PIN, INPUT_PULLUP);
  //rtc_gpio_deinit((gpio_num_t)BUTTON_PIN);
  delay(10000); 
   // 1. Inicjalizacja INA219
  if (!ina219.begin()) {
    Serial.println("BŁĄD: Nie znaleziono układu INA219. Sprawdź połączenia I2C!");
  } else {
    Serial.println("INA219 zainicjalizowany poprawnie.");
  }
  Serial.println("\n\n--- TEST SERIAL MONITOR ---");
  Serial.println("Jeśli to widzisz, Serial działa.");
   nvs_flash_erase(); 
   nvs_flash_init();
  // 4. Na samym końcu BLE
  Serial.println("Startuje BLE...");
  ble.begin();
  Serial.println("System gotowy!");
  

  // 3. Dopiero teraz LEDy
  leds.begin();
  //leds.setBrightness(2);
  Serial.println("LEDy zainicjalizowane.");

  
  // Podpięcie przerwania: reaguj na opadające zbocze (wciśnięcie do masy)
    attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), handleButtonInterrupt, FALLING);

    Serial.println("Przycisk na pinie 9 gotowy.");

  
}

void loop() {
    bool currentButtonState = (digitalRead(BUTTON_PIN) == LOW);

    // --- LOGIKA TRZYMANIA I KLIKNIĘĆ ---
    if (currentButtonState && !isButtonPressed) {
        isButtonPressed = true;
        buttonDownTime = millis();
    } 
    else if (!currentButtonState && isButtonPressed) {
        isButtonPressed = false;
        unsigned long holdDuration = millis() - buttonDownTime;

        if (holdDuration < 500) { // Krótkie kliknięcie
            clickCount++;
            lastClickTime = millis();
        }
    }

    // Obsługa 5 sekund (Deep Sleep)
    if (currentButtonState && (millis() - buttonDownTime > 5000)) {
        goToSleep();
    }

    // --- OBSŁUGA KLIKNIĘĆ (np. po 400ms od ostatniego kliku) ---
    if (clickCount > 0 && (millis() - lastClickTime > 400)) {
        if (clickCount == 3) { // Zmienione na 3 kliknięcia
            Serial.println(">>> Trzyklik: Pomiar baterii <<<");
            
            // Pomiar wykonywany TYLKO TUTAJ
            float busvoltage = ina219.getBusVoltage_V();
            float current_mA = ina219.getCurrent_mA();
            
            Serial.printf("Napięcie: %.2f V | Prąd: %.2f mA\n", busvoltage, current_mA);
            
            // Wyświetlenie statusu na LEDach
            leds.displayBatteryStatus(busvoltage);
        }
        clickCount = 0; // Resetuj licznik
    }

    // --- WYKONYWANIE ANIMACJI ---
    // switch wykonuje się teraz z maksymalną prędkością procesora
    switch (currentMode) {
        case 1: leds.runRainbow(); break;
        case 2: leds.runCylon();   break;
        case 3: leds.runFire();    break;
        case 4: leds.runTwinkle(); break;
        case 5: leds.runSolid();   break;
        case 6: leds.runPolice();  break;
        case 7: leds.runStrobe();  break;
        case 0: leds.clear();      break;
    }
    
    // Optymalizacja: FastLED.show() wysyła dane do paska.
    // Przy 60 LEDach zajmuje to ok. 2ms.
    leds.show();
}
void goToSleep() {
    Serial.println("Wchodzę w tryb Deep Sleep...");
    leds.clear();
    leds.show();
    delay(1000);

    // 2. KONFIGURACJA WEDŁUG FORUM SEEED
    // Upewniamy się, że pin jest wejściem z podciąganiem
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    
    // Włączamy trzymanie stanu podciągania, żeby pin nie "wisiał"
    gpio_hold_en((gpio_num_t)BUTTON_PIN);

    // Aktywujemy wybudzanie (maska 1ULL << 5 dla pinu 5)
    esp_deep_sleep_enable_gpio_wakeup(1ULL << BUTTON_PIN, ESP_GPIO_WAKEUP_GPIO_LOW);

    Serial.println("Zasypiam. Spróbuj kliknąć D3 (GPIO 5).");
    Serial.flush();

    esp_deep_sleep_start();
}