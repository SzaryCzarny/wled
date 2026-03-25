#ifndef BLE_MANAGER_H
#define BLE_MANAGER_H

#include <Arduino.h>

#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include <BLE2902.h> 
#include "BleManager.h"

// Unikalne identyfikatory (UUID) dla serwisu i charakterystyk
#define SERVICE_UUID           "0000FFE0-0000-1000-8000-00805F9B34FB"
#define CHARACTERISTIC_UUID_RX "0000FFE1-0000-1000-8000-00805F9B34FB"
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