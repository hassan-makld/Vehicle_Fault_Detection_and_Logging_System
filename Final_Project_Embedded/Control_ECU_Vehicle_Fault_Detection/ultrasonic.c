/******************************************************************************
 *
 * Module: Ultrasonic Sensor
 *
 * File Name: ultrasonic.c
 *
 * Description: Source file for HC-SR04 Ultrasonic Sensor driver
 *              Provides functions for distance measurement using ultrasonic waves
 *              Uses Input Capture Unit (ICU) for precise time measurement
 *              Measures distance from 2cm to 400cm with 1cm resolution
 *
 * Author: Hassan Ahmed
 * Date: 04/10/2025
 *
 *******************************************************************************/
#include"ultrasonic.h"

ICU_ConfigType ICU_Configurations = {F_CPU_8,RAISING};
uint32 g_edgeCount = 0;
uint32 g_timeHigh = 0;
uint32 period = 0;
uint32 distance = 0;

/*
 * Description: Initialize the ultrasonic sensor and ICU
 * Configures trigger pin as output and ICU for echo pulse measurement
 * Enables global interrupts and sets up ICU callback function
 *
 * Initialization Steps:
 * 1. Enable global interrupts
 * 2. Initialize ICU with F_CPU/8 prescaler and rising edge detection
 * 3. Set callback function for edge processing
 * 4. Configure trigger pin as output
 */
void Ultrasonic_init(void)
{
	SREG |= (1<<7);
	ICU_init(&ICU_Configurations);
	ICU_setCallBack(Ultrasonic_edgeProcessing);
	GPIO_setupPinDirection(TRIG_PORT_PIN,TRIG_PIN, PIN_OUTPUT);
}

/*
 * Description: Send trigger pulse to ultrasonic sensor
 * Generates a 10μs HIGH pulse on trigger pin to start measurement
 *
 * Trigger Sequence:
 * 1. Set trigger pin HIGH
 * 2. Wait 10μs (minimum required by HC-SR04)
 * 3. Set trigger pin LOW
 *
 * This initiates ultrasonic burst and echo reception
 */
void Ultrasonic_Trigger(void)
{
	GPIO_writePin(TRIG_PORT_PIN,TRIG_PIN,LOGIC_HIGH);
	_delay_us(10);
	GPIO_writePin(TRIG_PORT_PIN,TRIG_PIN,LOGIC_LOW);
}

/*
 * Description: Measure and calculate distance using ultrasonic sensor
 * Returns: Distance in centimeters (2-400 cm)
 *
 * Measurement Process:
 * 1. Send trigger pulse
 * 2. Wait for both rising and falling edges (complete echo pulse)
 * 3. Calculate distance from pulse width
 * 4. Reset counters and ICU for next measurement
 *
 * Distance Calculation:
 * - Sound speed ≈ 340 m/s = 0.034 cm/μs
 * - Distance = (Time × Speed) / 2  (round trip)
 * - With F_CPU/8 prescaler on 8MHz: 1 timer tick = 1μs
 * - Formula: distance = timeHigh / 58.8 ≈ (timeHigh × 0.034) / 2
 *
 * Note: +1 correction compensates for measurement offset
 */
uint16 Ultrasonic_readDistance(void)
{
	uint16 distance = 0;
	Ultrasonic_Trigger();
	while (g_edgeCount < 2);
	period = g_timeHigh;
	//distance = (uint16)(period / 117.6); 16Mhz
	distance = (uint16)(period / 58.8);
	g_edgeCount = 0;
	ICU_clearTimerValue();
	ICU_setEdgeDetectionType(RAISING);
	return distance+1;

}

/*
 * Description: ICU callback function for echo pulse edge processing
 * Called automatically when rising or falling edge is detected on echo pin
 *
 * Edge Processing:
 * - First edge (rising): Reset timer, switch to falling edge detection
 * - Second edge (falling): Capture timer value, calculate pulse width
 *
 * This function handles the precise timing of the echo pulse duration
 */
void Ultrasonic_edgeProcessing(void)
{
	g_edgeCount++;
	if(g_edgeCount == 1)
	{

		ICU_clearTimerValue();
		ICU_setEdgeDetectionType(FALLING);
	}
	else if(g_edgeCount == 2)
	{

		g_timeHigh = ICU_getInputCaptureValue();
	}


}
