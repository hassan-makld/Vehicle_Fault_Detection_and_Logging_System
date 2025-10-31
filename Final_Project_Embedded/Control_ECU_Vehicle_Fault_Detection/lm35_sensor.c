/******************************************************************************
 *
 * Module: LM35 Temperature Sensor
 *
 * File Name: lm35.c
 *
 * Description: Source file for LM35 Temperature Sensor driver
 *              Provides function to read and convert temperature from LM35 sensor
 *              Uses ADC to read analog voltage and converts to Celsius temperature
 *              LM35 characteristics: 10mV/°C, -55°C to +150°C range
 *
 * Author: Hassan Ahmed
 * Date: 28/09/2025
 *
 *******************************************************************************/


#include "lm35_sensor.h"
#include "adc.h"

/*
 * Description: Read and calculate temperature from LM35 sensor
 * Returns: Temperature in Celsius (0-150°C) as 8-bit value
 *
 * Process:
 * 1. Read ADC value from sensor channel (SENSOR_CHANNEL_ID)
 * 2. Convert ADC digital value to temperature using formula:
 *    Temperature = (ADC_Value × Max_Temperature × Reference_Voltage) /
 *                  (ADC_Max_Value × Sensor_Max_Voltage)
 *
 * Calculation Explanation:
 * - ADC_Value: Digital reading from ADC (0-1023)
 * - Max_Temperature: 150°C (sensor maximum range)
 * - Reference_Voltage: ADC reference voltage (2.56V or 5V depending on configuration)
 * - ADC_Max_Value: 1023 (10-bit ADC maximum)
 * - Sensor_Max_Voltage: 1.5V (LM35 output at 150°C = 150 × 10mV)
 *
 * The formula scales the ADC reading to the actual temperature based on the
 * LM35's 10mV per °C characteristic and the ADC reference voltage
 */
uint8 LM35_getTemperature(void)
{
	uint8 temp_value = 0;

	uint16 adc_value = 0;

	/* Read ADC channel where the temperature sensor is connected */
	adc_value = ADC_readChannel(SENSOR_CHANNEL_ID);

	/* Calculate the temperature from the ADC value*/
	temp_value = (uint8)(((uint32)adc_value*SENSOR_MAX_TEMPERATURE*ADC_REF_VOLT_VALUE)/(ADC_MAXIMUM_VALUE*SENSOR_MAX_VOLT_VALUE));

	return temp_value;


}

