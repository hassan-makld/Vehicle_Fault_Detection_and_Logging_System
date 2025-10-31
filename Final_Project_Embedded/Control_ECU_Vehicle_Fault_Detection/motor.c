/******************************************************************************
 *
 * Module: DC Motor
 *
 * File Name: motor.c
 *
 * Description: Source file for DC Motor driver
 *              Provides functions to control two DC motors with speed and direction
 *              Uses L293D/L298D motor driver logic with PWM for speed control
 *              Supports clockwise, anti-clockwise, and stop operations
 *
 * Author: Hassan Ahmed
 * Date: 29/09/2025
 *
 *******************************************************************************/

#include"motor.h"
#include"pwm.h"


/*
 * Description: Initialize both DC motors by setting control pins as outputs
 * Configures IN1, IN2, IN3, IN4 pins as output pins for motor control
 * Sets all motor control pins to LOW (stop state) initially
 * Motor1: IN1 (PB0), IN2 (PB1) - Motor2: IN3 (PB4), IN4 (PB5)
 * PWM is handled separately through Timer0 for speed control
 */
void DcMotor_Init(void)
{
	GPIO_setupPinDirection(IN1_PORT, IN1, PIN_OUTPUT);
	GPIO_setupPinDirection(IN2_PORT, IN2, PIN_OUTPUT);
	GPIO_setupPinDirection(IN3_PORT, IN3, PIN_OUTPUT);
	GPIO_setupPinDirection(IN4_PORT, IN4, PIN_OUTPUT);
	GPIO_writePin(IN1_PORT, IN1, LOGIC_LOW);
	GPIO_writePin(IN2_PORT, IN2, LOGIC_LOW);
	GPIO_writePin(IN3_PORT, IN3, LOGIC_LOW);
	GPIO_writePin(IN4_PORT, IN4, LOGIC_LOW);
}


/*
 * Description: Control DC Motor 1 with specified state and speed
 * Parameters:
 *   state - Motor direction/state (STOP, CW, A_CW)
 *   speed - Motor speed (0-100%) where 100 = FULL_SPEED
 *
 * Control Logic:
 * - STOP: IN1=LOW, IN2=LOW (Motor coasts to stop)
 * - CW (Clockwise): IN1=HIGH, IN2=LOW (Motor rotates forward)
 * - A_CW (Anti-Clockwise): IN1=LOW, IN2=HIGH (Motor rotates backward)
 *
 * Speed Control:
 * - Uses PWM on Timer0 to control motor speed
 * - Speed value converted to PWM duty cycle (0-255)
 * - FULL_SPEED (100) = 100% duty cycle
 */
void DcMotor1_Rotate(DcMotor_State state, uint8 speed)
{
	switch(state)
	{
	case STOP:
		GPIO_writePin(IN1_PORT, IN1, LOGIC_LOW);
		GPIO_writePin(IN2_PORT, IN2, LOGIC_LOW);
		break;
	case CW:
		GPIO_writePin(IN1_PORT, IN1, LOGIC_HIGH);
		GPIO_writePin(IN2_PORT, IN2, LOGIC_LOW);
		break;
	case A_CW:
		GPIO_writePin(IN1_PORT, IN1, LOGIC_LOW);
		GPIO_writePin(IN2_PORT, IN2, LOGIC_HIGH);
		break;
	default:
	    GPIO_writePin(IN1_PORT, IN1, LOGIC_LOW);
	    GPIO_writePin(IN2_PORT, IN2, LOGIC_LOW);
	    break;
	}
	PWM_Timer0_Start(speed);
}


/*
 * Description: Control DC Motor 2 with specified state and speed
 * Parameters:
 *   state - Motor direction/state (STOP, CW, A_CW)
 *   speed - Motor speed (0-100%) where 100 = FULL_SPEED
 *
 * Control Logic:
 * - STOP: IN3=LOW, IN4=LOW (Motor coasts to stop)
 * - CW (Clockwise): IN3=HIGH, IN4=LOW (Motor rotates forward)
 * - A_CW (Anti-Clockwise): IN3=LOW, IN4=HIGH (Motor rotates backward)
 *
 * Note: Both motors share the same PWM signal for speed control
 * Changing speed for one motor affects both motors simultaneously
 */
void DcMotor2_Rotate(DcMotor_State state, uint8 speed)
{
	switch(state)
	{
	case STOP:
		GPIO_writePin(IN3_PORT, IN3, LOGIC_LOW);
		GPIO_writePin(IN4_PORT, IN4, LOGIC_LOW);
		break;
	case CW:
		GPIO_writePin(IN3_PORT, IN3, LOGIC_HIGH);
		GPIO_writePin(IN4_PORT, IN4, LOGIC_LOW);
		break;
	case A_CW:
		GPIO_writePin(IN3_PORT, IN3, LOGIC_LOW);
		GPIO_writePin(IN4_PORT, IN4, LOGIC_HIGH);
		break;
	default:
	    GPIO_writePin(IN3_PORT, IN3, LOGIC_LOW);
	    GPIO_writePin(IN4_PORT, IN4, LOGIC_LOW);
	    break;
	}
	PWM_Timer0_Start(speed);
}
