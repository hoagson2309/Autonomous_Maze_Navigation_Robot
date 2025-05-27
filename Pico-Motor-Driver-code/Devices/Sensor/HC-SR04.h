#include "DEV_Config.h"
#include "pico/time.h"

struct distances
{
    float left;
    float right;
    float front;
}; // < 25cm = wall

class USSensor {
    uint TRIG_PIN{30}; 
    uint ECHO_PIN{30};
    public:

    USSensor(uint trigPin, uint echoPin);
    // Constructor to initialize the sensor pins
    void setupSensor(); 
    // Function to set up the GPIO pins for the sensor
    float readSensor(); 
    // Function to read the distance from the sensor
};

class Car_UltraSensors  {
    USSensor left_;
    USSensor right_;
    USSensor front_;

    public:
    Car_UltraSensors(USSensor left, USSensor right, USSensor front);
    distances read_all();
};