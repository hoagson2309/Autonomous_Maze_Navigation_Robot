#include "HC-SR04.h"
#include "../Motors/MotorDriver.h"

#define USSensor_speed_of_sound 0.0343f // cm/us

USSensor::USSensor(uint trigPin, uint echoPin) : TRIG_PIN(trigPin), ECHO_PIN(echoPin)
{
    setupSensor();
}

/**
 * Set up the GPIO pins for the HC-SR04 sensor.
 * TRIG_PIN: Trigger pin (output)
 * ECHO_PIN: Echo pin (input)
 */
void USSensor::setupSensor()
{
    DEV_GPIO_Mode(TRIG_PIN, 1);
    DEV_GPIO_Mode(ECHO_PIN, 0);
}

/**
 * Read the distance from the HC-SR04 sensor (in cm).
 *
 * @return: distance in cm.
 */
float USSensor::readSensor()
{
    DEV_Digital_Write(TRIG_PIN, 0);
    DEV_Delay_ms(2);
    DEV_Digital_Write(TRIG_PIN, 1);
    DEV_Delay_ms(10);
    DEV_Digital_Write(TRIG_PIN, 0);

    while (DEV_Digital_Read(ECHO_PIN) == 0)
        ;

    absolute_time_t start = get_absolute_time();

    while (DEV_Digital_Read(ECHO_PIN) == 1)
        ;

    absolute_time_t end = get_absolute_time();

    float duration = absolute_time_diff_us(start, end);
    float distance = (duration * USSensor_speed_of_sound) / 2.0f;
    return distance;
}
Car_UltraSensors::Car_UltraSensors() : left_{USSensor(2, 3)}, right_{USSensor(4, 5)}, front_{USSensor(0, 1)}
{
}
Car_UltraSensors::Car_UltraSensors(USSensor left, USSensor right, USSensor front)
    : left_{left}, right_{right}, front_{front}
{
}

distances Car_UltraSensors::read_all()
{
    float left = left_.readSensor();
    float right = right_.readSensor();
    float front = front_.readSensor();
    distances measurements = {left, right, front};
    return measurements;
}

wall Car_UltraSensors::read_wall(distances m)
{
    wall Walls = {m.left < wall_detect, m.right < wall_detect, m.front < f_wall_detect};
    return Walls;
}