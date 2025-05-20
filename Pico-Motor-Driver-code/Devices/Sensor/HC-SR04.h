#include "DEV_Config.h"
#include "pico/time.h"

class UltraSonicSensor {
    uint TRIG_PIN{30}; 
    uint ECHO_PIN{30};
    public:

    UltraSonicSensor(uint trigPin, uint echoPin);
    // Constructor to initialize the sensor pins
    void setupSensor(); 
    // Function to set up the GPIO pins for the sensor
    float readSensor(); 
    // Function to read the distance from the sensor
};