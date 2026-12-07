#include "nimble_server.hpp"

/*
* Constructor NimBLE_Server()
* @public
* @brief Set the device name, service UUID, and pageTurnCharacteristic UUID.
*/
NimBLE_Server::NimBLE_Server(
  const String& _deviceName, 
  const String& _turnPageServiceUUID, 
  const String& _nextPageCharUUID
  ) {

  deviceName = _deviceName;
  turnPageServiceUUID = _turnPageServiceUUID;
  nextPageCharUUID = _nextPageCharUUID;

}

/* 
* Destructor NimBLE_Server()
* @public
* @brief If the server_ pointer hasn't been wiped, stop advertising.
*/
NimBLE_Server::~NimBLE_Server() {
  if (advertising_ != nullptr) {
    advertising_->stop();
  }
}

/*
* initServer()
* @private
* @brief Initialize the NimBLE device and server
* @return false if device or server fails to initialize. Otherwise, return true.
*/
bool NimBLE_Server::initServer() {
  Serial.println("Initializing BLE device:");
  Serial.println(deviceName);

  // Configure and initialize NimBLE environment  
  NimBLEDevice::init(deviceName.c_str());

  server_ = NimBLEDevice::createServer();
  if (server_ == nullptr) {
    Serial.println("Failed to initialize NimBLE server");
    return false;
  }

  return true;
}

/*
* createGattServices()
* @private
* @brief Initializes GATT attributes and stores as members
*
* @return false if there is no server, service, or characteristic. Otherwise, start the service and return true.
*/
bool NimBLE_Server::initGATTService() {
  if (server_ == nullptr) {
    Serial.println("Error. Cannot initialize GATT services without server and device.");
    return false;
  }

  turnPageService_ = server_->createService(turnPageServiceUUID.c_str());
  if (turnPageService_ == nullptr) {
    Serial.println("Error. Failed to initialize NimBLE service");
    return false;
  }

  // NOTIFY lets the server force push data to the client ONLY when it wants to (button pressed).
  nextPageChar_ = turnPageService_->createCharacteristic(
    nextPageCharUUID.c_str(),
    NIMBLE_PROPERTY::NOTIFY
  );
  if (nextPageChar_ == nullptr) {
    Serial.println("Error. Failed to initialize NimBLE characteristic");
    return false;
  }

  nextPageChar_->setValue("READY");
  turnPageService_->start();
  return true;
}

/*
* configureAdvertising()
* @private
* @brief Configure advertising properties with the service we have
* @return false if the advertising fails to initialize. Otherwise, return true.
*/
bool NimBLE_Server::configureAdvertising() {
  advertising_ = NimBLEDevice::getAdvertising();
  if (advertising_ == nullptr) {
    Serial.println("Error. Failed to get advertising_ from NimBLEDevice: NimBLEDevice::getAdvertising()");
    return false;
  }

  advertising_->addServiceUUID(turnPageServiceUUID.c_str());
  advertising_->setName(deviceName.c_str());

  return true;
}

/*
* configureAdvertising()
* @private
* @brief Configure advertising properties with the service we have
* @return false if there is no advertising object. Otherwise, start the advertising and return whether it started.
*/
bool NimBLE_Server::startAdvertising() {
  if (advertising_ == nullptr) {
    return false;
  }
  return advertising_->start();
}

/*
* begin()
* @public
* @brief Initializes all GATT NimBLE attributes and starts the advertising.
* @return false if the server failed to init, GATT service failed to init, advertising failed 
*         to configure, or couldn't start advertising.
*/
bool NimBLE_Server::begin() {
  if (!initServer()) {
    return false;
  }
  if (!initGATTService()) {
    return false;
  }
  if (!configureAdvertising()) {
    return false;
  }
  return startAdvertising();
}

/*
* notifyNextPageState()
* @public
* @brief Notify the client with the state of the nextPage state (whether the button was pressed).
* @return false if it can't find the next page GATT Characteristic. Otherwise, notify and return true.
*/
bool NimBLE_Server::notifyNextPageState(const String& transmitText) {
  if (nextPageChar_ == nullptr) {
    return false;
  }

  nextPageChar_->setValue(transmitText.c_str());
  nextPageChar_->notify();

  Serial.print("Connected clients: ");
  Serial.println(server_->getConnectedCount());
  return true;
}
