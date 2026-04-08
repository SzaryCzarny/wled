#include "BleManager.h"
#include "LedsManager.h"

#define SERVICE_UUID "dcbc7255-1e9e-49a0-a360-b0430b6c6905"
#define CHARACTERISTIC_UUID_RX "371a55c8-f251-4ad2-90b3-c7c195b049be"

extern LedsManager leds;
extern int currentMode;

// Callback dla statusu polanczenia
class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer *pServer) {
    Serial.println(">>> Połączono z iPhone (Xcode)!");
  };
  void onDisconnect(BLEServer *pServer) {
    Serial.println(">>> Rozłączono. Restart reklamowania...");
    BLEDevice::startAdvertising();
  }
};

void BleManager::begin() {
  BLEDevice::init("Ledy"); // nazwa dla targetDeviceName w Swift
  BLEServer *pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());

  BLEService *pService = pServer->createService(SERVICE_UUID);

  pRxCharacteristic = pService->createCharacteristic(
      CHARACTERISTIC_UUID_RX, BLECharacteristic::PROPERTY_WRITE |
                                  BLECharacteristic::PROPERTY_WRITE_NR |
                                  BLECharacteristic::PROPERTY_READ);

  pRxCharacteristic->setCallbacks(this);
  pRxCharacteristic->addDescriptor(new BLE2902());

  pService->start();

  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(true);

  // parametry połączenia dla ios
  pAdvertising->setMinPreferred(0x06);
  pAdvertising->setMaxPreferred(0x12);

  BLEDevice::startAdvertising();
  Serial.println("BLE gotowe, czekam na skanowanie z Xcode...");
}

// funkcja odczytujaca data po ble od ios
void BleManager::onWrite(BLECharacteristic *pCharacteristic) {
  uint8_t *data = pCharacteristic->getData();
  size_t len = pCharacteristic->getLength();

  if (len > 0) {
    uint8_t commandID = data[0];

    switch (commandID) {
    case 0x01: // ON/OFF
      if (len >= 2) {
        if (data[1] == 0x00) {
          currentMode = 0; // OFF
          leds.clear();
        } else {
          currentMode = 5; // dla on off powrot do trybu ciaglego
        }
      }
      break;

    case 0x03: // TRYBY
      if (len >= 2) {
        uint8_t mode = data[1];
        if (mode == 0x10) {
          currentMode = 5; // Solid
          leds.setDefaultSolidIfEmpty();
          Serial.println("[BLE] Tryb: SOLID (ustawiono domyślny kolor)");
        } else if (mode == 0x11)
          currentMode = 6; // fuck the police
        else if (mode == 0x12)
          currentMode = 7; // dyskoteka
        else if (mode == 0x13)
          currentMode = 2; // migawka
        else if (mode == 0x14)
          currentMode = 3; // ogien
        else if (mode == 0x15)
          currentMode = 1; // lpg
        else if (mode == 0x16)
          currentMode = 4; // skoczek

        Serial.printf("Tryb zmieniony na: %d\n", currentMode);
      }
      break;

    case 0x04: // intensywnosc - szybkosc
      if (len >= 2) {
        leds.setSpeed(data[1]);
      }
      break;

    case 0x06: // kolor rgb
      if (len >= 4) {
        leds.setSolidRGB(data[1], data[2], data[3]);
        currentMode = 5;
        Serial.println("kolor: R");
        Serial.print(data[1]);
        Serial.println("kolor: G");
        Serial.print(data[2]);
        Serial.println("kolor: B");
        Serial.print(data[3]);
      }
      break;

    case 0x07: // jasnosc
      if (len >= 2) {
        Serial.print("Nowa jasność: ");
        Serial.println(data[1]);
        leds.setBrightness(data[1]);
      }
      break;
    }
  }
}

bool BleManager::hasNewMessage() { return newMessage; }
// proba przeslania string
String BleManager::getMessage() {
  newMessage = false;
  return lastMessage;
}
// stan polaczenia
bool BleManager::isConnected() { return true; }