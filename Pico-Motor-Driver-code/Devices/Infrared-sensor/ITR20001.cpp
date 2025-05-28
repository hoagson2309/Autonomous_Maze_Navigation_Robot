#include "ITR20001.h"
#include "hardware/adc.h"

IRSensor::IRSensor(uint pin) : SENSOR_PIN(pin) {
    setupSensor();
}

void IRSensor::setupSensor() {
    adc_init(); // Initialize ADC hardware

    // Map GPIO pin to ADC channel
    if (SENSOR_PIN == 26)
        adc_gpio_init(26); // ADC0
    else if (SENSOR_PIN == 27)
        adc_gpio_init(27); // ADC1
    else if (SENSOR_PIN == 28)
        adc_gpio_init(28); // ADC2
}

float IRSensor::readVoltage() {
    if (SENSOR_PIN == 26)
        adc_select_input(0); // ADC0
    else if (SENSOR_PIN == 27)
        adc_select_input(1); // ADC1
    else if (SENSOR_PIN == 28)
        adc_select_input(2); // ADC2

    uint16_t raw = adc_read(); // 12-bit: 0-4095
    return (raw / 4095.0f) * 3.3f;
}

// Thresholds need tuning based on testing
bool IRSensor::isPathDetected() {
    float v = readVoltage();
    return v > 1.2f && v < 2.2f;
}

bool IRSensor::isGoalDetected() {
    float v = readVoltage();
      return v > 2.4f;
}

bool IRSensor::isStartLineDetected() {
    float v = readVoltage();
    return v < 1.0f;
}
