/******************************************************************************
 *
 * Module: GPIO
 *
 * File Name: gpio.h
 *
 * Description: Header file for the AVR GPIO driver
 *              Contains type definitions, constants, and function prototypes
 *              for General Purpose Input/Output operations
 *              Supports all AVR ports (PORTA, PORTB, PORTC, PORTD) and pins
 *
 *
 * Author: Hassan Ahmed
 * Date: 10/9/2025
 *
 *******************************************************************************/

#ifndef GPIO_H_
#define GPIO_H_

#include "std_types.h"

/* Number of available ports in the microcontroller */
#define NUM_OF_PORTS           4

/* Number of pins per port (standard 8-bit ports) */
#define NUM_OF_PINS_PER_PORT   8

#define PORTA_ID               0
#define PORTB_ID               1
#define PORTC_ID               2
#define PORTD_ID               3

#define PIN0_ID                0
#define PIN1_ID                1
#define PIN2_ID                2
#define PIN3_ID                3
#define PIN4_ID                4
#define PIN5_ID                5
#define PIN6_ID                6
#define PIN7_ID                7

/*
 * Description: Enum for pin direction configuration
 * Values:
 * PIN_INPUT  - Configure pin as input
 * PIN_OUTPUT - Configure pin as output
 */
typedef enum
{
	PIN_INPUT,PIN_OUTPUT
}GPIO_PinDirectionType;



/*
 * Description: Enum for port direction configuration
 * Values:
 * PORT_INPUT  - Configure all port pins as inputs (0x00)
 * PORT_OUTPUT - Configure all port pins as outputs (0xFF)
 * Note: Other values can be used for mixed configurations
 */
typedef enum
{
	PORT_INPUT,PORT_OUTPUT=0xFF
}GPIO_PortDirectionType;





/*
 * Description: Set the direction of a specific pin (input/output)
 * Includes input validation - invalid port/pin numbers are silently ignored
 */
void GPIO_setupPinDirection(uint8 port_num, uint8 pin_num, GPIO_PinDirectionType direction);


/*
 * Description: Write a value (HIGH/LOW) to a specific pin
 * For input pins: Controls internal pull-up resistor
 * For output pins: Sets output value
 * Includes input validation - invalid port/pin numbers are silently ignored
 */
void GPIO_writePin(uint8 port_num, uint8 pin_num, uint8 value);

/*
 * Description: Read the current value from a specific pin
 * Returns: Logic value (HIGH/LOW) read from the pin
 * Returns LOGIC_LOW for invalid port/pin numbers
 */
uint8 GPIO_readPin(uint8 port_num, uint8 pin_num);

/*
 * Description: Set the direction of all pins in a port simultaneously
 * PORT_INPUT: All pins as inputs (0x00)
 * PORT_OUTPUT: All pins as outputs (0xFF)
 * Includes input validation - invalid port numbers are silently ignored
 */
void GPIO_setupPortDirection(uint8 port_num, GPIO_PortDirectionType direction);

/*
 * Description: Write a value to all pins of a port
 * For output pins: Sets output values
 * For input pins: Controls internal pull-up resistors
 * Includes input validation - invalid port numbers are silently ignored
 */
void GPIO_writePort(uint8 port_num, uint8 value);


/*
 * Description: Read the current value from all pins of a port
 * Returns: 8-bit value representing the state of all port pins
 * Returns 0x00 for invalid port numbers
 */
uint8 GPIO_readPort(uint8 port_num);

#endif /* GPIO_H_ */
