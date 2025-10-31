/******************************************************************************
 *
 * Module: PWM (Pulse Width Modulation)
 *
 * File Name: pwm.h
 *
 * Description: Header file for PWM generation using Timer0
 *              Contains function prototype for PWM signal generation
 *              Used for controlling motor speed, LED brightness, etc.
 *
 * Author: Hassan Ahmed
 * Date: 29/09/2025
 *
 *******************************************************************************/

#ifndef PWM_H_
#define PWM_H_

#include "std_types.h"


/*
 * Description: Generate PWM signal on Timer0 output compare pin (OC0/PB3)
 * Parameters: duty_cycle - Desired duty cycle percentage (0-100%)
 *
 * Features:
 * - Fast PWM mode with 8-bit resolution
 * - Non-inverting output on OC0 pin (PB3)
 * - CLK/1024 prescaler for stable frequency
 * - Automatic pin configuration
 *
 * Output Pin: PB3 (OC0) - Must be connected to motor driver enable pin
 * Typical Use: Speed control for DC motors via L293D/L298D enable pins
 */
void PWM_Timer0_Start(uint8 duty_cycle);

#endif /* PWM_H_ */
