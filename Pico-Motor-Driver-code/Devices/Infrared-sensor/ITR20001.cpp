#include "ITR20001.h"

IRSensor::IRSensor(uint pin) : SENSOR_PIN(pin)
{
    setupSensor();
}

void IRSensor::setupSensor()
{
    DEV_GPIO_Mode(SENSOR_PIN, 0); // 0 is the default mode
}

bool IRSensor::isPathDetected()
{
    return DEV_Digital_Read(SENSOR_PIN) == 1; // Returns true if white surface is detected (HIGH signal)
}

bool IRSensor::isGoalDetected()
{
    return DEV_Digital_Read(SENSOR_PIN) == 0; // Returns true if gold surface is detected (LOW signal)
}
