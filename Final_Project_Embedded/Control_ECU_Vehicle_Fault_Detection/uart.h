/******************************************************************************
 *
 * Module: UART
 *
 * File Name: uart.h
 *
 * Description: Header file for the UART AVR driver
 *              Contains type definitions, configurations, and function prototypes
 *              for Universal Asynchronous Receiver/Transmitter communication
 *              Supports configurable baud rates, data bits, parity, and stop bits
 *
 * Author: Hassan Ahmed
 * Date: 22/10/2025
 *
 *******************************************************************************/

#ifndef UART_H_
#define UART_H_

#include "std_types.h"


/*
 * Description: Enum for UART data bits configuration
 * Determines the number of data bits in each frame
 * Values:
 * FIVE_BIT  - 5 data bits per frame
 * SIX_BIT   - 6 data bits per frame
 * SEVEN_BIT - 7 data bits per frame
 * EIGHT_BIT - 8 data bits per frame (most common)
 */
typedef enum
{
	FIVE_BIT,SIX_BIT,SEVEN_BIT,EIGHT_BIT
}UART_BitDataType;


/*
 * Description: Enum for UART parity configuration
 * Determines the parity bit type for error detection
 * Values:
 * DISABLED    - No parity bit (most common)
 * RESERVED    - Reserved configuration (not used)
 * EVEN_PARITY - Even parity: parity bit ensures even number of 1s
 * ODD_PARITY  - Odd parity: parity bit ensures odd number of 1s
 */
typedef enum
{
	DISABLED,RESERVED,EVEN_PARITY,ODD_PARITY
}UART_ParityType;



/*
 * Description: Enum for UART stop bits configuration
 * Determines the number of stop bits at end of each frame
 * Values:
 * ONE_BIT - 1 stop bit (most common)
 * TWO_BIT - 2 stop bits (increased reliability)
 */
typedef enum
{
	ONE_BIT,TWO_BIT
}UART_StopBitType;


/*
 * Description: Enum for UART baud rate configuration
 * Determines the communication speed in bits per second
 * Values:
 * BAUD_RATE_2400  - 2400 baud
 * BAUD_RATE_4800  - 4800 baud
 * BAUD_RATE_9600  - 9600 baud (most common)
 * BAUD_RATE_14400 - 14400 baud
 */
typedef enum
{
	BAUD_RATE_2400 = 2400,BAUD_RATE_4800 = 4800,BAUD_RATE_9600 = 9600,BAUD_RATE_14400 = 14400
}UART_BaudRateType;


/*
 * Description: Structure for UART configuration parameters
 * Members:
 * bit_data  - Number of data bits per frame (5-8 bits)
 * parity    - Parity bit configuration (disabled, even, odd)
 * stop_bit  - Number of stop bits (1 or 2)
 * baud_rate - Communication speed in baud (bits per second)
 */
typedef struct {
 UART_BitDataType bit_data;
 UART_ParityType parity;
 UART_StopBitType stop_bit;
 UART_BaudRateType baud_rate;
}UART_ConfigType;


/*
 * Description: Initialize the UART module with specified configuration
 * Configures frame format, enables UART, and sets baud rate
 * Uses double transmission speed (U2X) for accurate baud rates
 */
void UART_init(const UART_ConfigType * Config_Ptr);


/*
 * Description: Send a single byte through UART
 * Uses polling method - blocks until transmit buffer is ready
 */
void UART_sendByte(const uint8 data);

/*
 * Description: Receive a single byte through UART
 * Returns: 8-bit data received from UART
 * Uses polling method - blocks until data is received
 */
uint8 UART_receiveByte(void);

/*
 * Description: Send a null-terminated string through UART
 * Transmits each character until null terminator is encountered
 */
void UART_sendString(const uint8 *Str);

/*
 * Description: Receive a string until '#' delimiter
 * Stores received characters in buffer, replaces '#' with null terminator
 * Useful for packet-based communication with defined end markers
 */
void UART_receiveString(uint8 *Str);


/*
 * Description: Check if data is available in UART receive buffer
 * Returns: TRUE if data available, FALSE if buffer empty
 * Non-blocking function for checking receive status
 */
uint8 UART_dataAvailable(void);

#endif /* UART_H_ */
