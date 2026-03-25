
#include <Arduino.h>
#include "BleManager.h"
bool deviceConnected = false;
// Dodatkowy callback dla połączeń (opcjonalnie, żeby widzieć status w Serialu)
class MyServerCallbacks : public BLEServerCallbacks {
    void onConnect(BLEServer* pServer) {
        deviceConnected = true;
        Serial.println(">>> System Android zaakceptował profil!");
    };

    void onDisconnect(BLEServer* pServer) {
        deviceConnected = false;
        Serial.println(">>> Rozłączono. Restart reklamowania...");
        BLEDevice::startAdvertising();
    }
};
class MySecurity : public BLESecurityCallbacks {
    uint32_t onPassKeyRequest() { return 0; }
    void onPassKeyNotify(uint32_t pass_key) {}
    bool onConfirmPIN(uint32_t pass_key) { return true; }
    bool onSecurityRequest() { return false; } // ✅ odrzucaj - dobrze
    void onAuthenticationComplete(esp_ble_auth_cmpl_t cmpl) {
        Serial.println(cmpl.success ? "Auth OK" : "Auth odrzucone (OK dla Open)");
    }
};

void BleManager::begin(const char* deviceName) {
    BLEDevice::init(deviceName);
    
    // ✅ WYMUŚ brak szyfrowania globalnie
    BLEDevice::setEncryptionLevel(ESP_BLE_SEC_ENCRYPT_NO_MITM);
    BLEDevice::setSecurityCallbacks(new MySecurity());

    esp_ble_auth_req_t auth_req = ESP_LE_AUTH_NO_BOND; // bez bondingu!
    esp_ble_io_cap_t iocap = ESP_IO_CAP_NONE;
    uint8_t key_size = 7;
    uint8_t init_key = ESP_BLE_ENC_KEY_MASK | ESP_BLE_ID_KEY_MASK;
    uint8_t rsp_key = ESP_BLE_ENC_KEY_MASK | ESP_BLE_ID_KEY_MASK;

    esp_ble_gap_set_security_param(ESP_BLE_SM_AUTHEN_REQ_MODE, &auth_req, sizeof(auth_req));
    esp_ble_gap_set_security_param(ESP_BLE_SM_IOCAP_MODE, &iocap, sizeof(iocap));
    esp_ble_gap_set_security_param(ESP_BLE_SM_MAX_KEY_SIZE, &key_size, sizeof(key_size));
    esp_ble_gap_set_security_param(ESP_BLE_SM_SET_INIT_KEY, &init_key, sizeof(init_key));
    esp_ble_gap_set_security_param(ESP_BLE_SM_SET_RSP_KEY, &rsp_key, sizeof(rsp_key));

    
    pServer = BLEDevice::createServer();
    pServer->setCallbacks(new MyServerCallbacks());

    BLEService *pService = pServer->createService(SERVICE_UUID);
   pRxCharacteristic = pService->createCharacteristic(
    CHARACTERISTIC_UUID_RX,
    BLECharacteristic::PROPERTY_WRITE | 
    BLECharacteristic::PROPERTY_WRITE_NR |
    BLECharacteristic::PROPERTY_READ |
    BLECharacteristic::PROPERTY_NOTIFY
    );
    // 3. WYMUSZENIE BRAKU SZYFROWANIA (to jest klucz!)
    pRxCharacteristic->setAccessPermissions(ESP_GATT_PERM_READ | ESP_GATT_PERM_WRITE);
    pRxCharacteristic->addDescriptor(new BLE2902());
    pRxCharacteristic->setCallbacks(this);
    pService->start();

    BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(SERVICE_UUID);
    
    // Kluczowe parametry dla Androida, żeby nie zrywał połączenia na starcie:
    pAdvertising->setScanResponse(false);
    pAdvertising->setMinInterval(0x20); // 20ms
    pAdvertising->setMaxInterval(0x40); // 40ms
    
    BLEDevice::startAdvertising();
}

void BleManager::onWrite(BLECharacteristic *pCharacteristic) {
    std::string value = pCharacteristic->getValue();
    if (value.length() > 0) {
        lastMessage = "";
        for (int i = 0; i < value.length(); i++) {
            lastMessage += value[i];
        }
        newMessage = true;
        Serial.print("ODEBRANO: ");
        Serial.println(lastMessage);
    }
}
bool BleManager::hasNewMessage() { return newMessage; }

String BleManager::getMessage() {
    newMessage = false;
    return lastMessage;
}

bool BleManager::isConnected() { return deviceConnected; }
void onDisconnect(BLEServer* pServer) {
    deviceConnected = false;
    Serial.println(">>> Rozłączono. Restart reklamowania...");
    delay(500); // ← daj Androidowi chwilę na "ochłonięcie"
    BLEDevice::startAdvertising();
}