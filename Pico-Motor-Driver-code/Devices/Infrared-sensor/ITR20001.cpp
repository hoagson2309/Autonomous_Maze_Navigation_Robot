#include "ITR20001.h"
#include "hardware/adc.h"

IRSensor::IRSensor() {
    setupSensor();
}

IRSensor::IRSensor(uint pins[3]) {
    for (int i = 0; i < 3; ++i) {
        SENSOR_PIN[i] = pins[i];
    }
    setupSensor();
}

void IRSensor::setupSensor() {
    adc_init(); // Initialize ADC hardware

    // Map all sensor pins to ADC function (GPIO 26, 27, 28)
    for (uint i = 0; i < 3; i++) {
        if (SENSOR_PIN[i] >= 26 && SENSOR_PIN[i] <= 28) {
            adc_gpio_init(SENSOR_PIN[i]);
        }
    }
}

float IRSensor::readVoltage() {
    float min_voltage = 3.3f;
    for (int i = 0; i < 3; ++i) {
        // Select the correct ADC input for each pin
        if (SENSOR_PIN[i] == 26)
            adc_select_input(0); // ADC0
        else if (SENSOR_PIN[i] == 27)
            adc_select_input(1); // ADC1
        else if (SENSOR_PIN[i] == 28)
            adc_select_input(2); // ADC2
        uint16_t raw = adc_read(); // 12-bit: 0-4095
        float voltage = (raw / 4095.0f) * 3.3f;
        if (voltage < min_voltage)  
            min_voltage = voltage;
    }
    return min_voltage;
}

// Thresholds need tuning based on testing
bool IRSensor::isPathDetected() {
    float v = readVoltage();
    return v >= 1.0f;
}

bool IRSensor::isGoalDetected() {
    float v = readVoltage();
    return v <= 0.20f;
}

bool IRSensor::isStartLineDetected() {
    float v = readVoltage();
    return (v > 0.20f && v < 1.0f);
}

void IRSensor::test_infrared()
{
    while (1)
    {
        auto v = readVoltage();
        std::cout << v;
        if(isGoalDetected())
        {
            std::cout << " GOAL\n";
        } else if (isStartLineDetected())
        {
            std::cout<< " WHITE LINE\n";
        } else if (isPathDetected())
        {
            std::cout << " PATH\n";
        }
        DEV_Delay_ms(1000);
    }
}

# define danger_front_zone 5
bool IRSensor::delay_ms(UDOUBLE xms)
{
    absolute_time_t start_time, end_time;
    start_time = get_absolute_time();
    end_time = get_absolute_time();
    bool detect = false;
    while (absolute_time_diff_us(start_time, end_time) / 1000 < xms)
    {
        if (isGoalDetected() || isStartLineDetected())
            detect = true;
        end_time = get_absolute_time();
    }
    return detect;
}