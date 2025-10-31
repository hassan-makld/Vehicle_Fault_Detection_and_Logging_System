/******************************************************************************
 *
 * Module: ADC
 *
 * File Name: adc.h
 *
 * Description: Header file for the ATmega16 ADC driver
 *              Contains type definitions, configurations, and function prototypes
 *              for Analog-to-Digital Converter operations
 *
 * Author: Hassan Ahmed
 * Date: 1/10/2025
 *
 *******************************************************************************/

#ifndef ADC_H_
#define ADC_H_

#include "std_types.h"



/* Maximum digital value from ADC (10-bit resolution) */
#define ADC_MAXIMUM_VALUE    1023

/* Reference voltage value for ADC calculations (in volts) */
#define ADC_REF_VOLT_VALUE   5



/*
 * Description: Enum for ADC reference voltage selection
 * Values:
 * REF_OFF     - AREF, Internal Vref turned off
 * REF_AVCC    - AVCC with external capacitor at AREF pin
 * REF_RESERVED- Reserved configuration
 * REF_INTERNAL- Internal 2.56V Voltage Reference
 */
typedef enum{
	REF_OFF,REF_AVCC,REF_RESERVED,REF_INTERNAL
}ADC_ReferenceVolatge;


/*
 * Description: Enum for ADC prescaler selection
 * Determines ADC clock frequency relative to CPU frequency
 * Values range from PRESCALER_2 to PRESCALER_128
 * Note: ADC must operate between 50-200kHz for maximum resolution
 */
typedef enum{
	PRESCALER_2=1,PRESCALER_4,PRESCALER_8,PRESCALER_16,PRESCALER_32,PRESCALER_64,PRESCALER_128
}ADC_Prescaler;


/*
 * Description: Structure for ADC configuration parameters
 * Members:
 * ref_volt  - Reference voltage source selection
 * prescaler - Clock prescaler value for ADC conversion speed
 */
typedef struct{
	ADC_ReferenceVolatge ref_volt;
    ADC_Prescaler prescaler;
}ADC_ConfigType;



/*
 * Description: Initialize the ADC module with specified configuration
 * Parameters: Config_Ptr - Pointer to ADC configuration structure
 * Configures reference voltage, prescaler, and enables ADC module
 * Initializes to channel 0 by default
 */
void ADC_init(const ADC_ConfigType * Config_Ptr);

/*
 * Description: Read analog data from specified ADC channel and convert to digital
 * Parameters: channel_num - Analog channel number (0-7) to read from
 * Returns: 10-bit digital value (0-1023) representing analog input voltage
 * Uses polling method - function blocks until conversion completes
 */
uint16 ADC_readChannel(uint8 channel_num);

#endif /* ADC_H_ */
