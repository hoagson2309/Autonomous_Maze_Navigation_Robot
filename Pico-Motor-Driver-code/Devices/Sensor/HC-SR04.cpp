#include "HC-SR04.h"
#define UltraSonicSensor_speed_of_sound 0.0343f // cm/us
/**
 * Constructor to initialize the HC-SR04 sensor pins.
 * TRIG_PIN: Trigger pin (output)
 * ECHO_PIN: Echo pin (input)
 */
UltraSonicSensor::UltraSonicSensor(uint trigPin, uint echoPin) : TRIG_PIN(trigPin), ECHO_PIN(echoPin)
{
    setupSensor();
}
/**
 * Set up the GPIO pins for the HC-SR04 sensor.
 * TRIG_PIN: Trigger pin (output)
 * ECHO_PIN: Echo pin (input)
 */
void UltraSonicSensor::setupSensor()
{
    DEV_GPIO_Mode(TRIG_PIN, 1);
    DEV_GPIO_Mode(ECHO_PIN, 0);
}

/**
 * Read the distance from the HC-SR04 sensor (in cm).
 *
 * @return: distance in cm.
 */
float UltraSonicSensor::readSensor()
{
    DEV_Digital_Write(TRIG_PIN, 0);
    DEV_Delay_ms(2);
    DEV_Digital_Write(TRIG_PIN, 1);
    DEV_Delay_ms(10);
    DEV_Digital_Write(TRIG_PIN, 0);

    while (DEV_Digital_Read(ECHO_PIN) == 0);

    absolute_time_t start = get_absolute_time();

    while (DEV_Digital_Read(ECHO_PIN) == 1);

    absolute_time_t end = get_absolute_time();

    float duration = absolute_time_diff_us(start, end);
    float distance = (duration * UltraSonicSensor_speed_of_sound) / 2.0f;
    return distance;
}