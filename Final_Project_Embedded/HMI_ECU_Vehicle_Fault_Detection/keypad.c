/******************************************************************************
 *
 * Module: KEYPAD
 *
 * File Name: keypad.c
 *
 * Description: Source file for the Keypad driver
 *              Implements matrix keypad scanning using row activation method
 *              Supports both 4x3 and 4x4 keypads with configurable mappings
 *
 * Author: Hassan Ahmed
 * Date: 18/9/2025
 *
 *******************************************************************************/
#include "keypad.h"
#include "gpio.h"
#include <util/delay.h>




#if (KEYPAD_NUM_COLS == 3)
/*
 * Description: Map physical key position to functional value for 4x3 keypad
 * Parameters: button_number - Physical position index (1-12)
 * Returns: Mapped character or numeric value
 * 4x3 Layout:
 *   1   2   3
 *   4   5   6
 *   7   8   9
 *   *   0   #
 */
static uint8 KEYPAD_4x3_adjustKeyNumber(uint8 button_number);
#elif (KEYPAD_NUM_COLS == 4)
/*
 * Description: Map physical key position to functional value for 4x4 keypad
 * Parameters: button_number - Physical position index (1-16)
 * Returns: Mapped character or numeric value
 * 4x4 Layout:
 *   7   8   9   %
 *   4   5   6   *
 *   1   2   3   -
 *   C   0   =   +
 */
static uint8 KEYPAD_4x4_adjustKeyNumber(uint8 button_number);
#endif


/*
 * Description: Scan keypad matrix to detect pressed key
 * Returns: ASCII character or numeric value of pressed key
 *
 * Scanning Method (Row Activation):
 * 1. Configure all rows as inputs with pull-up, columns as inputs
 * 2. For each row:
 *    a. Set current row as output and drive it LOW
 *    b. Scan all columns for LOW input (button pressed)
 *    c. If button found, calculate position and map to value
 *    d. Restore row as input
 * 3. Repeat continuously until key press detected
 *
 * Electrical Configuration:
 * - Rows: Outputs (active LOW when scanning)
 * - Columns: Inputs with pull-up resistors
 * - Button pressed = LOGIC_LOW (connects row to column)
 *
 * Note: Includes 10ms delay to reduce CPU load in simulation
 */
uint8 KEYPAD_getPressedKey(void)
{
	uint8 col,row;
	GPIO_setupPinDirection(KEYPAD_ROW_PORT_ID, KEYPAD_FIRST_ROW_PIN_ID, PIN_INPUT);
	GPIO_setupPinDirection(KEYPAD_ROW_PORT_ID, KEYPAD_FIRST_ROW_PIN_ID+1, PIN_INPUT);
	GPIO_setupPinDirection(KEYPAD_ROW_PORT_ID, KEYPAD_FIRST_ROW_PIN_ID+2, PIN_INPUT);
	GPIO_setupPinDirection(KEYPAD_ROW_PORT_ID, KEYPAD_FIRST_ROW_PIN_ID+3, PIN_INPUT);

	GPIO_setupPinDirection(KEYPAD_COL_PORT_ID, KEYPAD_FIRST_COL_PIN_ID, PIN_INPUT);
	GPIO_setupPinDirection(KEYPAD_COL_PORT_ID, KEYPAD_FIRST_COL_PIN_ID+1, PIN_INPUT);
	GPIO_setupPinDirection(KEYPAD_COL_PORT_ID, KEYPAD_FIRST_COL_PIN_ID+2, PIN_INPUT);
#if(KEYPAD_NUM_COLS == 4)
	GPIO_setupPinDirection(KEYPAD_COL_PORT_ID, KEYPAD_FIRST_COL_PIN_ID+3, PIN_INPUT);
#endif
	while(1)
	{
		for(row=0 ; row<KEYPAD_NUM_ROWS ; row++) /* loop for rows */
		{
			/* 
			 * Each time setup the direction for all keypad port as input pins,
			 * except this row will be output pin
			 */
			GPIO_setupPinDirection(KEYPAD_ROW_PORT_ID,KEYPAD_FIRST_ROW_PIN_ID+row,PIN_OUTPUT);

			/* Set/Clear the row output pin */
			GPIO_writePin(KEYPAD_ROW_PORT_ID, KEYPAD_FIRST_ROW_PIN_ID+row, KEYPAD_BUTTON_PRESSED);

			for(col=0 ; col<KEYPAD_NUM_COLS ; col++) /* loop for columns */
			{
				/* Check if the switch is pressed in this column */
				if(GPIO_readPin(KEYPAD_COL_PORT_ID,KEYPAD_FIRST_COL_PIN_ID+col) == KEYPAD_BUTTON_PRESSED)
				{
					#if (KEYPAD_NUM_COLS == 3)
						return KEYPAD_4x3_adjustKeyNumber((row*KEYPAD_NUM_COLS)+col+1);
					#elif (KEYPAD_NUM_COLS == 4)
						return KEYPAD_4x4_adjustKeyNumber((row*KEYPAD_NUM_COLS)+col+1);
					#endif
				}
			}
			GPIO_setupPinDirection(KEYPAD_ROW_PORT_ID,KEYPAD_FIRST_ROW_PIN_ID+row,PIN_INPUT);
			_delay_ms(10); /* Add small delay to fix CPU load issue in proteus */
		}
	}	
}

#if (KEYPAD_NUM_COLS == 3)
/*
 * Description: Convert physical position to functional value for 4x3 keypad
 * Implements standard telephone keypad layout with *, 0, # keys
 */
static uint8 KEYPAD_4x3_adjustKeyNumber(uint8 button_number)
{
	uint8 keypad_button = 0;
	switch(button_number)
	{
		case 10: keypad_button = '*';
				 break;
		case 11: keypad_button = 0;
				 break;
		case 12: keypad_button = '#';
				 break;
		default: keypad_button = button_number;
				break;
	}
	return keypad_button;
} 

#elif (KEYPAD_NUM_COLS == 4)

/*
 * Description: Convert physical position to functional value for 4x4 keypad
 * Implements extended calculator layout with arithmetic operators
 * Includes Enter (13), equals (=), plus (+), minus (-), etc.
 */
static uint8 KEYPAD_4x4_adjustKeyNumber(uint8 button_number)
{
	uint8 keypad_button = 0;
	switch(button_number)
	{
		case 1: keypad_button = 7;
				break;
		case 2: keypad_button = 8;
				break;
		case 3: keypad_button = 9;
				break;
		case 4: keypad_button = '%';
				break;
		case 5: keypad_button = 4;
				break;
		case 6: keypad_button = 5;
				break;
		case 7: keypad_button = 6;
				break;
		case 8: keypad_button = '*';
				break;
		case 9: keypad_button = 1;
				break;
		case 10: keypad_button = 2;
				break;
		case 11: keypad_button = 3;
				break;
		case 12: keypad_button = '-';
				break;
		case 13: keypad_button = 13;
				break;
		case 14: keypad_button = 0;
				break;
		case 15: keypad_button = '=';
				break;
		case 16: keypad_button = '+';
				break;
		default: keypad_button = button_number;
				break;
	}
	return keypad_button;
} 

#endif
