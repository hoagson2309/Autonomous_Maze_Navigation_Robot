#include <cstdio>
#include <iostream>
#include "pico/stdlib.h"
#include "MotorDriver.h"
#include "HC-SR04.h"
#include "ITR20001.h"

#include "servo.h"

const auto avoid_zone = 15.0f;
const auto speed = 75;

int main(void)
{    
    stdio_init_all();
    DEV_Delay_ms(1000);
    if(DEV_Module_Init()!=0){
        return 1;
    }

// Sensors
    auto f_sensor = USSensor(0, 1);
    auto l_sensor = USSensor(2, 3);
    auto r_sensor = USSensor(4, 5);
    auto car_sensors = Car_UltraSensors(l_sensor,r_sensor,f_sensor);
    distances distance = car_sensors.read_all();

    uint infrared_pins[3] = {26, 27, 28};
    auto infrared = IRSensor(infrared_pins);

// Motors
    auto motor_driver = MotorDriver();

// Timer
    absolute_time_t start_time, end_time;
    bool started = false;
    bool goal_reached = false;
    
    while(1)
    {
        distance = car_sensors.read_all();

        if (!started && infrared.isStartLineDetected()) {
            started = true;
            start_time = get_absolute_time();
            std::cout << "Start line detected — timer started\n";
        }

        if (started && !goal_reached) {
            // normal driving logic
            motor_driver.center_the_car(distance.left, distance.right);
            DEV_Delay_ms(10);
            std::cout << "Distance: " << distance.front << " cm\n";

            if (distance.front < avoid_zone) {
                motor_driver.Car_Run(brake, 0);
                DEV_Delay_ms(500);
                motor_driver.Car_Run(tankturn, speed);
                DEV_Delay_ms(turn_90deg);
            } else {
                motor_driver.Car_Run(forward, speed);
            }

            if (infrared.isGoalDetected()) {
                motor_driver.Car_Run(brake, speed);
                end_time = get_absolute_time();
                goal_reached = true;

                // Calculate elapsed time
                int64_t time_ms = absolute_time_diff_us(start_time, end_time) / 1000;
                std::cout << "Gold coin detected — timer stopped\n";
                std::cout << "Time taken from start to treasure: " << time_ms << " ms\n";
                break;
            }
        }
        DEV_Delay_ms(100);
    }
}
