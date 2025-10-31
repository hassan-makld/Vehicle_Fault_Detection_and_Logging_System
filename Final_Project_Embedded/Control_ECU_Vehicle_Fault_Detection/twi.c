/******************************************************************************
 *
 * Module: TWI (I2C)
 *
 * File Name: twi.c
 *
 * Description: Source file for the TWI (I2C) AVR driver
 *              Provides functions for Two-Wire Interface (I2C) communication
 *              Supports master mode operations: start, stop, read, write
 *              Compatible with I2C devices like EEPROM, sensors, and RTC
 *
 * Author: Hassan Ahmed
 * Date: 13/10/2025
 *
 *******************************************************************************/
 
#include "twi.h"
#include "common_macros.h"
#include <avr/io.h>
#include<util/delay.h>



/*
 * Description: Initialize the TWI (I2C) module with specified configuration
 * Parameters: Config_Ptr - Pointer to TWI configuration structure containing:
 *             - bit_rate: Desired SCL frequency in Kbps (100, 400, etc.)
 *             - address: 7-bit slave address (if this device acts as slave)
 *
 * Configuration Steps:
 * 1. Calculate and set TWBR for desired bit rate using formula:
 *    TWBR = ((F_CPU / bit_rate) - 16) / 2
 * 2. Clear prescaler bits (TWPS) in TWSR for maximum speed
 * 3. Set slave address in TWAR (if used in slave mode)
 * 4. Enable TWI module by setting TWEN bit
 *
 * Note: For 8MHz CPU and 400Kbps: TWBR = ((8,000,000 / 400,000) - 16) / 2 = 2
 */
void TWI_init(const TWI_ConfigType * Config_Ptr)
{
	TWBR = ( ( F_CPU / Config_Ptr->bit_rate ) - 16 ) / 2;
    /* F_CPU=8Mhz */
    /* TWBR = 0x02; */
	TWSR = 0x00;
    /* Two Wire Bus address my address if any master device want to call */
	TWAR = Config_Ptr->address;
    TWCR = (1<<TWEN); /* enable TWI */
}


/*
 * Description: Send START condition on TWI bus
 * Sets TWSTA bit to generate START condition and waits for completion
 *
 * TWI Sequence:
 * 1. Clear TWINT, set TWSTA and TWEN bits
 * 2. Hardware clears TWSTA and sets TWINT when START is sent
 * 3. Status should be 0x08 (START condition transmitted)
 *
 * Note: START condition must be sent before any data transmission
 */
void TWI_start(void)
{
    /* 
	 * Clear the TWINT flag before sending the start bit TWINT=1
	 * send the start bit by TWSTA=1
	 * Enable TWI Module TWEN=1 
	 */
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);
    
    /* Wait for TWINT flag set in TWCR Register (start bit is send successfully) */
    while(BIT_IS_CLEAR(TWCR,TWINT));
}



/*
 * Description: Send STOP condition on TWI bus
 * Sets TWSTO bit to generate STOP condition and releases the bus
 *
 * TWI Sequence:
 * 1. Clear TWINT, set TWSTO and TWEN bits
 * 2. Hardware clears TWSTO when STOP is completed
 * 3. No need to wait - STOP condition is automatic
 *
 * Note: STOP condition must be sent to end a transmission
 */
void TWI_stop(void)
{
    /* 
	 * Clear the TWINT flag before sending the stop bit TWINT=1
	 * send the stop bit by TWSTO=1
	 * Enable TWI Module TWEN=1 
	 */
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
}


/*
 * Description: Write a single byte to TWI bus
 * Parameters: data - 8-bit data to be transmitted
 *
 * TWI Sequence:
 * 1. Load data into TWDR register
 * 2. Clear TWINT and set TWEN to start transmission
 * 3. Wait for TWINT flag indicating transmission complete
 * 4. Status should be 0x18 (SLA+W transmitted, ACK received)
 *    or 0x28 (data transmitted, ACK received)
 */
void TWI_writeByte(uint8 data)
{
    /* Put data On TWI data Register */
    TWDR = data;
    /* 
	 * Clear the TWINT flag before sending the data TWINT=1
	 * Enable TWI Module TWEN=1 
	 */ 
    TWCR = (1 << TWINT) | (1 << TWEN);
    /* Wait for TWINT flag set in TWCR Register(data is send successfully) */
    while(BIT_IS_CLEAR(TWCR,TWINT));
}


/*
 * Description: Read a byte from TWI bus with ACK response
 * Returns: 8-bit data received from slave device
 *
 * TWI Sequence:
 * 1. Clear TWINT, set TWEN and TWEA (enable ACK)
 * 2. Wait for TWINT flag indicating data received
 * 3. Read data from TWDR register
 * 4. Status should be 0x40 (SLA+R transmitted, ACK received)
 *    or 0x50 (data received, ACK returned)
 *
 * Note: ACK tells slave to send more data (used for multi-byte reads)
 */
uint8 TWI_readByteWithACK(void)
{
	/* 
	 * Clear the TWINT flag before reading the data TWINT=1
	 * Enable sending ACK after reading or receiving data TWEA=1
	 * Enable TWI Module TWEN=1 
	 */ 
    TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWEA);
    /* Wait for TWINT flag set in TWCR Register (data received successfully) */
    while(BIT_IS_CLEAR(TWCR,TWINT));
    /* Read Data */
    return TWDR;
}


/*
 * Description: Read a byte from TWI bus with NACK response
 * Returns: 8-bit data received from slave device
 *
 * TWI Sequence:
 * 1. Clear TWINT and set TWEN (no TWEA = NACK)
 * 2. Wait for TWINT flag indicating data received
 * 3. Read data from TWDR register
 * 4. Status should be 0x58 (data received, NACK returned)
 *
 * Note: NACK tells slave to stop sending data (used for last byte in read)
 */
uint8 TWI_readByteWithNACK(void)
{
	/* 
	 * Clear the TWINT flag before reading the data TWINT=1
	 * Enable TWI Module TWEN=1 
	 */
    TWCR = (1 << TWINT) | (1 << TWEN);
    /* Wait for TWINT flag set in TWCR Register (data received successfully) */
    while(BIT_IS_CLEAR(TWCR,TWINT));
    /* Read Data */
    return TWDR;
}


/*
 * Description: Get the current status of TWI bus
 * Returns: 5-bit status code from TWSR register (masked with 0xF8)
 *
 * Status Code Examples:
 * 0x08: START condition transmitted
 * 0x18: SLA+W transmitted, ACK received
 * 0x28: Data transmitted, ACK received
 * 0x40: SLA+R transmitted, ACK received
 * 0x50: Data received, ACK returned
 * 0x58: Data received, NACK returned
 *
 * Used for error checking and protocol verification
 */
uint8 TWI_getStatus(void)
{
    uint8 status;
    /* masking to eliminate first 3 bits and get the last 5 bits (status bits) */
    status = TWSR & 0xF8;
    return status;
}
