/******************************************************************************
 *
 * Module: TWI (I2C)
 *
 * File Name: twi.h
 *
 * Description: Header file for the TWI (I2C) AVR driver
 *              Contains definitions, status codes, and function prototypes
 *              for Two-Wire Interface (I2C) communication protocol
 *
 *
 * Author: Hassan Ahmed
 * Date: 13/10/2025
 *
 *******************************************************************************/

#ifndef TWI_H_
#define TWI_H_

#include "std_types.h"

/* I2C Status Codes in the TWSR Register (masked with 0xF8) */

/* Master Transmitter/Receiver Status Codes */

/* START condition has been transmitted */
#define TWI_START         0x08
/* Repeated START condition has been transmitted */
#define TWI_REP_START     0x10
/* SLA+W transmitted, ACK received from slave */
#define TWI_MT_SLA_W_ACK  0x18
/* SLA+R transmitted, ACK received from slave */
#define TWI_MT_SLA_R_ACK  0x40
/* Data byte transmitted, ACK received from slave */
#define TWI_MT_DATA_ACK   0x28
/* Data byte received, ACK returned to slave */
#define TWI_MR_DATA_ACK   0x50
/* Data byte received, NACK returned to slave */
#define TWI_MR_DATA_NACK  0x58


/* Type definition for 7-bit TWI slave address (0-127) */
typedef uint8 TWI_AddressType;

/* Type definition for TWI bit rate in Kbps (typically 100 or 400) */
typedef uint32 TWI_BaudRateType;


/*
 * Description: Structure for TWI configuration parameters
 * Members:
 * address  - 7-bit slave address for this device (if used as slave)
 * bit_rate - SCL clock frequency in Kbps (standard: 100, fast: 400)
 */
typedef struct{
	TWI_AddressType address;
	TWI_BaudRateType bit_rate;
}TWI_ConfigType;


/* Initialize TWI module with specified address and bit rate */
void TWI_init(const TWI_ConfigType * Config_Ptr);
/* Generate START condition on TWI bus */
void TWI_start(void);
/* Generate STOP condition on TWI bus */
void TWI_stop(void);
/* Write a single byte to TWI bus */
void TWI_writeByte(uint8 data);
/* Read a byte from TWI bus and send ACK (for continued reading) */
uint8 TWI_readByteWithACK(void);
/* Read a byte from TWI bus and send NACK (for final byte) */
uint8 TWI_readByteWithNACK(void);
/* Get current TWI status (5-bit status code from TWSR) */
uint8 TWI_getStatus(void);


#endif /* TWI_H_ */
