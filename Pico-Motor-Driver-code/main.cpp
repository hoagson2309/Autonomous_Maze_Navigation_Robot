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
    const auto speed = 75;

    auto f_sensor = USSensor(0, 1);
    auto l_sensor = USSensor(2, 3);
    auto r_sensor = USSensor(4, 5);
    auto car_sensors = Car_UltraSensors(l_sensor,r_sensor,f_sensor);
    std::cout << "Sensor_Init\n";

    auto infrared = IRSensor(18);
    // while (1)
    // {
    //     if(infrared.isGoalDetected()) std::cout << "GOAL\n";
    //     else if(infrared.isStartLineDetected()) std::cout << "EXIT\n";
    //     else if (infrared.isPathDetected()) std::cout << "RUNNING\n";
    //     DEV_Delay_ms(1000);
    // }

    auto motor_driver = MotorDriver();   
    std::cout << "Motor_Init\n";
    
    while(1)
    {
        distances distance = car_sensors.read_all();

        std::cout << "Distance: " << distance.front << " cm\n";
        if (distance.front < avoid_zone) {
            std::cout << "Obstacle detected! Stopping...\n";
            motor_driver.Car_Run(brake, 0);
            DEV_Delay_ms(500);
            motor_driver.Car_Run(tankturn, speed);
            DEV_Delay_ms(turn_90deg);
        } else {
            motor_driver.Car_Run(forward, speed);
            motor_driver.center_the_car(distance.left,distance.right);
        }
        
        if(infrared.isGoalDetected()) std::cout << "GOAL\n";
        else if(infrared.isStartLineDetected()) std::cout << "EXIT\n";
        else if (infrared.isPathDetected()) std::cout << "RUNNING\n";
        DEV_Delay_ms(1000);
        DEV_Delay_ms(10);
    }
}
