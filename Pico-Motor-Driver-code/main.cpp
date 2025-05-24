#include <cstdio>
#include <iostream>
#include "pico/stdlib.h"
#include "MotorDriver.h"
#include "HC-SR04.h"
#include "ITR20001.h"

#include "servo.h"

int main(void)
{    
    stdio_init_all();
    DEV_Delay_ms(1000);
    if(DEV_Module_Init()!=0){
        return 1;
    }

    const auto avoid_zone = 10.0f;
    const auto speed = 100;
    auto distance = 0.0f;

    auto forward_sensor = UltraSonicSensor(0, 1);
    std::cout << "Sensor_Init\n";

    // const auto servo_pin = 16;
    // auto servo = Servo(servo_pin);
    // std::cout << "Starting servo...\n";

    // servo.servo_set_position(0);
    // for (uint16_t i = 0; i <= 180; i++)
    // {
    //     servo.servo_set_position(i);
    //     DEV_Delay_ms(25);
    // }
    // DEV_Delay_ms(1000);
    // servo.servo_set_position(90);

    auto infrared = IRSensor(18);
    while (1)
    {
        if (infrared.isPathDetected()) std::cout << "Exit line reached, escaped the maze!\n";
        else if (infrared.isGoalDetected()) std::cout << "Treasure found!\n";
        else std::cout << "Running ...\n";
        DEV_Delay_ms(1000);
    }

    auto motor_driver = MotorDriver();   
    std::cout << "Motor_Init\n";
    
    while(1)
    {
        distance = forward_sensor.readSensor();
        std::cout << "Distance: " << distance << " cm\n";
        if (distance < avoid_zone) {
            std::cout << "Obstacle detected! Stopping...\n";
            motor_driver.Car_Run(brake, 0);
            DEV_Delay_ms(500);
            motor_driver.Car_Run(tankturn, speed);
            DEV_Delay_ms(turn_90deg);
        } else {
            motor_driver.Car_Run(forward, speed);
        }
        DEV_Delay_ms(10);
    }
}
