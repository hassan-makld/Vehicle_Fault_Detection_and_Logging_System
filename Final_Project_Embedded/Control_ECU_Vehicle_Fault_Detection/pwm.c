/******************************************************************************
 *
 * Module: PWM (Pulse Width Modulation)
 *
 * File Name: pwm.c
 *
 * Description: Source file for PWM generation using Timer0
 *              Provides function to generate PWM signal on OC0 pin (PB3)
 *              Used for DC motor speed control and other PWM applications
 *              Supports 0-100% duty cycle with 8-bit resolution
 *
 * Author: Hassan Ahmed
 * Date: 29/09/2025
 *
 *******************************************************************************/


#include<avr/io.h>
#include"gpio.h"


/*
 * Description: Generate PWM signal on Timer0 output compare pin (OC0/PB3)
 * Parameters: duty_cycle - Desired duty cycle percentage (0-100%)
 *
 * Timer0 Configuration:
 * - Mode: Fast PWM (WGM01:0 = 1,1)
 * - Compare Output Mode: Non-inverting (COM01 = 1, COM00 = 0)
 *   - OC0 cleared on compare match, set at BOTTOM
 * - Clock: CLK/1024 prescaler (CS02:0 = 1,0,1) for stable frequency
 * - Frequency: F_PWM = F_CPU / (256 × Prescaler)
 *   - With 8MHz CPU: 8000000 / (256 × 1024) ≈ 30.5Hz
 *   - With 16MHz CPU: 16000000 / (256 × 1024) ≈ 61Hz
 *
 * Duty Cycle Calculation:
 * - OCR0 = (duty_cycle × 255) / 100
 * - 0% duty cycle: OCR0 = 0
 * - 100% duty cycle: OCR0 = 255
 * - 50% duty cycle: OCR0 = 128
 *
 * Note: The function configures PB3 (OC0) as output pin automatically
 */
void PWM_Timer0_Start(uint8 duty_cycle)
{
	/* Initialize Timer0 counter to 0 */
	TCNT0 = 0;
	/* Configure Timer0 for Fast PWM mode, non-inverting, with /1024 prescaler */
	TCCR0 = (1 << WGM00) | (1 << WGM01) | (1 << COM01) | (1 << CS01) | (1 << CS00);
	TCCR0 = (1<<WGM00) | (1<<WGM01) | (1<<COM01) | (1<<CS00) | (1<<CS02);
	/* Set OC0 pin (PB3) as output for PWM signal */
	GPIO_setupPinDirection(PORTB_ID,PIN3_ID,PIN_OUTPUT);


	/* Set compare match value based on desired duty cycle */
	OCR0 = ((duty_cycle*255)/100);

}
