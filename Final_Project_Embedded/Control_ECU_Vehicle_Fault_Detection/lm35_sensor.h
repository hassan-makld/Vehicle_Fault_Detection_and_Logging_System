/******************************************************************************
 *
 * Module: LM35 Temperature Sensor
 *
 * File Name: lm35_sensor.h
 *
 * Description: Header file for LM35 Temperature Sensor driver
 *              Contains definitions and function prototype for temperature reading
 *              Configures sensor parameters and ADC channel assignment
 *
 * Author: Hassan Ahmed
 * Date: 28/09/2025
 *
 *******************************************************************************/
#ifndef LM35_SENSOR_H_
#define LM35_SENSOR_H_

#include "std_types.h"



/* ADC channel connected to LM35 sensor output */
#define SENSOR_CHANNEL_ID         1
/* Maximum voltage output from LM35 at highest temperature (150°C × 10mV = 1.5V) */
#define SENSOR_MAX_VOLT_VALUE     1.5
/* Maximum temperature measurement range of LM35 sensor in Celsius */
#define SENSOR_MAX_TEMPERATURE    150



/*
 * Description: Read and calculate temperature from LM35 sensor
 * Returns: Temperature in Celsius as 8-bit value (0-150°C)
 * Uses ADC to read analog voltage and converts using sensor characteristics
 * LM35 output: 10mV per °C, 0V at 0°C, 1.5V at 150°C
 */
uint8 LM35_getTemperature(void);

#endif /* LM35_SENSOR_H_ */
