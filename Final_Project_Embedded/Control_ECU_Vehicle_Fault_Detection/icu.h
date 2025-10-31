/******************************************************************************
 *
 * Module: ICU (Input Capture Unit)
 *
 * File Name: icu.h
 *
 * Description: Header file for the AVR ICU driver
 *              Contains type definitions, configurations, and function prototypes
 *              for Input Capture Unit operations using Timer1
 *              Used for precise timing measurements and pulse analysis
 *
 * Author: Hassan Ahmed
 * Date: 28/9/2025
 *
 *******************************************************************************/

#ifndef ICU_H_
#define ICU_H_

#include "std_types.h"

/*
 * Description: Enum for ICU clock prescaler selection
 * Determines Timer1 counting speed relative to CPU frequency
 * Values:
 * NO_CLOCK    - Timer1 stopped
 * F_CPU_CLOCK - No prescaling (F_CPU)
 * F_CPU_8     - F_CPU/8
 * F_CPU_64    - F_CPU/64
 * F_CPU_256   - F_CPU/256
 * F_CPU_1024  - F_CPU/1024
 */
typedef enum
{
	NO_CLOCK,F_CPU_CLOCK,F_CPU_8,F_CPU_64,F_CPU_256,F_CPU_1024
}ICU_ClockType;



/*
 * Description: Enum for input capture edge detection type
 * Determines which edge triggers the capture event
 * Values:
 * FALLING - Capture on falling edge (high-to-low transition)
 * RAISING - Capture on rising edge (low-to-high transition)
 */
typedef enum
{
	FALLING,RAISING
}ICU_EdgeType;



/*
 * Description: Structure for ICU configuration parameters
 * Members:
 * clock - Timer1 clock prescaler selection
 * edge  - Edge detection type for input capture
 */
typedef struct
{
	ICU_ClockType clock;
	ICU_EdgeType edge;
}ICU_ConfigType;


/*
 * Description: Initialize the Input Capture Unit with specified configuration
 * Configures Timer1, edge detection, and enables input capture interrupt
 * Uses ICP1 pin (PD6) for input capture signal
 */
void ICU_init(const ICU_ConfigType * Config_Ptr);

/*
 * Description: Set the callback function for input capture events
 * The callback function is called when a capture interrupt occurs
 * Application can process the captured value in the callback
 */
void ICU_setCallBack(void(*a_ptr)(void));

/*
 * Description: Change the edge detection type during runtime
 * Allows dynamic switching between rising and falling edge detection
 * Useful for measuring complete pulse widths
 */
void ICU_setEdgeDetectionType(const ICU_EdgeType edgeType);

/*
 * Description: Read the captured timer value from Input Capture Register
 * Returns: 16-bit timer value captured when the edge was detected
 * Value represents the Timer1 count at the moment of capture
 */
uint16 ICU_getInputCaptureValue(void);

/*
 * Description: Reset Timer1 counter to zero
 * Clears TCNT1 register to start new timing measurements
 * Useful for frequency measurement or elapsed time calculations
 */
void ICU_clearTimerValue(void);

/*
 * Description: Deinitialize the ICU and disable all functionality
 * Stops Timer1, clears registers, disables interrupts, and resets callback
 * Should be called when ICU operations are complete
 */
void ICU_deInit(void);

#endif /* ICU_H_ */
