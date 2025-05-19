#include "DEV_Config.h"
#include "pico/time.h"

void setupSensor();

#define TRIG_PIN 0
#define ECHO_PIN 1

float readSensor();