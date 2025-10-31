/******************************************************************************
 *
 * Module: ICU (Input Capture Unit)
 *
 * File Name: icu.c
 *
 * Description: Source file for the AVR ICU driver
 *              Provides functions for input capture operations using Timer1
 *              Used for measuring pulse width, frequency, and timing events
 *              Supports edge detection and interrupt-based capture
 *
 * Author: Hassan Ahmed
 * Date: 28/9/2025
 *
 *******************************************************************************/

#include "icu.h"
#include "common_macros.h" /* To use the macros like SET_BIT */
#include <avr/io.h> /* To use ICU/Timer1 Registers */
#include <avr/interrupt.h> /* For ICU ISR */



/* Global pointer to store the application callback function address */
static volatile void (*g_callBackPtr)(void) = NULL_PTR;


/*
 * Description: Input Capture Interrupt Service Routine
 * Triggered when a capture event occurs on ICP1 pin (PD6)
 * Calls the registered callback function if available
 * Automatically clears the interrupt flag
 */
ISR(TIMER1_CAPT_vect)
{
	if(g_callBackPtr != NULL_PTR)
	{
		/* Call the Call Back function in the application after the edge is detected */
		(*g_callBackPtr)(); /* another method to call the function using pointer to function g_callBackPtr(); */
	}
}

/*
 * Description: Initialize the Input Capture Unit with specified configuration
 * Parameters: Config_Ptr - Pointer to ICU configuration structure containing:
 *             - clock: Timer1 clock prescaler (F_CPU_1, F_CPU_8, etc.)
 *             - edge: Initial edge detection type (FALLING, RISING)
 *
 * Initialization Steps:
 * 1. Configure ICP1/PD6 as input pin
 * 2. Set Timer1 to Normal Mode with Force Output Compare
 * 3. Configure clock prescaler and edge detection type
 * 4. Reset Timer1 and Input Capture Register
 * 5. Enable Input Capture Interrupt
 *
 * Note: Timer1 operates in Normal Mode (free-running) for ICU operations
 */
void ICU_init(const ICU_ConfigType * Config_Ptr)
{
	/* Configure ICP1/PD6 as i/p pin */
	DDRD &= ~(1<<PD6);

	/* Timer1 always operates in Normal Mode */
	TCCR1A = (1<<FOC1A) | (1<<FOC1B);

	/*
	 * insert the required clock value in the first three bits
	 * of TCCR1B Register
	 */
	TCCR1B = (TCCR1B & 0xF8) | (Config_Ptr->clock);
	/*
     * insert the required edge type in ICES1 bit in TCCR1B Register
	 */
	TCCR1B = (TCCR1B & 0xBF) | ((Config_Ptr->edge)<<6);

	/* Initial Value for Timer1 */
	TCNT1 = 0;

	/* Initial Value for the input capture register */
	ICR1 = 0;

	/* Enable the Input Capture interrupt to generate an interrupt when edge is detected  */
	TIMSK |= (1<<TICIE1);
}

/*
 * Description: Set the callback function for input capture events
 * Parameters: a_ptr - Pointer to the callback function in the application
 * The callback function is called whenever an input capture interrupt occurs
 * Application should handle the captured value in the callback function
 */
void ICU_setCallBack(void(*a_ptr)(void))
{
	/* Save the address of the Call back function in a global variable */
	g_callBackPtr = a_ptr;
}

/*
 * Description: Change the edge detection type during runtime
 * Parameters: a_edgeType - New edge detection type (FALLING, RISING)
 * Modifies ICES1 bit in TCCR1B register to change capture edge
 * Useful for measuring both high and low pulse widths
 */
void ICU_setEdgeDetectionType(const ICU_EdgeType a_edgeType)
{
	/*
	 * insert the required edge type in ICES1 bit in TCCR1B Register
	 */
	TCCR1B = (TCCR1B & 0xBF) | (a_edgeType<<6);
}

/*
 * Description: Read the captured timer value from Input Capture Register
 * Returns: 16-bit value from ICR1 register representing timer count at capture
 * The value represents the timer count when the specified edge was detected
 * Can be used to calculate pulse width or time between edges
 */
uint16 ICU_getInputCaptureValue(void)
{
	return ICR1;
}

/*
 * Description: Reset Timer1 counter to zero
 * Clears TCNT1 register to start counting from zero
 * Useful for starting new measurement cycles
 */
void ICU_clearTimerValue(void)
{
	TCNT1 = 0;
}

/*
 * Description: Deinitialize the ICU and disable all functionality
 * Stops Timer1, clears all registers, and disables interrupts
 * Resets the callback function pointer to NULL
 * Should be called when ICU operations are no longer needed
 */
void ICU_deInit(void)
{
	/* Clear All Timer1/ICU Registers */
	TCCR1A = 0;
	TCCR1B = 0;
	TCNT1 = 0;
	ICR1 = 0;

	/* Disable the Input Capture interrupt */
	TIMSK &= ~(1<<TICIE1);

	/* Reset the global pointer value */
	g_callBackPtr = NULL_PTR;
}
