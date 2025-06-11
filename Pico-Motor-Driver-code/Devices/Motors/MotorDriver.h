/*****************************************************************************
 * | File        :   MotorDriver.h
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
#ifndef __MOTORDRIVER_H_
#define __MOTORDRIVER_H_

#include "../Sensor/HC-SR04.h"
#include "DEV_Config.h"
#include "PCA9685.h"

// GPIO config
//  #define PWMA        0
//  #define AIN1        1
//  #define AIN2        2
//  #define PWMB        3
//  #define BIN1        4
//  #define BIN2        5
//  #define PWMC        6
//  #define CIN1        7
//  #define CIN2        8
//  #define PWMD        9
//  #define DIN1        10
//  #define DIN2        11

#define MOTORA 0
#define MOTORB 1
#define MOTORC 2
#define MOTORD 3

#define turn_90deg 595
#define turn_180deg (turn_90deg*2)

#define speed 75

typedef enum
{   
    FORWARD = 0,
    BACKWARD,
    BRAKE
} DIR;

typedef enum
{
    forward = 0,
    backward,
    goleft,
    goright,
    turnleft,
    turnright,
    turnaround,
    brake,
    lateralright,
    lateralleft,
} CAR_DIR;

class MotorDriver
{   private:
    int MotorPin[4][3]; // {MA,MB,MC,MD}
    int MotorDir[3][2]; // {forward, backward, brake}
    public:
    MotorDriver();
    void Motors_Init(void);
    void Motor_Run(UBYTE motor, DIR dir, UWORD speed_);
    void Car_Run(CAR_DIR dir, UWORD speed_, UDOUBLE duration = turn_90deg);
    void center_the_car(distances d);
};

#endif