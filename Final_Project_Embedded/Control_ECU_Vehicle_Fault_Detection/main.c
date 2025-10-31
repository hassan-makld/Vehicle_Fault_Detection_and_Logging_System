/******************************************************************************
 *
 * Module: Control ECU
 *
 * File Name: control_ecu.c
 *
 * Description: Source file for the Control ECU in vehicle monitoring system
 *              Handles sensors, motors, fault logging, and communication
 *              with HMI ECU. Manages temperature, distance, and window control
 *
 * Author: Hassan Ahmed
 * Date: 21/10/2025
 *
 *******************************************************************************/
#include "external_eeprom.h"
#include "twi.h"
#include "button.h"
#include"ultrasonic.h"
#include "uart.h"
#include<string.h>
#include"adc.h"
#include"lm35_sensor.h"
#include"common_macros.h"
#include"motor.h"


/*
 * Description: Send logged fault data from EEPROM to HMI ECU via UART
 * Transmits all stored fault codes with markers: 0xED=fault data, 0xAE=end
 * Reads from EEPROM starting at base_address up to eeprom_index
 */
void send_log(void);

/*
 * Description: Log fault code to external EEPROM for persistent storage
 * Fault codes: 0xEF=Distance too close, 0xDF=Temperature overheat
 * Automatically increments EEPROM address for each new fault
 */
void error_log(uint8 fault);

#define MC2_READY 0x10
#define CASE1_CODE 0xFD
#define CASE3_CODE 0xFA
#define CASE4_CODE 0xAF


uint8 temperature, distance,byte;
uint8 window1_flag = FALSE, window2_flag = FALSE;
boolean distance_flag = TRUE;
boolean temperature_flag = TRUE;
boolean reading_off = FALSE;
uint16 base_address = 0x0000;
uint16 eeprom_index = 0x0000;


/*
 * UART Communication Protocol Markers:
 * 0xAA - Temperature data marker
 * 0xBB - Distance data marker
 * 0xCC - Window1 status marker
 * 0xDD - Window2 status marker
 * 0xED - Fault data marker
 * 0xAE - End of transmission marker
 * 0xEF - Fault: Distance too close (<10cm)
 * 0xDF - Fault: Temperature overheat (>90°C)
 *
 * HMI Command Codes:
 * CASE1_CODE (0xFD) - Resume monitoring
 * CASE3_CODE (0xFA) - Request fault logs
 * CASE4_CODE (0xAF) - Stop monitoring
 */


/*
 * System Components:
 * - LM35 Temperature Sensor: Analog temperature reading
 * - HC-SR04 Ultrasonic Sensor: Distance measurement
 * - DC Motors: Window control (Motor1 and Motor2)
 * - Push Buttons: Manual window control (4 buttons total)
 * - External EEPROM: Fault code storage
 * - UART: Communication with HMI ECU
 */


/*
 * Fault Monitoring Logic:
 * - Distance fault: Triggered when distance < 10cm, cleared when >= 10cm
 * - Temperature fault: Triggered when temperature > 90°C, cleared when <= 90°C
 * - Prevents duplicate fault logging with distance_flag and temperature_flag
 */


/*
 * Motor Control:
 * - Motor1: Controlled by PORTB buttons (PIN6 and PIN7)
 * - Motor2: Controlled by PORTC buttons (PIN6 and PIN7)
 * - CW (Clockwise) and A_CW (Anti-Clockwise) for window open/close
 * - STOP when no button pressed
 * - Window flags updated only when monitoring is active
 */



/*
 * Description: Main control loop - continuously monitors sensors and controls system
 * Functions:
 * - Reads temperature from LM35 sensor
 * - Reads distance from ultrasonic sensor
 * - Controls window motors based on button inputs
 * - Monitors for fault conditions (distance < 10cm, temperature > 90°C)
 * - Communicates with HMI ECU via UART protocol
 * - Handles system commands from HMI (stop monitoring, send logs, resume)
 */
int main(void) {
	uint8 Str[20];
	Button_ConfigType button1_motor1 = { PORTB_ID, PIN6_ID, INTERNAL_PULLUP };
	Button_ConfigType button2_motor1 = { PORTB_ID, PIN7_ID, INTERNAL_PULLUP };
	Button_ConfigType button1_motor2 = { PORTC_ID, PIN6_ID, INTERNAL_PULLUP };
	Button_ConfigType button2_motor2 = { PORTC_ID, PIN7_ID, INTERNAL_PULLUP };
	TWI_ConfigType TWI_Configuration = { 0x01, 400000 };
	UART_ConfigType UART_Configurations = { EIGHT_BIT, DISABLED, ONE_BIT,BAUD_RATE_9600 };
	ADC_ConfigType ADC_Configuration = { REF_OFF, PRESCALER_64 };
	UART_init(&UART_Configurations);
	UART_sendByte(MC2_READY);
	UART_receiveString(Str);
	if (!strcmp((char*) Str, "Start Monitoring"))
	{
		TWI_init(&TWI_Configuration);
		DcMotor_Init();
		button_init(&button1_motor1);
		button_init(&button2_motor1);
		button_init(&button1_motor2);
		button_init(&button2_motor2);
		ADC_init(&ADC_Configuration);
		//_delay_ms(10);
		Ultrasonic_init();
	}
	while (1)
	{
		if(reading_off == FALSE)
		{
			temperature = LM35_getTemperature();
			distance = Ultrasonic_readDistance();
			_delay_ms(60); //ensures the previous echo is done before sending a new trigger.
			/*
			 The 60 ms delay ensures the HC-SR04 finishes its ultrasonic burst and echo detection before the next trigger.
			 */
		}
		UART_sendByte(0xAA);
		UART_sendByte(temperature);
		UART_sendByte(0xBB);
		UART_sendByte(distance);
		if (button_state(&button1_motor1))
		{
			DcMotor1_Rotate(CW, FULL_SPEED);
			if(reading_off == FALSE)
			{
				window1_flag = FALSE;
			}
		}
		else if (button_state(&button2_motor1))
		{
			DcMotor1_Rotate(A_CW, FULL_SPEED);
			if(reading_off == FALSE)
			{
				window1_flag = TRUE;
			}
		}
		else
		{
			DcMotor1_Rotate(STOP, FULL_SPEED);
		}
		UART_sendByte(0xCC);
		UART_sendByte(window1_flag);
		if (button_state(&button1_motor2))
		{
			DcMotor2_Rotate(CW, FULL_SPEED);
			if(reading_off == FALSE)
			{
				window2_flag = FALSE;
			}

		}
		else if (button_state(&button2_motor2))
		{
			DcMotor2_Rotate(A_CW, FULL_SPEED);
			if(reading_off == FALSE)
			{
				window2_flag = TRUE;
			}

		}
		else
		{
			DcMotor2_Rotate(STOP, FULL_SPEED);
		}
		UART_sendByte(0xDD);
		UART_sendByte(window2_flag);
		if(distance<10 && distance_flag == TRUE)
		{
			error_log(0xEF);
			distance_flag = FALSE;
		}
		if(distance>=10)
		{
			distance_flag = TRUE;
		}
		if(temperature>90 && temperature_flag == TRUE)
		{
			error_log(0xDF);
			temperature_flag = FALSE;
		}
		if(temperature<=90)
		{
			temperature_flag = TRUE;
		}
		if (UART_dataAvailable())
		{
			//UART_receiveString(Str);
			while(UART_receiveByte() != MC2_READY){}
				//temperature = 30;
			byte = UART_receiveByte();
			if(byte == CASE4_CODE)
			{
				reading_off = TRUE;
			}
			else if(byte == CASE3_CODE)
			{
				send_log();
			}
			else if(byte == CASE1_CODE)
			{
				reading_off = FALSE;
			}
		}

	}
}

void error_log(uint8 fault)
{
	static uint16 i = 0;
	EEPROM_writeByte(base_address + i, fault);
	_delay_ms(10);
	i++;
	eeprom_index = i;
}

void send_log(void)
{
	static uint16 x = 0;
	uint8 val = 0;
	//UART_sendString("RRRRRR#");
	UART_sendByte(MC2_READY);
	for ( ; x < eeprom_index; x++)
	{
		EEPROM_readByte(base_address + x, &val);
		UART_sendByte(0xED);
		//UART_sendByte(MC2_READY);
		UART_sendByte(val);
	}
	UART_sendByte(0xAE);
}

