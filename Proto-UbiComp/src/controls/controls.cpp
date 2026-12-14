#include <controls/controls.h>

#define MOTOR_PWM_FREQ 20000
#define MOTOR_PWM_RESOLUTION 8

Motor::Motor(int amount = 5, uint8_t startingPin = 13){
    numMotors = amount;
}

Motor::Motor(uint8_t amount, uint8_t pin0 = 0, uint8_t pin1 = 0, uint8_t pin2 = 0, uint8_t pin3 = 0, uint8_t pin4 = 0){
    Serial.begin(115200);
    numMotors = min(amount, MAX_MOTORS);

    uint8_t motorPins[MAX_MOTORS] = {pin0, pin1, pin2, pin3, pin4};

    for (uint8_t i = 0; i < MAX_MOTORS; i++){
        pins[i] = motorPins[i];
        Serial.println(motorPins[i]);
        initialized[i] = false;
    }
}

void Motor::init(){
    for (int i = 0; i < numMotors; i++){
        initialized[i] = ledcAttach(pins[i], MOTOR_PWM_FREQ, MOTOR_PWM_RESOLUTION);

        if (initialized[i]) ledcWrite(pins[i], 0);
        else Serial.printf("Init failed for GPIO %d\n", pins[i]);
    }
}

void Motor::setIntensity(int idx, uint8_t intensity){
    if (idx >= numMotors || !initialized[idx]) return;
    values[idx] = intensity;
    dutyChange = true;
}

void Motor::doIntensity(){
    if (!dutyChange) return;
    for (int i = 0; i < numMotors; i++){
        if (initialized[i]){
            ledcWrite(pins[i], values[i] == 0 ? 0 : map(values[i], 0, 100, MIN_DUTY, MAX_DUTY)); 
            Serial.printf("Wrote to Motor %d value %d\n",pins[i], map(values[i], 0, 100, MIN_DUTY, MAX_DUTY));
        } 
    }
   
    dutyChange = false;   
}

uint8_t Motor::getIntensity(int idx){
    if (idx >= 0 && idx < numMotors) return values[idx];
    else return 255;
}

void Motor::freeze(){
    for (int i = 0; i < numMotors; i++){
        if (initialized[i]) values[i] = 0; // ledcWrite(pins[i], 0);
    }
    dutyChange = true;
}