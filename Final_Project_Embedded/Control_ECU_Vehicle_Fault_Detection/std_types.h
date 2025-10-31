/******************************************************************************
 *
 * Module: Common - Platform Types Abstraction
 *
 * File Name: std_types.h
 *
 * Description: Standard types definitions for AVR microcontroller
 *              Provides platform-independent type definitions for embedded systems
 *              Ensures consistent data type sizes across different compilers
 *
 * Author: Hassan Ahmed
 * Date: 11/9/2025
 *
 *******************************************************************************/

#ifndef STD_TYPES_H_
#define STD_TYPES_H_

/* Boolean data type definition */
typedef unsigned char boolean;

/* Boolean values for true/false logic */
#ifndef FALSE
#define FALSE       (0u)
#endif
#ifndef TRUE
#define TRUE        (1u)
#endif
/* Alternative logic level definitions */
#define LOGIC_HIGH        (1u)
#define LOGIC_LOW         (0u)
/* Null pointer definition for pointer safety */
#define NULL_PTR    ((void*)0)


/* 8-bit unsigned integer (0 to 255) */
typedef unsigned char         uint8;
/* 8-bit signed integer (-128 to +127) */
typedef signed char           sint8;
/* 16-bit unsigned integer (0 to 65,535) */
typedef unsigned short        uint16;
/* 16-bit signed integer (-32,768 to +32,767) */
typedef signed short          sint16;
/* 32-bit unsigned integer (0 to 4,294,967,295) */
typedef unsigned long         uint32;
/* 32-bit signed integer (-2,147,483,648 to +2,147,483,647) */
typedef signed long           sint32;
/* 64-bit unsigned integer (0 to 18,446,744,073,709,551,615) */
typedef unsigned long long    uint64;
/* 64-bit signed integer (-9,223,372,036,854,775,808 to +9,223,372,036,854,775,807) */
typedef signed long long      sint64;
/* 32-bit single precision floating point (IEEE 754) */
typedef float                 float32;
/* 64-bit double precision floating point (IEEE 754) */
typedef double                float64;

#endif /* STD_TYPE_H_ */
