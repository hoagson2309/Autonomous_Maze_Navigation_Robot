#include "DEV_Config.h"

class IRSensor
{
    uint SENSOR_PIN;

public:
    IRSensor(uint pin);    // constructor (sets up the sensor)
    void setupSensor();    // configures the pin
    bool isLineDetected(); // returns true if white (HIGH)
    bool isGoalDetected(); // returns true if gold (LOW)
};
