#include <comm/communciations.h>
#include <controls/controls.h>
/*
This is a general purpose piece of firmware designed for PHR team 25.
The motors each draw 85mA of current, so we are using a transistor to power them. Of course,
this makes analog voltages impossible to do, not to mention the ESP32-C6 doesn't contain a DAC.
To get around this, we are using Pulse Width Modulation (PWM) to control vibrational intensity.

The Android app (android-app/) connects over Bluetooth LE and writes 3-byte packets to the
motor characteristic: [motorIndex 0-4, on 0|1, intensity 0-100].
Motor index order matches pins[]: thumb, index, middle, ring, pinky.

Created by Jordan Smith, Howard Mak, Auska Wang, and Camilo Castrillon
*/

// We can pick the pins here:
#define THUMB 4
#define INDEX 19
#define MIDDLE 23
#define RING 18
#define PINKY 17

BLEServer* pServer = nullptr;
BLECharacteristic* pCommandCharacteristic = nullptr;

Motor motors(5, THUMB, INDEX, MIDDLE, RING, PINKY);

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(22, OUTPUT);
  motors.init();
  initBLE();
}

void loop(){
    // Theres alot going on in the other files,
    // go check it out. Only reason the loop is this simple.
    motors.doIntensity();
}