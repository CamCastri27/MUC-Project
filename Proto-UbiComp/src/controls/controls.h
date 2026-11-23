#ifndef CONTROLS_H
#define CONTROLS_H

#include <Arduino.h>

/*
typedef struct {
    uint8_t batteryLevel;
    bool isCharging;
} BatteryInfo;

extern BatteryInfo batteryStats;
*/
#define MIN_DUTY 57
#define MAX_DUTY 255

class Motor {
    public:
        Motor(int amount, uint8_t startingPin);
        void init();
        Motor(uint8_t amount, uint8_t pin0, uint8_t pin1, uint8_t pin2, uint8_t pin3, uint8_t pin4);
        void setIntensity(int idx, uint8_t intensity);
        uint8_t getIntensity(int idx);
        void doIntensity();
        void freeze();
        uint8_t motorCount(){ return numMotors;}
        
    private:
        volatile bool dutyChange = false;
        static constexpr uint8_t MAX_MOTORS = 5;
        uint8_t numMotors;
        uint8_t pins[MAX_MOTORS];
        volatile bool initialized[MAX_MOTORS];
        volatile uint8_t values[MAX_MOTORS];
};

extern Motor motors;
#endif