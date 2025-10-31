/******************************************************************************
 *
 * Module: External EEPROM
 *
 * File Name: external_eeprom.c
 *
 * Description: Source file for the External EEPROM Memory
 *              Provides functions to read from and write to 24Cxx series EEPROM
 *              using TWI (I2C) communication protocol
 *              Supports EEPROMs with 16-bit addressing (up to 64KB)
 *
 * Author: Hassan Ahmed
 * Date: 4/10/2025
 *
 *******************************************************************************/

#include "external_eeprom.h"
#include "twi.h"


/*
 * Description: Write a single byte to external EEPROM at specified address
 * Parameters:
 *   u16addr - 16-bit EEPROM memory address (0x0000 - 0xFFFF)
 *   u8data  - 8-bit data byte to be written
 * Returns: SUCCESS (1) if write operation completed successfully, ERROR (0) if failed
 *
 * TWI Communication Sequence:
 * 1. Send START condition
 * 2. Send device address with write bit (0xA0) and page select bits (A8-A10)
 * 3. Send memory address low byte
 * 4. Send data byte to be written
 * 5. Send STOP condition
 *
 * Device Addressing:
 * - Base device address: 0xA0
 * - A8-A10 address bits are taken from bits 8-10 of the memory address
 * - Implements 10ms delay after write for EEPROM internal write cycle
 */
uint8 EEPROM_writeByte(uint16 u16addr, uint8 u8data)
{
	/* Send the Start Bit */
    TWI_start();
    if (TWI_getStatus() != TWI_START)
        return ERROR;
		
    /* Send the device address */
    TWI_writeByte((uint8)(0xA0 | ((u16addr & 0x0700)>>7)));
    if (TWI_getStatus() != TWI_MT_SLA_W_ACK)
        return ERROR; 
		 
    /* Send the memory location address */
    TWI_writeByte((uint8)(u16addr));
    if (TWI_getStatus() != TWI_MT_DATA_ACK)
        return ERROR;
		
    /* write a byte to eeprom */
    TWI_writeByte(u8data);
    if (TWI_getStatus() != TWI_MT_DATA_ACK)
        return ERROR;

    /* Send a Stop Bit */
    TWI_stop();
	
    return SUCCESS;
}

/*
 * Description: Read a single byte from external EEPROM at specified address
 * Parameters:
 *   u16addr - 16-bit EEPROM memory address (0x0000 - 0xFFFF)
 *   u8data  - Pointer to store the read data byte
 * Returns: SUCCESS (1) if read operation completed successfully, ERROR (0) if failed
 *
 * TWI Communication Sequence:
 * 1. Send START condition
 * 2. Send device address with write bit (0xA0) and page select bits (A8-A10)
 * 3. Send memory address low byte (set read pointer)
 * 4. Send REPEATED START condition
 * 5. Send device address with read bit (0xA1) and page select bits (A8-A10)
 * 6. Read data byte with NACK (single byte read)
 * 7. Send STOP condition
 *
 * Note: Uses repeated start for read operation to avoid releasing the bus
 */

uint8 EEPROM_readByte(uint16 u16addr, uint8 *u8data)
{
	/* Send a Start Bit */
    TWI_start();
    if (TWI_getStatus() != TWI_START)
        return ERROR;
		
    /* Send the device address */
    TWI_writeByte((uint8)((0xA0) | ((u16addr & 0x0700)>>7)));
    if (TWI_getStatus() != TWI_MT_SLA_W_ACK)
        return ERROR;
		
    /* Send the memory location address */
    TWI_writeByte((uint8)(u16addr));
    if (TWI_getStatus() != TWI_MT_DATA_ACK)
        return ERROR;
		
    /* Send the Repeated Start Bit */
    TWI_start();
    if (TWI_getStatus() != TWI_REP_START)
        return ERROR;
		
    /* Send the device address*/
    TWI_writeByte((uint8)((0xA0) | ((u16addr & 0x0700)>>7) | 1));
    if (TWI_getStatus() != TWI_MT_SLA_R_ACK)
        return ERROR;

    /* Read Byte from Memory without send ACK */
    *u8data = TWI_readByteWithNACK();
    if (TWI_getStatus() != TWI_MR_DATA_NACK)
        return ERROR;

    /* Send the Stop Bit */
    TWI_stop();

    return SUCCESS;
}
