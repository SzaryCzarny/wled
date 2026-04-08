#ifndef BLE_MANAGER_H
#define BLE_MANAGER_H

#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

// Dziedziczymy po BLECharacteristicCallbacks, aby móc odbierać wiadomości
class BleManager : public BLECharacteristicCallbacks {
private:
    BLECharacteristic *pRxCharacteristic = NULL;
    bool deviceConnected = false;
    String lastMessage = "";
    bool newMessage = false;

public:
    void begin();
    bool hasNewMessage();
    String getMessage();
    bool isConnected();
    
    // Ta funkcja będzie odbierać dane wysłane z Xcode przez sendData()
    void onWrite(BLECharacteristic *pCharacteristic) override;
};

#endif