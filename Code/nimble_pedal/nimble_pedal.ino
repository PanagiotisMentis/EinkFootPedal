#include "nimble_server.hpp"

#define DEVICE_NAME "eink_pedal"
#define SERVICE_UUID "a1917659-5f37-45fa-9115-0f1fe645e834"
#define CHARACTERISTIC_UUID "1d754195-a013-49e8-9172-93489c55198f"

#define TOUCH_PIN 15

bool pressed = false;
NimBLE_Server bleServer(DEVICE_NAME, SERVICE_UUID, CHARACTERISTIC_UUID);

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("Starting BLE server...");

  if (bleServer.begin()) {
    Serial.println("BLE server started successfully!");
    Serial.println("Waiting for BLE client...");
  } else {
    Serial.println("BLE server failed to start!");
  }

  Serial.println("Sends NEXT_PAGE text once every 4 seconds.");
}

void loop() {
  if (!digitalRead(TOUCH_PIN)) {
    pressed = false;
    return;
  }

  if (!pressed) {
    bool success = bleServer.notifyNextPageState("NEXT_PAGE");
    pressed = true;
  } 
}