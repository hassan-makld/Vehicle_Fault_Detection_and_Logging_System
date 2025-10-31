/******************************************************************************
 *
 * Module: Common - Macros
 *
 * File Name: Common_Macros.h
 *
 * Description: Commonly used Macros for bit manipulation and register operations
 *              Provides efficient and readable ways to manipulate individual bits
 *              and perform common microcontroller register operations
 *
 * Author: Hassan Ahmed
 * Date: 23/9/2025
 *
 *******************************************************************************/

#ifndef COMMON_MACROS
#define COMMON_MACROS

/* Set a specific bit in any register to 1 */
#define SET_BIT(REG,BIT) (REG|=(1<<BIT))

/* Clear a specific bit in any register to 0 */
#define CLEAR_BIT(REG,BIT) (REG&=(~(1<<BIT)))

/* Toggle a specific bit in any register (1->0 or 0->1) */
#define TOGGLE_BIT(REG,BIT) (REG^=(1<<BIT))


/*******************************************************************************
 *                          Bit Rotation Macros                                *
 *******************************************************************************/

/* Rotate register value right by specified number of bits (8-bit registers) */

#define ROR(REG,num) ( REG= (REG>>num) | (REG<<(8-num)) )

/* Rotate register value left by specified number of bits (8-bit registers) */
#define ROL(REG,num) ( REG= (REG<<num) | (REG>>(8-num)) )


/*******************************************************************************
 *                          Bit Checking Macros                                *
 *******************************************************************************/

/* Check if a specific bit is set (1) in any register - returns non-zero if set */
#define BIT_IS_SET(REG,BIT) ( REG & (1<<BIT) )

/* Check if a specific bit is cleared (0) in any register - returns non-zero if clear */
#define BIT_IS_CLEAR(REG,BIT) ( !(REG & (1<<BIT)) )


/* Get the value of a specific bit (returns 0 or 1) */
#define GET_BIT(REG,BIT) ( ( REG & (1<<BIT) ) >> BIT )

#endif
