/******************************************************************************
 *
 * Module: LCD
 *
 * File Name: lcd.h
 *
 * Description: Header file for the LCD driver
 *              Contains configurations and function prototypes for HD44780 LCD
 *              Supports both 4-bit and 8-bit data modes with 16x2 display
 *
 * Author: Hassan Ahmed
 * Date: 18/9/2025
 *
 *******************************************************************************/

#ifndef LCD_H_
#define LCD_H_

#include "std_types.h"

/* LCD Data bits mode configuration - 4-bit or 8-bit mode */
#define LCD_DATA_BITS_MODE 8

#if((LCD_DATA_BITS_MODE != 4) && (LCD_DATA_BITS_MODE != 8))

#error "Number of Data bits should be equal to 4 or 8"

#endif

/* LCD Control Pins */
#define LCD_RS_PORT_ID                 PORTC_ID
#define LCD_RS_PIN_ID                  PIN4_ID

#define LCD_E_PORT_ID                  PORTC_ID
#define LCD_E_PIN_ID                   PIN5_ID

/* LCD Data Port */
#define LCD_DATA_PORT_ID               PORTA_ID

#if (LCD_DATA_BITS_MODE == 4)
/* 4-bit mode data pins (upper 4 bits of data bus) */
#define LCD_DB4_PIN_ID                 PIN3_ID
#define LCD_DB5_PIN_ID                 PIN4_ID
#define LCD_DB6_PIN_ID                 PIN5_ID
#define LCD_DB7_PIN_ID                 PIN6_ID

#endif

/* LCD Commands */

/* Clear display */
#define LCD_CLEAR_COMMAND                    0x01
/* Return cursor to home */
#define LCD_GO_TO_HOME                       0x02
/* 2 lines, 5x8 font, 8-bit */
#define LCD_TWO_LINES_EIGHT_BITS_MODE        0x38
/* 2 lines, 5x8 font, 4-bit */
#define LCD_TWO_LINES_FOUR_BITS_MODE         0x28
 /* 4-bit mode initialization 1 */
#define LCD_TWO_LINES_FOUR_BITS_MODE_INIT1   0x33
/* 4-bit mode initialization 2 */
#define LCD_TWO_LINES_FOUR_BITS_MODE_INIT2   0x32
/* Display ON, cursor OFF */
#define LCD_CURSOR_OFF                       0x0C
/* Display ON, cursor ON */
#define LCD_CURSOR_ON                        0x0E
/* Set DDRAM address command */
#define LCD_SET_CURSOR_LOCATION              0x80



/* Initialize LCD with specified data mode and clear display */
void LCD_init(void);

/* Send command to LCD (clear, cursor move, etc.) */
void LCD_sendCommand(uint8 command);

/* Display single character at current cursor position */
void LCD_displayCharacter(uint8 data);

/* Display null-terminated string at current cursor position */
void LCD_displayString(const char *Str);

/* Move cursor to specified row (0-3) and column (0-15) */
void LCD_moveCursor(uint8 row,uint8 col);

/* Display string at specified row and column position */
void LCD_displayStringRowColumn(uint8 row,uint8 col,const char *Str);

/* Convert integer to string and display on LCD */
void LCD_intgerToString(int data);

/* Clear entire LCD display and return cursor to home */
void LCD_clearScreen(void);

#endif /* LCD_H_ */
