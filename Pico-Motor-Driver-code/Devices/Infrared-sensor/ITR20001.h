#include "DEV_Config.h"

class IRSensor
{
    uint Sensor_PIN{..};

public:
    IRSensor(uint pin);    // constructor (sets up the sensor)
    void setupSensor();    // configures the pin
    bool isPathDetected(); // returns true if white (HIGH)
    bool isGoalDetected(); // returns true if gold (LOW)
};
