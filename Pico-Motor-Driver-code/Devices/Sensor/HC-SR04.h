#ifndef __HC_SR04_H_
#define __HC_SR04_H_

#include "DEV_Config.h"
#include "pico/time.h"

struct distances
{
    float left;
    float right;
    float front;
};

#define wall_detect 20.0f
#define f_wall_detect 10.0f

struct wall
{
    bool left{1};
    bool right{1};
    bool front{1};
}; // < 20cm = wall

class USSensor
{
    uint TRIG_PIN;
    uint ECHO_PIN;

public:
    USSensor(uint trigPin, uint echoPin);
    void setupSensor();
    float readSensor();
};

class Car_UltraSensors
{
    USSensor left_;
    USSensor right_;
    USSensor front_;

public:
    Car_UltraSensors();
    Car_UltraSensors(USSensor left, USSensor right, USSensor front);
    distances read_all();
    wall read_wall(distances m);

};

#endif
