#include "BleManager.h"

class MyServerCallbacks : public BLEServerCallbacks {
    void onConnect(BLEServer* pServer) { Serial.println("Połączono z telefonem!"); }
    void onDisconnect(BLEServer* pServer) {
        Serial.println("Rozłączono. Start reklamowania...");
        pServer->getAdvertising()->start();
    }
};

void BleManager::begin(const char* deviceName) {
    BLEDevice::init(deviceName);
    pServer = BLEDevice::createServer();
    pServer->setCallbacks(new MyServerCallbacks());

    BLEService *pService = pServer->createService(SERVICE_UUID);

    pRxCharacteristic = pService->createCharacteristic(
        CHARACTERISTIC_UUID_RX,
        BLECharacteristic::PROPERTY_WRITE
    );

    pRxCharacteristic->setCallbacks(this);

    pService->start();
    pServer->getAdvertising()->start();
    Serial.println("BLE Czekam na połączenie...");
}

void BleManager::onWrite(BLECharacteristic *pCharacteristic) {
    std::string value = pCharacteristic->getValue();
    if (value.length() > 0) {
        lastMessage = "";
        for (int i = 0; i < value.length(); i++) {
            lastMessage += value[i];
        }
        newMessage = true;
    }
}

bool BleManager::hasNewMessage() { return newMessage; }

String BleManager::getMessage() {
    newMessage = false;
    return lastMessage;
}

bool BleManager::isConnected() { return deviceConnected; }