/******************************************************************************
 *
 * Module: Button Driver
 *
 * File Name: buttons.h
 *
 * Description: Header file for button driver
 *              Contains type definitions, configurations, and function prototypes
 *              for button initialization and state reading
 *
 * Author: Hassan Ahmed
 * Date: 26/10/2025
 *
 *******************************************************************************/



#ifndef BUTTON_H_
#define BUTTON_H_

#include"std_types.h"
#include"gpio.h"




/*
 * Description: Enum for button circuit configuration modes
 * Values:
 * INTERNAL_PULLUP  - Uses microcontroller's internal pull-up resistor
 * EXTERNAL_PULLUP  - Uses external pull-up resistor circuit
 * EXTERNAL_PULLDOWN- Uses external pull-down resistor circuit
 */

typedef enum{
	INTERNAL_PULLUP,EXTERNAL_PULLUP,EXTERNAL_PULLDOWN
}Button_Mode;



/*
 * Description: Structure for button configuration parameters
 * Members:
 * port_num    - Port where button is connected (PORTx_ID)
 * pin_num     - Pin where button is connected (PINx_ID)
 * button_mode - Electrical configuration of the button circuit
 */
typedef struct{
	uint8 port_num;
	uint8 pin_num;
	Button_Mode button_mode;
}Button_ConfigType;


/*
 * Description: Initialize a button with specified configuration
 * Sets pin direction as input and configures pull-up resistor if needed
 */
void button_init(const Button_ConfigType * Config_Ptr);


/*
 * Description: Read the current state of a configured button
 * Returns: LOGIC_HIGH if button is pressed, LOGIC_LOW if not pressed
 * Includes software debouncing for reliable press detection
 */
uint8 button_state(const Button_ConfigType * Config_Ptr);
#endif /* BUTTON_H_ */
