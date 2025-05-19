#include <cstdio>
#include <iostream>
#include "pico/stdlib.h"
#include "MotorDriver.h"
#include "HC-SR04.h"
#include "DEV_Config.h"

#include "servo.h"

int main(void)
{    
    stdio_init_all();
    DEV_Delay_ms(500);

    if(DEV_Module_Init()!=0){
        return 1;
    }
    DEV_Delay_ms(3000);

    Motor_Init();
    std::cout << "Initializing AutoMaze 3000...\n";

    setupSensor();
    std::cout << "Sensor_Init\n";

    const auto avoid_zone = 10.0f;
    const auto speed = 100;
    auto distance = 0.0f;
    // const auto servo_pin = 16;

    // std::cout << "Starting servo...\n";
    // servo_enable(16);
    // DEV_Delay_ms(1000);
    // servo_set_position(16, 180);
    // DEV_Delay_ms(1000);
    // servo_set_position(16,0);
    
    while(1)
    {
        distance = readSensor();
        std::cout << "Distance: " << distance << " cm\n";
        if (distance < avoid_zone) {
            std::cout << "Obstacle detected! Stopping...\n";
            Car_Run(brake, 0);
            DEV_Delay_ms(500);
            Car_Run(tankturn, speed);
            DEV_Delay_ms(turn_90deg);
        } else {
            Car_Run(forward, speed);
        }
        DEV_Delay_ms(10);
    }
}
