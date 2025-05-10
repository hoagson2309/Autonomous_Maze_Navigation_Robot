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

int MotorPin[4][3]={ {0,1,2},{3,4,5},{6,7,8},{9,10,11} } ;//MA,MB,MC,MD
int MotorDir[2][2]={ {0,1},{1,0} } ;//forward, backward

void Motor_Init(void)
{
    PCA9685_Init(0x40);
    PCA9685_SetPWMFreq(100);
}

void Motor_Run(UBYTE motor, DIR dir, UWORD speed)
{
    PCA9685_SetPwmDutyCycle(MotorPin[motor][0], speed);
    PCA9685_SetLevel(MotorPin[motor][1], MotorDir[dir][0]);
    PCA9685_SetLevel(MotorPin[motor][2], MotorDir[dir][1]);
}

void Car_Run(CAR_DIR dir, UWORD speed)
{
    if (speed > 100) {
        speed = 100;
    } else if (speed < 0) {
        speed = 0;
    }

    switch(dir)
    {
        case forward:
            Motor_Run(MOTORA, FORWARD, speed);
            Motor_Run(MOTORB, FORWARD, speed);
            Motor_Run(MOTORC, FORWARD, speed);
            Motor_Run(MOTORD, FORWARD, speed);
            break;
        case backward:
            Motor_Run(MOTORA, BACKWARD, speed);
            Motor_Run(MOTORB, BACKWARD, speed);
            Motor_Run(MOTORC, BACKWARD, speed);
            Motor_Run(MOTORD, BACKWARD, speed);
            break;
        case turnleft:
            Motor_Run(MOTORA, FORWARD, speed);
            Motor_Run(MOTORB, FORWARD, speed/2);
            Motor_Run(MOTORC, FORWARD, speed);
            Motor_Run(MOTORD, FORWARD, speed/2);
            break;
        case turnright:
            Motor_Run(MOTORA, FORWARD, speed/2);
            Motor_Run(MOTORB, FORWARD, speed);
            Motor_Run(MOTORC, FORWARD, speed/2);
            Motor_Run(MOTORD, FORWARD, speed);
            break;
        case turn180:
            Motor_Run(MOTORA, BACKWARD, speed);
            Motor_Run(MOTORB, FORWARD, speed);
            Motor_Run(MOTORC, BACKWARD, speed);
            Motor_Run(MOTORD, FORWARD, speed);
            break;
        case brake:
            Motor_Stop(MOTORA);
            Motor_Stop(MOTORB);
            Motor_Stop(MOTORC);
            Motor_Stop(MOTORD);
            break;
    }
}

void Motor_Stop(UBYTE motor)
{
    PCA9685_SetPwmDutyCycle(MotorPin[motor][0], 100);
    PCA9685_SetLevel(MotorPin[motor][1], 1);
    PCA9685_SetLevel(MotorPin[motor][2], 1);
}

void Motor_test(void)
{
    if(DEV_Module_Init()!=0){
        return;
    }
    DEV_Delay_ms(3000);
    printf("MOTOR TEST");
    Motor_Init();
    printf("Motor_Init\r\n");
    
    printf("Motor_Run\r\n");
    Car_Run(turn180, 100);
    DEV_Delay_ms(669);
    Car_Run(brake, 100);

    Car_Run(turn180, 100);
    DEV_Delay_ms(334);
    Car_Run(brake, 100);
}
