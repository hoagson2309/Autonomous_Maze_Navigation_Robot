#ifndef __ITR20001_H_
#define __ITR20001_H_

#include <iostream>
#include "DEV_Config.h"
#include "../Sensor/HC-SR04.h"

class IRSensor
{
    uint SENSOR_PIN[3]{26, 27, 28};

public:
    IRSensor();
    IRSensor(uint pins[3]); // Constructor
    void setupSensor();     // Optional for analog
    float readVoltage();    // Read analog voltage from sensor

    bool isPathDetected();      // Detect grey line
    bool isGoalDetected();      // Detect gold coin
    bool isStartLineDetected(); // detect white/dark line at start
    void test_infrared();
    bool delay_ms(UDOUBLE xms);
};

#endif
