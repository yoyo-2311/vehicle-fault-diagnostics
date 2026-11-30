/******************************************************************************
 *
 * Module: DC Motor
 *
 * File Name: dc_motor.c
 *
 * Description: Source file for DC Motor driver (Enhanced for smooth PWM control)
 *
 * Author: Youssef Sameh
 *
 *******************************************************************************/


#include "dc_motor.h"
#include "gpio.h"

/*******************************************************************************
 *                      Functions Definitions                                  *
 *******************************************************************************/

void DcMotor_Init(void)
{
    /* Motor A pins */
    GPIO_setupPinDirection(MOTOR_A_IN1_PORT_ID, MOTOR_A_IN1_PIN_ID, PIN_OUTPUT);
    GPIO_setupPinDirection(MOTOR_A_IN2_PORT_ID, MOTOR_A_IN2_PIN_ID, PIN_OUTPUT);

    /* Motor B pins */
    GPIO_setupPinDirection(MOTOR_B_IN1_PORT_ID, MOTOR_B_IN1_PIN_ID, PIN_OUTPUT);
    GPIO_setupPinDirection(MOTOR_B_IN2_PORT_ID, MOTOR_B_IN2_PIN_ID, PIN_OUTPUT);

    /* PWM pin (shared for both motors) */
    GPIO_setupPinDirection(PORTB_ID, PIN3_ID, PIN_OUTPUT);

    /* Initially stop */
    GPIO_writePin(MOTOR_A_IN1_PORT_ID, MOTOR_A_IN1_PIN_ID, LOGIC_LOW);
    GPIO_writePin(MOTOR_A_IN2_PORT_ID, MOTOR_A_IN2_PIN_ID, LOGIC_LOW);
    GPIO_writePin(MOTOR_B_IN1_PORT_ID, MOTOR_B_IN1_PIN_ID, LOGIC_LOW);
    GPIO_writePin(MOTOR_B_IN2_PORT_ID, MOTOR_B_IN2_PIN_ID, LOGIC_LOW);

    PWM_Timer0_Start(0);  /* Start PWM but with 0% speed */
}


void DcMotor_Rotate(DCMotor_ID id, DCMotor_state state, uint8 speed)
{
    /* Convert % speed to 0–255 */
    uint8 pwm_value = (uint8)((speed * 255UL) / 100UL);

    switch(id)
    {
    case MOTOR_A:
        switch(state)
        {
        case STOP:
            GPIO_writePin(MOTOR_A_IN1_PORT_ID, MOTOR_A_IN1_PIN_ID, LOGIC_LOW);
            GPIO_writePin(MOTOR_A_IN2_PORT_ID, MOTOR_A_IN2_PIN_ID, LOGIC_LOW);
            break;

        case CW:
            GPIO_writePin(MOTOR_A_IN1_PORT_ID, MOTOR_A_IN1_PIN_ID, LOGIC_HIGH);
            GPIO_writePin(MOTOR_A_IN2_PORT_ID, MOTOR_A_IN2_PIN_ID, LOGIC_LOW);
            break;

        case CCW:
            GPIO_writePin(MOTOR_A_IN1_PORT_ID, MOTOR_A_IN1_PIN_ID, LOGIC_LOW);
            GPIO_writePin(MOTOR_A_IN2_PORT_ID, MOTOR_A_IN2_PIN_ID, LOGIC_HIGH);
            break;
        }
        break;

    case MOTOR_B:
        switch(state)
        {
        case STOP:
            GPIO_writePin(MOTOR_B_IN1_PORT_ID, MOTOR_B_IN1_PIN_ID, LOGIC_LOW);
            GPIO_writePin(MOTOR_B_IN2_PORT_ID, MOTOR_B_IN2_PIN_ID, LOGIC_LOW);
            break;

        case CW:
            GPIO_writePin(MOTOR_B_IN1_PORT_ID, MOTOR_B_IN1_PIN_ID, LOGIC_HIGH);
            GPIO_writePin(MOTOR_B_IN2_PORT_ID, MOTOR_B_IN2_PIN_ID, LOGIC_LOW);
            break;

        case CCW:
            GPIO_writePin(MOTOR_B_IN1_PORT_ID, MOTOR_B_IN1_PIN_ID, LOGIC_LOW);
            GPIO_writePin(MOTOR_B_IN2_PORT_ID, MOTOR_B_IN2_PIN_ID, LOGIC_HIGH);
            break;
        }
        break;
    }

    /* Shared PWM signal for both motors */
    PWM_Timer0_Start(pwm_value);
}
