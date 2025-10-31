/******************************************************************************
 *
 * Module: Timer
 *
 * File Name: timer.h
 *
 * Description: Header file for AVR Timer driver
 *              Contains type definitions and function prototypes for Timer0, Timer1, and Timer2
 *              Supports overflow and compare match modes with configurable clock sources
 *
 * Author: Hassan Ahmed
 * Date: 18/10/2025
 *
 *******************************************************************************/

#ifndef TIMER_H_
#define TIMER_H_

#include "std_types.h"


/*
 * Description: Enum for timer peripheral selection
 * Values:
 * TIMER0 - 8-bit timer/counter
 * TIMER1 - 16-bit timer/counter
 * TIMER2 - 8-bit timer/counter with asynchronous operation
 */
typedef enum{
	TIMER0,TIMER1,TIMER2
}Timer_ID_Type;


/*
 * Description: Enum for timer clock prescaler selection
 * Determines timer counting speed relative to CPU frequency
 * Values:
 * NO_CLOCK    - Timer stopped
 * F_CPU_CLOCK - No prescaling (F_CPU)
 * F_CPU_8     - F_CPU/8
 * F_CPU_64    - F_CPU/64
 * F_CPU_256   - F_CPU/256
 * F_CPU_1024  - F_CPU/1024
 * F_CPU_32    - F_CPU/32 (Timer2 only)
 * F_CPU_128   - F_CPU/128 (Timer2 only)
 */
typedef enum{
	NO_CLOCK,F_CPU_CLOCK,F_CPU_8,F_CPU_64,F_CPU_256,F_CPU_1024,F_CPU_32,F_CPU_128
}Timer_ClockType;


/*
 * Description: Enum for timer operating mode
 * Values:
 * OVER_FLOW - Timer generates interrupt on overflow (0xFF/0xFFFF)
 * COMPARE   - Timer generates interrupt on compare match with OCRx
 */
typedef enum{
	OVER_FLOW,COMPARE
}Timer_ModeType;


/*
 * Description: Structure for timer configuration parameters
 * Members:
 * timer_InitialValue        - Starting value for timer counter (TCNTx)
 * timer_compare_MatchValue  - Compare match value for COMPARE mode (OCRxy)
 * timer_ID                  - Timer peripheral selection
 * timer_clock               - Clock prescaler selection
 * timer_mode                - Timer operating mode
 */
typedef struct
{
 uint16 timer_InitialValue;
 uint16 timer_compare_MatchValue;     /*it will be used in compare mode only*/
 Timer_ID_Type  timer_ID;
 Timer_ClockType timer_clock;
 Timer_ModeType  timer_mode;
}Timer_ConfigType;

/* Initialize timer with specified configuration and start counting */
void Timer_init(const Timer_ConfigType * Config_Ptr);
/* Stop and reset specified timer, disable interrupts */
void Timer_deInit(Timer_ID_Type timer_type);
/* Set callback function for timer interrupt */
void Timer_setCallBack(void(*a_ptr)(void), Timer_ID_Type a_timer_ID );


#endif /* TIMER_H_ */
