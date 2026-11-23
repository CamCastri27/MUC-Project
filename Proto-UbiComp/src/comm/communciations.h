#ifndef COMM_H
#define COMM_H

#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include <controls/controls.h>

#define DEVICE_NAME       "HapticGlove"
#define SERVICE_UUID      "bee1b769-d394-4dde-8dfa-8117e8b231ac"
#define MOTOR_CHAR_UUID   "8f1d0002-6b5a-4c2e-9a3e-5c1f0e7a2b10"




typedef struct {
    uint8_t motor; // which motor this applies to
    bool isOn;
    uint8_t intensity; // PWM frequency
} DeviceCommand;

extern DeviceCommand command;




// GLOBAL VARIABLES
extern BLEServer* pServer;
extern BLECharacteristic* pCommandCharacteristic;

extern volatile bool deviceConnected;

// CALLBACKS
class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer* pServer);
  void onDisconnect(BLEServer* pServer);
};


class CommandCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic* pCharacteristic);
};

// GENERAL FUNCTIONS
void initBLE();

#endif