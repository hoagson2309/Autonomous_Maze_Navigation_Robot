# include "HC-SR04.h"

void setupSensor() {
    DEV_GPIO_Mode(TRIG_PIN, 1);
    DEV_GPIO_Mode(ECHO_PIN, 0);
}

/**
 * Read the distance from the HC-SR04 sensor (in cm).
 * 
 * @return: distance in cm.
 */
float readSensor() {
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
    float distance = (duration * 0.0343f) / 2.0f;
    return distance;
}