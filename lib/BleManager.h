#ifndef BLE_MANAGER_H
#define BLE_MANAGER_H

#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

// Unikalne identyfikatory (UUID) dla serwisu i charakterystyk
#define SERVICE_UUID           "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_UUID_RX "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"

class BleManager : public BLECharacteristicCallbacks {
private:
    BLEServer *pServer = NULL;
    BLECharacteristic *pRxCharacteristic = NULL;
    bool deviceConnected = false;
    String lastMessage = "";
    bool newMessage = false;

public:
    void begin(const char* deviceName);
    bool hasNewMessage();
    String getMessage();
    bool isConnected();

    // Callback wywoływany, gdy telefon wyśle dane
    void onWrite(BLECharacteristic *pCharacteristic) override;
};

#endif