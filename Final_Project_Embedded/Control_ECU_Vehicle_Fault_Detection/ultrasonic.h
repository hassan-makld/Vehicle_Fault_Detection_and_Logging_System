/******************************************************************************
 *
 * Module: Ultrasonic Sensor
 *
 * File Name: ultrasonic.h
 *
 * Description: Header file for HC-SR04 Ultrasonic Sensor driver
 *              Contains pin definitions and function prototypes for distance measurement
 *              Uses ICU for precise echo pulse timing and GPIO for trigger control
 *
 * Author: Hassan Ahmed
 * Date: 04/10/2025
 *
 *******************************************************************************/

#ifndef ULTRASONIC_H_
#define ULTRASONIC_H_


#include <avr/io.h>
#include<util/delay.h>
#include"icu.h"
#include"gpio.h"

/* HC-SR04 Echo Pin Connection - Connected to ICU input (ICP1/PD6)
 * This pin receives the echo pulse from the ultrasonic sensor
 * Must be connected to Timer1 Input Capture Pin (PD6) for precise timing */
#define ECHO_PIN PIN6_ID
#define ECHO_PORT_PIN PORTD_ID

/* HC-SR04 Trigger Pin Connection - Connected to any GPIO pin
 * This pin sends the 10μs trigger pulse to start measurement
 * Can be connected to any available GPIO output pin */
#define TRIG_PIN PIN7_ID
#define TRIG_PORT_PIN PORTD_ID


/*
 * Description: Initialize ultrasonic sensor and ICU module
 * Configures trigger pin as output and sets up ICU for echo measurement
 * Must be called before any distance measurements
 */
void Ultrasonic_init(void);

/*
 * Description: Send trigger pulse to ultrasonic sensor
 * Generates a 10μs HIGH pulse on trigger pin to initiate measurement
 * This starts the ultrasonic burst and begins the echo timing process
 */
void Ultrasonic_Trigger(void);
/*
 * Description: Measure distance using ultrasonic sensor
 * Returns: Distance in centimeters (2cm to 400cm range)
 *
 * Measurement Process:
 * 1. Sends trigger pulse
 * 2. Measures echo pulse width using ICU
 * 3. Calculates distance based on sound speed
 * 4. Returns result in centimeters
 *
 * Note: This is a blocking function that waits for complete measurement
 */
uint16 Ultrasonic_readDistance(void);

/*
 * Description: ICU callback function for echo pulse processing
 * Handles rising and falling edge detection for echo pulse timing
 * This function is called automatically by ICU interrupts
 *
 * Warning: Do not call this function directly - it's for ICU interrupt use only
 */
void Ultrasonic_edgeProcessing(void);


#endif /* ULTRASONIC_H_ */
