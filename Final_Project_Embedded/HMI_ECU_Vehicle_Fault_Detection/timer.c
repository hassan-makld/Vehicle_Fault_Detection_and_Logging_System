/******************************************************************************
 *
 * Module: Timer
 *
 * File Name: timer.c
 *
 * Description: Source file for AVR Timer driver
 *              Implements initialization, control, and interrupt handling
 *              for Timer0 (8-bit), Timer1 (16-bit), and Timer2 (8-bit)
 *              Supports both overflow and compare match interrupt modes
 *
 * Author: Hassan Ahmed
 * Date: 18/10/2025
 *
 *******************************************************************************/

#include "common_macros.h"
#include"timer.h"
#include<avr/io.h>
#include <avr/interrupt.h>


/* Global pointers to store callback functions for each timer */
static volatile void (*g_timer0CallBackPtr)(void) = NULL_PTR;
static volatile void (*g_timer1CallBackPtr)(void) = NULL_PTR;
static volatile void (*g_timer2CallBackPtr)(void) = NULL_PTR;


/* Timer0 Overflow Interrupt Handler - Called when TCNT0 overflows from 0xFF to 0x00 */
ISR(TIMER0_OVF_vect)
{
	if(g_timer0CallBackPtr != NULL_PTR)
	{

		(*g_timer0CallBackPtr)();
	}
}
/* Timer0 Compare Match Interrupt Handler - Called when TCNT0 matches OCR0 */
ISR(TIMER0_COMP_vect)
{
	if(g_timer0CallBackPtr != NULL_PTR)
	{
		(*g_timer0CallBackPtr)();
	}
}
/* Timer1 Overflow Interrupt Handler - Called when TCNT1 overflows from 0xFFFF to 0x0000 */
ISR(TIMER1_OVF_vect)
{
	if(g_timer1CallBackPtr != NULL_PTR)
	{
		(*g_timer1CallBackPtr)();
	}
}
/* Timer1 Compare Match A Interrupt Handler - Called when TCNT1 matches OCR1A */
ISR(TIMER1_COMPA_vect)
{
	if(g_timer1CallBackPtr != NULL_PTR)
	{
		(*g_timer1CallBackPtr)();
	}
}
/* Timer2 Overflow Interrupt Handler - Called when TCNT2 overflows from 0xFF to 0x00 */
ISR(TIMER2_OVF_vect)
{
	if(g_timer2CallBackPtr != NULL_PTR)
	{
		(*g_timer2CallBackPtr)();
	}
}
/* Timer2 Compare Match Interrupt Handler - Called when TCNT2 matches OCR2 */
ISR(TIMER2_COMP_vect)
{
	if(g_timer2CallBackPtr != NULL_PTR)
	{
		(*g_timer2CallBackPtr)();
	}
}

/*
 * Description: Initialize and start timer with specified configuration
 * Parameters: Config_Ptr - Pointer to timer configuration structure
 *
 * Timer0 Configuration (8-bit):
 * - Normal mode for overflow, CTC mode for compare match
 * - Clock selection through CS02:CS00 bits
 * - Interrupt enabled based on selected mode
 *
 * Timer1 Configuration (16-bit):
 * - Normal mode for overflow, CTC mode using OCR1A for compare match
 * - Clock selection through CS12:CS10 bits
 * - Force Output Compare for non-PWM mode
 *
 * Timer2 Configuration (8-bit):
 * - Similar to Timer0 but with different prescaler options
 * - Supports asynchronous operation (not used here)
 *
 * All timers use polling/disable mode (no PWM generation)
 */
void Timer_init(const Timer_ConfigType * Config_Ptr)
{
	if(Config_Ptr->timer_ID==TIMER0)
	{
		TCCR0 = (1<<FOC0) | ( (Config_Ptr->timer_clock & 0x01) << CS00) \
						  | ( ( ((Config_Ptr->timer_clock)>>1) & 0x01) << CS01) \
						  | ( ( ((Config_Ptr->timer_clock)>>2) & 0x01) << CS02);

		TCNT0 = Config_Ptr->timer_InitialValue;

		if(Config_Ptr->timer_mode==OVER_FLOW)
		{
			SET_BIT(TIMSK,TOIE0);
		}
		else if(Config_Ptr->timer_mode==COMPARE)
		{
			SET_BIT(TCCR0,WGM01);
			SET_BIT(TIMSK,OCIE0);
			OCR0 = Config_Ptr->timer_compare_MatchValue;
		}
	}
	else if(Config_Ptr->timer_ID==TIMER1)
	{
		TCNT1 = Config_Ptr->timer_InitialValue;

		TCCR1B = ( (Config_Ptr->timer_clock & 0x01) << CS10) \
				| ( ( ((Config_Ptr->timer_clock)>>1) & 0x01) << CS11) \
				| ( ( ((Config_Ptr->timer_clock)>>2) & 0x01) << CS12);

		if(Config_Ptr->timer_mode==OVER_FLOW)
		{
			TCCR1A = 0;
			SET_BIT(TIMSK, TOIE1);
		}
		else if(Config_Ptr->timer_mode==COMPARE)
		{
			TCCR1A = (1<<FOC1A) | (1<<FOC1B);
			TCCR1B |=  (1<<WGM12);
			TIMSK |=  (1<<OCIE1A);
			OCR1A = Config_Ptr->timer_compare_MatchValue;
		}

	}
	else if(Config_Ptr->timer_ID==TIMER2)
	{
		TCNT2 = Config_Ptr->timer_InitialValue;

		switch(Config_Ptr->timer_clock)
		{
		case NO_CLOCK:
			TCCR2 = (1<<FOC2);
			break;
		case F_CPU_CLOCK:
			TCCR2 = (1<<FOC2) | (1<<CS20);
			break;
		case F_CPU_8:
			TCCR2 = (1<<FOC2) | (1<<CS21);
			break;
		case F_CPU_32:
			TCCR2 = (1<<FOC2) | (1<<CS21) | (1<<CS20);
			break;
		case F_CPU_64:
			TCCR2 = (1<<FOC2) | (1<<CS22);
			break;
		case F_CPU_128:
			TCCR2 = (1<<FOC2) | (1<<CS20) | (1<<CS22);
			break;
		case F_CPU_256:
			TCCR2 = (1<<FOC2) | (1<<CS21) | (1<<CS22);
			break;
		case F_CPU_1024:
			TCCR2 = (1<<FOC2) | (1<<CS20) | (1<<CS21) | (1<<CS22);
			break;
		}

		if(Config_Ptr->timer_mode==OVER_FLOW)
		{
			SET_BIT(TIMSK,TOIE2);
		}
		else if(Config_Ptr->timer_mode==COMPARE)
		{
			SET_BIT(TCCR2,WGM21);
			SET_BIT(TIMSK,OCIE2);
			OCR2 = Config_Ptr->timer_compare_MatchValue;
		}
	}
}

/*
 * Description: Stop and reset specified timer peripheral
 * Parameters: timer_type - Timer to deinitialize (TIMER0, TIMER1, TIMER2)
 *
 * Deinitialization Steps:
 * 1. Disable timer interrupts in TIMSK register
 * 2. Stop timer by clearing clock selection bits
 * 3. Reset timer counter (TCNTx) and compare registers (OCRxy)
 * 4. Clear control registers (TCCRx)
 *
 * This function completely stops the timer and resets all registers
 */
void Timer_deInit(Timer_ID_Type timer_type)
{
    switch(timer_type)
    {
    case TIMER0:
        CLEAR_BIT(TIMSK, TOIE0);
        TCCR0 = 0;
        TCNT0 = 0;
        OCR0 = 0;
        CLEAR_BIT(TIMSK, OCIE0);
        break;

    case TIMER1:
        CLEAR_BIT(TIMSK, TOIE1);
        TCCR1A = 0;
        TCCR1B = 0;
        TCNT1 = 0;
        OCR1A = 0;
        CLEAR_BIT(TIMSK, OCIE1A);
        break;

    case TIMER2:
        CLEAR_BIT(TIMSK, TOIE2);
        TCCR2 = 0;
        TCNT2 = 0;
        OCR2 = 0;
        CLEAR_BIT(TIMSK, OCIE2);
        break;
    }
}


/*
 * Description: Set callback function for timer interrupt
 * Parameters:
 *   a_ptr       - Pointer to callback function
 *   a_timer_ID  - Timer for which callback is set
 *
 * The callback function is called when the specified timer generates an interrupt
 * Application should handle timer events in the callback function
 * Callback is called from interrupt context - keep it short and efficient
 */
void Timer_setCallBack(void(*a_ptr)(void), Timer_ID_Type a_timer_ID )
{
	switch(a_timer_ID)
	{
	case TIMER0:
		g_timer0CallBackPtr = a_ptr;
		break;
	case TIMER1:
		g_timer1CallBackPtr = a_ptr;
		break;
	case TIMER2:
		g_timer2CallBackPtr = a_ptr;
		break;
	}

}
