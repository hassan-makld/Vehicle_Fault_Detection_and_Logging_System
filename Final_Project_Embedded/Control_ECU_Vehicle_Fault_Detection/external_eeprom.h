/******************************************************************************
 *
 * Module: External EEPROM
 *
 * File Name: external_eeprom.h
 *
 * Description: Header file for the External EEPROM Memory
 *              Contains definitions and function prototypes for EEPROM operations
 *              Compatible with 24Cxx series EEPROM chips (24C01, 24C02, ..., 24C64)
 *
 * Author: Hassan Ahmed
 * Date: 4/10/2025
 *
 *******************************************************************************/


#ifndef EXTERNAL_EEPROM_H_
#define EXTERNAL_EEPROM_H_

#include "std_types.h"

#define ERROR 0
#define SUCCESS 1

/*
 * Description: Write a single byte to external EEPROM
 * Supports full 16-bit addressing range (0x0000 - 0xFFFF)
 * Includes error checking for each TWI communication step
 */
uint8 EEPROM_writeByte(uint16 u16addr,uint8 u8data);

/*
 * Description: Read a single byte from external EEPROM
 * Uses repeated start condition for efficient read operation
 * Returns data through pointer parameter with error checking
 */
uint8 EEPROM_readByte(uint16 u16addr,uint8 *u8data);
 
#endif /* EXTERNAL_EEPROM_H_ */
