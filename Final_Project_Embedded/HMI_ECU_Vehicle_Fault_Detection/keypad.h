/******************************************************************************
 *
 * Module: KEYPAD
 *
 * File Name: keypad.h
 *
 * Description: Header file for the Keypad driver
 *              Contains configurations and function prototypes for matrix keypad
 *              Supports both 4x3 and 4x4 keypad configurations
 *
 * Author: Hassan Ahmed
 * Date: 18/9/2025
 *
 *******************************************************************************/

#ifndef KEYPAD_H_
#define KEYPAD_H_

#include "std_types.h"

/* Keypad matrix dimensions */
#define KEYPAD_NUM_COLS                   4
#define KEYPAD_NUM_ROWS                   4

/* Keypad Row Port Configuration - Rows are outputs */
#define KEYPAD_ROW_PORT_ID                PORTB_ID
#define KEYPAD_FIRST_ROW_PIN_ID           PIN4_ID


/* Keypad Column Port Configuration - Columns are inputs */
#define KEYPAD_COL_PORT_ID                PORTC_ID
#define KEYPAD_FIRST_COL_PIN_ID           PIN0_ID

/* Keypad electrical configuration for button detection */
#define KEYPAD_BUTTON_PRESSED            LOGIC_LOW
#define KEYPAD_BUTTON_RELEASED           LOGIC_HIGH

/*
 * Description: Scan the keypad and return the pressed key
 * Returns: ASCII value of pressed key or numeric value for numbers
 * Uses row scanning method with internal pull-up resistors
 * Blocking function - waits until a key is pressed
 */
uint8 KEYPAD_getPressedKey(void);

#endif /* KEYPAD_H_ */
