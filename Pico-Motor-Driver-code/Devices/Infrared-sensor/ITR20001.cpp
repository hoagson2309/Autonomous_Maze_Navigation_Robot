#include "ITR20001.h"

/**
 * @brief Construct a new IRSensor object and initialize the sensor pin.
 * @param pin GPIO pin number connected to the IR sensor.
 */
IRSensor::IRSensor(uint pin) : SENSOR_PIN(pin)
{
    setupSensor();
}

/**
 * @brief Configure the GPIO pin for the IR sensor as input.
 */
void IRSensor::setupSensor()
{
    DEV_GPIO_Mode(SENSOR_PIN, 0);
}

/**
 * @brief Check if a white surface (path) is detected by the IR sensor.
 * @return true if a white surface is detected (HIGH signal), false otherwise.
 */
bool IRSensor::isLineDetected()
{
    return DEV_Digital_Read(SENSOR_PIN) == 1;
}

/**
 * @brief Check if a gold surface (goal) is detected by the IR sensor.
 * @return true if a gold surface is detected (LOW signal), false otherwise.
 */
bool IRSensor::isGoalDetected()
{
    return DEV_Digital_Read(SENSOR_PIN) == 0;
}
