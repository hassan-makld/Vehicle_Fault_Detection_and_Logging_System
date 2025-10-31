/******************************************************************************
 *
 * Module: ADC
 *
 * File Name: adc.c
 *
 * Description: Source file for the ATmega16 ADC driver
 *              Provides functions to initialize ADC and read analog channels
 *              Supports configurable reference voltage and prescaler settings
 *
 * Author: Hassan Ahmed
 * Date: 1/10/2025
 *
 *******************************************************************************/

#include "avr/io.h"
#include "adc.h"
#include "common_macros.h"


/*
 * Description: Initialize the ADC module with specified configuration
 * Parameters: Config_Ptr - Pointer to ADC configuration structure containing:
 *             - ref_volt: Reference voltage selection (REF_OFF, REF_AVCC, REF_INTERNAL)
 *             - prescaler: Clock prescaler value (PRESCALER_2 to PRESCALER_128)
 *
 * ADMUX Register Configuration:
 * REFS1:0 - Reference voltage selection bits
 * ADLAR   - ADC Left Adjust Result (0 for right adjustment)
 * MUX4:0  - Analog channel selection bits (initialized to channel 0)
 *
 * ADCSRA Register Configuration:
 * ADEN    - ADC Enable bit (set to 1)
 * ADIE    - ADC Interrupt Enable (disabled)
 * ADATE   - ADC Auto Trigger Enable (disabled)
 * ADPS2:0 - ADC Prescaler Selection bits
 */
void ADC_init(const ADC_ConfigType * Config_Ptr)
{

	ADMUX = ((Config_Ptr->ref_volt & 0x01)<<REFS0) | (( (Config_Ptr->ref_volt & 0x02) >>1)<<REFS1);

	ADCSRA = (1<<ADEN) \
			| ((Config_Ptr->prescaler & 0x01)<<ADPS0) \
			| (((Config_Ptr->prescaler & 0x02)>>1)<<ADPS1) \
			| (((Config_Ptr->prescaler & 0x04)>>2)<<ADPS2);
}



/*
 * Description: Read analog value from specified ADC channel and convert to digital
 * Parameters: channel_num - Analog channel number (0-7) to read from
 * Returns: 10-bit digital value (0-1023) representing analog input voltage
 *
 * Process:
 * 1. Mask channel number to ensure it's within valid range (0-7)
 * 2. Clear previous channel selection in ADMUX register
 * 3. Set new channel in ADMUX register
 * 4. Start conversion by setting ADSC bit
 * 5. Wait for conversion complete by polling ADIF flag
 * 6. Clear ADIF flag by writing 1 to it
 * 7. Return ADC data register value
 *
 * Note: Uses polling method, function blocks until conversion completes
 */
uint16 ADC_readChannel(uint8 channel_num)
{
	channel_num &= 0x07; /* Input channel from 0 --> 7 */
	ADMUX &= 0xE0; /* Clear first 5 bits before set the required channel */
	ADMUX = ADMUX | channel_num; /* Choose the correct channel */
	SET_BIT(ADCSRA,ADSC);
	while(BIT_IS_CLEAR(ADCSRA,ADIF)); /* Wait for conversion to complete */
	SET_BIT(ADCSRA,ADIF);
	return ADC; /* Read the digital value */
}
