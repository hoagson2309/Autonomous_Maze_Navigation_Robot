#ifndef __ITR20001_H_
#define __ITR20001_H_

#include "DEV_Config.h"

class IRSensor
{
    uint SENSOR_PIN[3];

public:
    IRSensor(uint pins[3]); // Constructor
    void setupSensor();     // Optional for analog
    float readVoltage();    // Read analog voltage from sensor

    bool isPathDetected();      // Detect grey line
    bool isGoalDetected();      // Detect gold coin
    bool isStartLineDetected(); // detect white/dark line at start
};

#endif
