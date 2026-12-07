#pragma once

#include <Arduino.h>
#include <NimBLEDevice.h>

/*
* GATT
* Profile (collection of services)
* Services (groups of related features. e.g. "Page Turning Service", "Brightness Adjuster Service")
* Characteristics (Data inside a service)
* Descriptors (characteristic metadata)
*/

class NimBLE_Server {
  private:
    String deviceName;
    String turnPageServiceUUID; // Labels overall type of data (e.g. Food pedal service)
    String nextPageCharUUID; // Labels specific type of data (e.g. page turn)

    NimBLEServer* server_ = nullptr;
    NimBLEService* turnPageService_ = nullptr;
    NimBLECharacteristic* nextPageChar_ = nullptr;
    NimBLEAdvertising* advertising_ = nullptr;

    bool initServer();
    bool initGATTService();
    bool configureAdvertising();
    bool startAdvertising();
  
  public:
    NimBLE_Server(const String& _deviceName, const String& _turnPageServiceUUID, const String& _nextPageCharUUID);
    ~NimBLE_Server();
    bool begin();
    bool notifyNextPageState(const String& transmitText);
};
