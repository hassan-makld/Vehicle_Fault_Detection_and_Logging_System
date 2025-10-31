/******************************************************************************
 *
 * Module: UART
 *
 * File Name: uart.c
 *
 * Description: Source file for the UART AVR driver
 *              Provides functions for serial communication using UART protocol
 *              Supports configurable baud rate, data bits, parity, and stop bits
 *              Uses polling method for data transmission and reception
 * Author: Hassan Ahmed
 * Date: 22/10/2025
 *
 *******************************************************************************/

#include "uart.h"
#include "avr/io.h"
#include "common_macros.h"

/*
 * Description: Initialize the UART module with specified configuration
 * Parameters: Config_Ptr - Pointer to UART configuration structure containing:
 *             - bit_data: Number of data bits (FIVE_BIT, SIX_BIT, etc.)
 *             - parity: Parity mode (DISABLED, EVEN_PARITY, ODD_PARITY)
 *             - stop_bit: Number of stop bits (ONE_BIT, TWO_BIT)
 *             - baud_rate: Communication speed (BAUD_RATE_9600, etc.)
 *
 */


void UART_init(const UART_ConfigType * Config_Ptr)
{
	uint16 ubrr_value = 0;

	UCSRA = (1<<U2X);


	UCSRB = (1<<RXEN) | (1<<TXEN);
	/* Configure UCSRC (Control and Status Register C) with URSEL=1:
	   URSEL must be 1 when writing to UCSRC register

	   Bit-by-bit configuration:
	   - USBS bit: Stop bit selection (0=1 stop bit, 1=2 stop bits)
	   - UPM1:0 bits: Parity mode (00=disabled, 10=even, 11=odd)
	   - UCSZ1:0 bits: Data bit size (11=8-bit for EIGHT_BIT mode)

	   The complex bit manipulation converts enum values to register bits:
	   Example for EIGHT_BIT (value 3):
	   - (3 & 0x01) = 1 → UCSZ0 = 1
	   - ((3 & 0x02) >> 1) = 1 → UCSZ1 = 1
	   Result: UCSZ1:0 = 11 (8-bit mode) */
	UCSRC = (1<<URSEL) \
			| ((Config_Ptr->stop_bit & 0x01) <<USBS) \
			| ( ( (Config_Ptr->parity & 0x02) >> 1) <<UPM1) \
			| ( (Config_Ptr->parity & 0x01) <<UPM0) \
			| ( (Config_Ptr->bit_data & 0x01) <<UCSZ0) \
			| ( ( (Config_Ptr->bit_data & 0x02) >> 1) <<UCSZ1);

	/* Calculate UBRR (USART Baud Rate Register) value:
	   Formula with U2X=1: UBRR = (F_CPU / (baud_rate × 8)) - 1*/
	ubrr_value = (uint16)(((F_CPU / (Config_Ptr->baud_rate * 8UL))) - 1);

	UBRRH = ubrr_value>>8;
	UBRRL = ubrr_value;
}

/*
 * Description: Receive a single byte through UART
 * Returns: 8-bit data received from UART
 *
 * Operation:
 * 1. Wait until RXC flag is set (data received in buffer)
 * 2. Read data from UDR register (automatically clears RXC)
 * 3. Return received data
 *
 * Uses polling method - function blocks until data is received
 */
void UART_sendByte(const uint8 data)
{
	/*
	 * UDRE flag is set when the Tx buffer (UDR) is empty and ready for
	 * transmitting a new byte so wait until this flag is set to one
	 */
	while(BIT_IS_CLEAR(UCSRA,UDRE)){}

	/*
	 * Put the required data in the UDR register and it also clear the UDRE flag as
	 * the UDR register is not empty now
	 */
	UDR = data;

}

/*
 * Description: Receive a single byte through UART
 * Returns: 8-bit data received from UART
 *
 * Operation:
 * 1. Wait until RXC flag is set (data received in buffer)
 * 2. Read data from UDR register (automatically clears RXC)
 * 3. Return received data
 *
 * Uses polling method - function blocks until data is received
 */
uint8 UART_receiveByte(void)
{
	/* RXC flag is set when the UART receive data so wait until this flag is set to one */
	while(BIT_IS_CLEAR(UCSRA,RXC)){}

	/*
	 * Read the received data from the Rx buffer (UDR)
	 * The RXC flag will be cleared after read the data
	 */
    return UDR;
}

/*
 * Description: Send a null-terminated string through UART
 * Parameters: Str - Pointer to the string to be transmitted
 *
 * Operation:
 * Iterates through the string and sends each character using UART_sendByte()
 * Stops when null terminator ('\0') is encountered
 *
 * Note: String must be null-terminated. Maximum length depends on application.
 */
void UART_sendString(const uint8 *Str)
{
	uint8 i = 0;

	/* Send the whole string */
	while(Str[i] != '\0')
	{
		UART_sendByte(Str[i]);
		i++;
	}
}

/*
 * Description: Receive a string through UART until '#' delimiter
 * Parameters: Str - Pointer to buffer where received string will be stored
 *
 * Operation:
 * 1. Receive characters one by one using UART_receiveByte()
 * 2. Store characters in buffer until '#' delimiter is received
 * 3. Replace '#' with null terminator ('\0')
 *
 * Note: Buffer must be large enough to hold the expected string plus null terminator
 * The '#' character is used as end-of-string marker and is not stored
 */
void UART_receiveString(uint8 *Str)
{
	uint8 i = 0;

	/* Receive the first byte */
	Str[i] = UART_receiveByte();

	/* Receive the whole string until the '#' */
	while(Str[i] != '#')
	{
		i++;
		Str[i] = UART_receiveByte();
	}

	Str[i] = '\0';
}


/*
 * Description: Check if data is available in UART receive buffer
 * Returns: TRUE if data is available, FALSE if buffer is empty
 *
 * Operation:
 * Checks RXC (Receive Complete) flag in UCSRA register
 * Non-blocking function - returns immediately
 *
 * Useful for applications that cannot afford to block on UART_receiveByte()
 */

uint8 UART_dataAvailable(void)
{
	return (BIT_IS_SET(UCSRA, RXC));
}
