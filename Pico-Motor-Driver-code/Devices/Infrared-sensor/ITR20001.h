#include "DEV_Config.h"

class IRSensor {
    uint SENSOR_PIN;

public:
    IRSensor(uint pin);        // Constructor
    void setupSensor();        // Optional for analog
    float readVoltage();       // Read analog voltage from sensor

    bool isPathDetected();     // Detect grey line
    bool isGoalDetected();     // Detect gold coin
    bool isStartLineDetected(); // detect white/dark line at start
};
