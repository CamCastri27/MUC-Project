#include <comm/communciations.h>

volatile bool deviceConnected = false;


// CONNECTION CALLBACKS
void MyServerCallbacks::onConnect(BLEServer* pServer){
    deviceConnected = true;
    digitalWrite(22, LOW);
    Serial.println("Phone connected!");
}

void MyServerCallbacks::onDisconnect(BLEServer* pServer){
    deviceConnected = false;
    digitalWrite(22, HIGH);
    motors.freeze();
    Serial.println("Phone disconnected, motors off, advertising again");
    BLEDevice::startAdvertising();
}


// COMMAND CALLBACK

// Runs every time the app sends a packet: 3 bytes = [motorIndex, on (0/1), intensity 0-100].
void CommandCallbacks::onWrite(BLECharacteristic* pCharacteristic){
    uint8_t *data = pCharacteristic->getData();
    size_t len = pCharacteristic->getLength();
    if (len != 3){
      Serial.printf("Ignoring packet of length %u\n", (unsigned)len);
      return;
    }
    uint8_t idx = data[0];
    bool on = data[1] != 0;
    int intensity = data[2];
    if (idx >= motors.motorCount()) return;
    motors.setIntensity(idx, !on ? 0 : intensity);
    Serial.printf("Motor %u: %s %d%% -> duty %d\n", idx, on ? "ON" : "OFF", intensity, motors.getIntensity(idx));
}



// INIT CONNECTION
void initBLE(){
    BLEDevice::init(DEVICE_NAME);
    pServer = BLEDevice::createServer();
    pServer->setCallbacks(new MyServerCallbacks());

    // make the bluetooth service
    BLEService *service = pServer->createService(SERVICE_UUID);

    // The goal is to use a characteristic to handle commands
    BLECharacteristic *motorChar = service->createCharacteristic(MOTOR_CHAR_UUID, BLECharacteristic::PROPERTY_WRITE);
    motorChar->setCallbacks(new CommandCallbacks());

    // Start the service
    service->start();

    // Finally, we can start BLE advertising
    BLEAdvertising *adv = BLEDevice::getAdvertising();
    adv->addServiceUUID(SERVICE_UUID);
    adv->setScanResponse(true);
    BLEDevice::startAdvertising();
    Serial.println("Advertising as " DEVICE_NAME);
    digitalWrite(22, HIGH);
}
