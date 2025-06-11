/*****************************************************************************
* | File        :   MotorDriver.c
* | Author      :   Waveshare team
* | Function    :   Drive TB6612FNG
* | Info        :
*                TB6612FNG is a driver IC for DC motor with output transistor in
*                LD MOS structure with low ON-resistor. Two input signals, IN1
*                and IN2, can choose one of four modes such as CW, CCW, short
*                brake, and stop mode.
*----------------
* |	This version:   V1.0
* | Date        :   2018-09-04
* | Info        :   Basic version
*
******************************************************************************/
#include "MotorDriver.h"
#include "Debug.h"


MotorDriver::MotorDriver():
    MotorPin{ {0,1,2},{3,4,5},{6,7,8},{9,10,11} },
    MotorDir{ {0,1},{1,0},{1,1} }
{
    Motors_Init();
}


void MotorDriver::Motors_Init(void)
{
    PCA9685_Init(0x40);
    PCA9685_SetPWMFreq(50);
}

void MotorDriver::Motor_Run(UBYTE motor, DIR dir, UWORD speed_)
{
    PCA9685_SetPwmDutyCycle(MotorPin[motor][0], speed_);
    PCA9685_SetLevel(MotorPin[motor][1], MotorDir[dir][0]);
    PCA9685_SetLevel(MotorPin[motor][2], MotorDir[dir][1]);
}

void MotorDriver::Car_Run(CAR_DIR dir, UWORD speed_, UDOUBLE duration)
{
    if (speed_ > 100) {
        speed_ = 100;
    } else if (speed_ <= 0) {
        speed_ = 0;
    }

    switch(dir)
    {
        case forward:
            Motor_Run(MOTORA, FORWARD, speed);
            Motor_Run(MOTORB, FORWARD, speed+1);
            Motor_Run(MOTORC, FORWARD, speed);
            Motor_Run(MOTORD, FORWARD, speed+1);
            break;
        case backward:
            Motor_Run(MOTORA, BACKWARD, speed);
            Motor_Run(MOTORB, BACKWARD, speed);
            Motor_Run(MOTORC, BACKWARD, speed);
            Motor_Run(MOTORD, BACKWARD, speed);
            break;
        case goleft:
            Motor_Run(MOTORA, FORWARD, speed);
            Motor_Run(MOTORB, FORWARD, speed);
            Motor_Run(MOTORC, FORWARD, speed);
            Motor_Run(MOTORD, FORWARD, speed/2);
            break;
        case goright:
            Motor_Run(MOTORA, FORWARD, speed/2);
            Motor_Run(MOTORB, FORWARD, speed);
            Motor_Run(MOTORC, FORWARD, speed/2);
            Motor_Run(MOTORD, FORWARD, speed);
            break;
        case turnleft:
            Motor_Run(MOTORA, FORWARD, speed);
            Motor_Run(MOTORB, BACKWARD, speed);
            Motor_Run(MOTORC, FORWARD, speed);
            Motor_Run(MOTORD, BACKWARD, speed);
            DEV_Delay_ms(duration);
            break;
        case turnright:
            Motor_Run(MOTORA, BACKWARD, speed);
            Motor_Run(MOTORB, FORWARD, speed);
            Motor_Run(MOTORC, BACKWARD, speed);
            Motor_Run(MOTORD, FORWARD, speed);
            DEV_Delay_ms(duration);
            break;
        case turnaround:
            Motor_Run(MOTORA, BACKWARD, speed);
            Motor_Run(MOTORB, FORWARD, speed);
            Motor_Run(MOTORC, BACKWARD, speed);
            Motor_Run(MOTORD, FORWARD, speed);
            DEV_Delay_ms(turn_180deg);
            break;
        case brake:
            Motor_Run(MOTORA, BRAKE, speed);
            Motor_Run(MOTORB, BRAKE, speed);
            Motor_Run(MOTORC, BRAKE, speed);
            Motor_Run(MOTORD, BRAKE, speed);
            break;
        case lateralright:
            Motor_Run(MOTORA, FORWARD, speed);
            Motor_Run(MOTORB, BACKWARD, speed);
            Motor_Run(MOTORC, BACKWARD, speed);
            Motor_Run(MOTORD, FORWARD, speed);
            break;
        case lateralleft:
            Motor_Run(MOTORA, BACKWARD, speed);
            Motor_Run(MOTORB, FORWARD, speed);
            Motor_Run(MOTORC, FORWARD, speed);
            Motor_Run(MOTORD, BACKWARD, speed);
            break;
    }
} 

#define center_threshold 10
#define front_threshold 11
void MotorDriver::center_the_car(distances d)
{
    if (d.left<center_threshold || d.right>center_threshold)
    {
        if (d.right < d.left)
        {
            Car_Run(turnright, 100, 50);
            Car_Run(lateralright, 100);
            DEV_Delay_ms(225);
            Car_Run(brake, 75);
        } else if (d.right > d.left)
        {
            Car_Run(turnleft, 100, 50);
            Car_Run(lateralleft, 100);
            DEV_Delay_ms(225);
            Car_Run(brake, 75);
        }
    }
    if (d.front < front_threshold)
    {
        Car_Run(backward, 100);
        DEV_Delay_ms(150);
        Car_Run(brake, 75);
    }
}