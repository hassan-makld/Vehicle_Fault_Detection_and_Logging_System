/******************************************************************************
 *
 * Module: DC Motor
 *
 * File Name: motor.h
 *
 * Description: Header file for DC Motor driver
 *              Contains pin definitions, motor states, and function prototypes
 *              Supports dual motor control with independent direction and shared speed
 *
 * Author: Hassan Ahmed
 * Date: 29/09/2025
 *
 *******************************************************************************/

#ifndef MOTOR_H_
#define MOTOR_H_
#include"std_types.h"
#include"gpio.h"


/* PWM Enable pin for both motors (Timer0 OC0 pin) */
#define ENABLE1 PIN3_ID


/* Motor 1 Control Pins (L293D/L298D Inputs) */
#define IN1 PIN0_ID
#define IN2 PIN1_ID
#define IN1_PORT PORTB_ID
#define IN2_PORT PORTB_ID


/* Motor 2 Control Pins (L293D/L298D Inputs) */
#define IN3 PIN4_ID
#define IN4 PIN5_ID
#define IN3_PORT PORTB_ID
#define IN4_PORT PORTB_ID


/*
 * Description: Enum for DC motor rotation states
 * Values:
 * STOP - Motor stopped (both control pins LOW)
 * CW   - Clockwise rotation (forward direction)
 * A_CW - Anti-Clockwise rotation (reverse direction)
 */
typedef enum{
	STOP,CW,A_CW
}DcMotor_State;

/* Maximum speed value for motor (100% duty cycle) */
#define FULL_SPEED 100
/* Initialize both DC motors by setting control pins as outputs */
void DcMotor_Init(void);
/* Control DC Motor 1 with specified direction and speed (0-100%) */
void DcMotor1_Rotate(DcMotor_State state, uint8 speed);

/* Control DC Motor 2 with specified direction and speed (0-100%) */
void DcMotor2_Rotate(DcMotor_State state, uint8 speed);

#endif /* MOTOR_H_ */
