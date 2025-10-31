/******************************************************************************
 *
 * Module: Button Driver
 *
 * File Name: buttons.c
 *
 * Description: Source file for button driver
 *              Provides functions to initialize buttons and read their state
 *              Supports internal pull-up, external pull-up, and external pull-down configurations
 *              Includes software debouncing for reliable button press detection
 *
 * Author: Hassan Ahmed
 * Date: 26/10/2025
 *
 *******************************************************************************/


#include "button.h"
#include<avr/io.h>
#include<util/delay.h>




/*
 * Description: Initialize a button with specified configuration
 * Parameters: Config_Ptr - Pointer to button configuration structure containing:
 *             - port_num: PORTx_ID where button is connected
 *             - pin_num: PINx_ID where button is connected
 *             - button_mode: Button circuit configuration (INTERNAL_PULLUP, EXTERNAL_PULLUP, EXTERNAL_PULLDOWN)
 *
 * For INTERNAL_PULLUP mode: Enables internal pull-up resistor by writing LOGIC_HIGH to pin
 * For other modes: Only sets pin direction as input
 */
void button_init(const Button_ConfigType * Config_Ptr)
{
	GPIO_setupPinDirection(Config_Ptr->port_num, Config_Ptr->pin_num, PIN_INPUT);
	if(Config_Ptr->button_mode == INTERNAL_PULLUP)
	{
		GPIO_writePin(Config_Ptr->port_num, Config_Ptr->pin_num, LOGIC_HIGH);
	}
}





/*
 * Description: Read the current state of a configured button
 * Parameters: Config_Ptr - Pointer to button configuration structure
 * Returns: LOGIC_HIGH if button is pressed, LOGIC_LOW if not pressed
 *
 * Implements software debouncing with 30ms delay between two consecutive reads
 *
 * Logic for different modes:
 * - PULLUP modes: Button pressed = LOGIC_LOW read (button connects pin to ground)
 * - PULLDOWN mode: Button pressed = LOGIC_HIGH read (button connects pin to VCC)
 *
 * Debouncing process:
 * 1. First read to detect potential button press
 * 2. 30ms delay to skip bouncing period
 * 3. Second read to confirm stable button state
 * 4. Return confirmed state only if both reads agree
 */
uint8 button_state(const Button_ConfigType * Config_Ptr)
{
	switch(Config_Ptr->button_mode)
	{
	case INTERNAL_PULLUP:
	case EXTERNAL_PULLUP:
		if(GPIO_readPin(Config_Ptr->port_num, Config_Ptr->pin_num) == LOGIC_LOW) // check if the push button is pressed or not
			{
				_delay_ms(30);
				if(GPIO_readPin(Config_Ptr->port_num, Config_Ptr->pin_num) == LOGIC_LOW) //second check due to switch de-bouncing
				{
						return LOGIC_HIGH;
				}
			}
			else
			{
				return LOGIC_LOW;
			}
		break;
	case EXTERNAL_PULLDOWN:
		if(GPIO_readPin(Config_Ptr->port_num, Config_Ptr->pin_num) == LOGIC_HIGH) // check if the push button is pressed or not
			{
				_delay_ms(30);
				if(GPIO_readPin(Config_Ptr->port_num, Config_Ptr->pin_num) == LOGIC_HIGH) //second check due to switch de-bouncing
				{
						return LOGIC_HIGH;
				}
			}
			else
			{
				return LOGIC_LOW;
			}
		break;
	default:
		return LOGIC_LOW;
		break;
	}
	return LOGIC_LOW;
}
