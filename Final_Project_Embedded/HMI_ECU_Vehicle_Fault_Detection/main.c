/******************************************************************************
 *
 * Module: HMI (Human Machine Interface) ECU
 *
 * File Name: hmi_ecu.c
 *
 * Description: Source file for the HMI ECU in vehicle monitoring system
 *              Handles user interface, LCD display, keypad input, and
 *              communication with control ECU
 *
 * Author: Hassan Ahmed
 * Date: 20/10/2025
 *
 *******************************************************************************/

#include "uart.h"
#include"timer.h"
#include "lcd.h"
#include "keypad.h"
#include <util/delay.h>
#include <avr/io.h>

#define MC2_READY 0x10
#define CASE1_CODE 0xFD
#define CASE3_CODE 0xFA
#define CASE4_CODE 0xAF
#define TIMER_INITIAL_VALUE        0
#define TIMER_COMP_VALUE           39061



/*
 * Description: Main display screen showing the main menu options
 * Options: 1.Start Operation, 2.Show Values, 3.Get Faults, 4.Stop Monitor
 */
void main_display_screen(void);
/*
 * Description: Display warming up screen during system initialization
 * Shows "Op Started!" and "Monitor Active." for 5 seconds
 */
void warming_up_screen(void);
/*
 * Description: Display real-time monitoring values on LCD
 * Shows: Temperature, Distance, Window1 status, Window2 status
 * Updates continuously for 5 seconds
 */
void show_values_screen(void);
/*
 * Description: Prompt user to display values again or return to main menu
 * Message: "Display again? Press2 = YES Other = Menu"
 */
void show_again_screen(void);
/*
 * Description: Display logged fault codes from EEPROM
 * Shows faults in pages (2 faults per screen) with 2-second intervals
 * Fault codes: P001:TooClose (0xEF), P002:Overheat (0xDF)
 */
void show_log_screen(void);
/*
 * Description: Timer callback function for 5-second timing
 * Called by timer interrupt, counts 2 edges to make 5 seconds total
 */
void five_seconds(void);
/*
 * Description: Receive and display real-time values from control ECU
 * Uses UART protocol with markers:
 * 0xAA=Temperature, 0xBB=Distance, 0xCC=Window1, 0xDD=Window2
 * Displays for 5 seconds then returns to menu
 */
void show_real_values(void);
/*
 * Description: Receive fault log data from control ECU via UART
 * Stores fault codes in array: 0xEF=TooClose, 0xDF=Overheat
 * Uses markers: 0xED=fault data, 0xAE=end of transmission
 */
void receive_log(void);
/*
 * Description: Display monitoring stopped confirmation screen
 * Shows "Monitor Stopped!!" and "Return to Main Menu" for 3 seconds
 */
void stop_monitoring(void);

/*no need for this function*/
void no_values(void);


volatile boolean timer_flag = TRUE, window1_flag, window2_flag;
boolean start_flag = TRUE;
boolean reset_flag = TRUE;
uint8 temperature,distance;
uint8 T_edgecount = 0;
uint8 eeprom_index = 0x00;
uint8 arr_epp[100] = {0}; /*don't put many or it will consume the SRAM*/
volatile uint8 marker;
Timer_ConfigType Timer_Configurations = {TIMER_INITIAL_VALUE,TIMER_COMP_VALUE,TIMER1,F_CPU_1024,COMPARE};

int main(void)
{
	uint8 key;
	SREG |= (1<<7);
	UART_ConfigType UART_Configurations = {EIGHT_BIT,DISABLED,ONE_BIT,BAUD_RATE_9600};
	Timer_setCallBack(five_seconds,TIMER1);
	UART_init(&UART_Configurations);
	LCD_init();

	while(UART_receiveByte() != MC2_READY){}

    while(1)
    {
    	main_display_screen();
    	key = KEYPAD_getPressedKey();
    	switch(key)
    	{
    	case 1:
    		if(start_flag)
    		{
        		UART_sendString("Start Monitoring#");
        		warming_up_screen();
        		LCD_clearScreen();
        		start_flag = FALSE;
    		}
    		else
    		{
            	UART_sendByte(MC2_READY);
            	UART_sendByte(CASE1_CODE);
        		warming_up_screen();
        		LCD_clearScreen();
        		reset_flag = TRUE;
    		}
    		break;
    	case 2:
        	show_real_values();
        	LCD_clearScreen();
        	while(1)
        	{
        		show_again_screen();
        		if(KEYPAD_getPressedKey() == 2)
        		{
        			LCD_clearScreen();
        			show_real_values();
        		}
        		else
        		{
        			LCD_clearScreen();
        			break;
        		}
        	}

    		break;
    	case 3:
        	//UART_sendString("RRRRRR#");
        	UART_sendByte(MC2_READY);
        	UART_sendByte(CASE3_CODE);
        	receive_log();
        	show_log_screen();
        	LCD_clearScreen();
        	while(1)
        	{
        		show_again_screen();
        		if(KEYPAD_getPressedKey() == 2)
        		{
        			LCD_clearScreen();
        			show_log_screen();
        			LCD_clearScreen();
        		}
        		else
        		{
        			break;
        		}
        	}
        	LCD_clearScreen();

    		break;
    	case 4:
    		reset_flag = FALSE;
    		UART_sendByte(MC2_READY);
    		UART_sendByte(CASE4_CODE);
    		stop_monitoring();
    		LCD_clearScreen();
			break;
    	default:
    		break;
    	}
    }
}


void five_seconds(void)
{

	T_edgecount++;
	if(T_edgecount>=2)
	{
		T_edgecount = 0;
		timer_flag = FALSE;
		Timer_deInit(TIMER1);
	}
}


void show_values_screen(void)
{
	LCD_moveCursor(0,0);
	LCD_displayString("Temp:");
	LCD_moveCursor(0,6);
	LCD_intgerToString(temperature);
	LCD_displayCharacter(' ');
	LCD_moveCursor(0,9);
	LCD_displayString("C");
	LCD_moveCursor(1,0);
	LCD_displayString("Distance:");
	LCD_moveCursor(1,10);
	LCD_intgerToString(distance);
	LCD_displayCharacter(' ');
	LCD_moveCursor(1,13);
	LCD_displayString("cm");
	if(window1_flag)
	{

		LCD_moveCursor(2,0);
		LCD_displayString("Win1:");
		LCD_moveCursor(2,5);
		LCD_displayString("ON");
		LCD_displayCharacter(' ');
	}
	else
	{
		LCD_moveCursor(2,0);
		LCD_displayString("Win1:");
		LCD_moveCursor(2,5);
		LCD_displayString("OFF");
		LCD_displayCharacter(' ');
	}
	if(window2_flag)
	{
		LCD_moveCursor(3,0);
		LCD_displayString("Win2:");
		LCD_moveCursor(3,6);
		LCD_displayString("ON");
		LCD_displayCharacter(' ');
	}
	else
	{
		LCD_moveCursor(3,0);
		LCD_displayString("Win2:");
		LCD_moveCursor(3,6);
		LCD_displayString("OFF");
		LCD_displayCharacter(' ');
	}

}

void warming_up_screen(void)
{
	LCD_clearScreen();
	Timer_init(&Timer_Configurations);
	while(timer_flag)
	{
	LCD_moveCursor(0,0);
	LCD_displayString("Op Started!");
	LCD_moveCursor(1,0);
	LCD_displayString("Monitor Active.");
	}
	timer_flag = TRUE;
}


void main_display_screen(void)
{
	LCD_moveCursor(0,0);
	LCD_displayString("1.Start Op");
	LCD_moveCursor(1,0);
	LCD_displayString("2.Show Values");
	LCD_moveCursor(2,0);
	LCD_displayString("3.Get Faults");
	LCD_moveCursor(3,0);
	LCD_displayString("4.Stop Monitor");
}

void show_again_screen(void)
{
	LCD_moveCursor(0,0);
	LCD_displayString("Display again?");
	LCD_moveCursor(1,0);
	LCD_displayString("Press2 = YES");
	LCD_moveCursor(2,0);
	LCD_displayString("Other = Menu");
}
void show_real_values(void)
{
	Timer_init(&Timer_Configurations);
	LCD_clearScreen();
	while(timer_flag)
	{
		marker = UART_receiveByte();
	    if(marker == 0xAA) {
	        temperature = UART_receiveByte();
	    }
	    else if(marker == 0xBB) {
	        distance = UART_receiveByte();
	    }
	    else if(marker == 0xCC)
	    {
	        window1_flag = UART_receiveByte();
	        //show_values_screen();
	    }
	    else if(marker == 0xDD)
	    {
	    	window2_flag = UART_receiveByte();
	    	show_values_screen();
	    }
	}
	timer_flag = TRUE;
	LCD_clearScreen();
}

void receive_log(void)
{
	static uint8 i = 0;
	uint8 received;
	while(UART_receiveByte() != MC2_READY){}
	received = UART_receiveByte();
	while(received != 0xAE)
	{
		if(received == 0xED)
		{
			//while(UART_receiveByte() != MC2_READY){}
			received = UART_receiveByte();
			arr_epp[i] = received;
			i++;
		}
		received = UART_receiveByte();
	}
	eeprom_index = i;
}

void show_log_screen(void)
{
	uint8 page;
	uint8 fault_index1, fault_index2;
	Timer_init(&Timer_Configurations);
	if(eeprom_index % 2 == 0)
	{
		page = eeprom_index / 2;
	}
	else
	{
		page = (uint8)(eeprom_index / 2) + 1;
	}
	if(eeprom_index == 0)
	{
		LCD_clearScreen();
		LCD_moveCursor(0,0);
		LCD_displayString("LOGGED FAULTS");
        LCD_moveCursor(3, 0);
        LCD_displayString("--End of List--");
	}
	while(timer_flag)
	{
	for(int j=0;j<page;j++)
	{
		LCD_clearScreen();
		LCD_moveCursor(0,0);
		LCD_displayString("LOGGED FAULTS");
		fault_index1 = j*2;
		fault_index2 = j*2+1;
		if(fault_index1 < eeprom_index && arr_epp[fault_index1] == 0xEF)
		{
			LCD_moveCursor(1,0);
			LCD_displayString("P001:TooClose");
		}
		else if(fault_index1 < eeprom_index && arr_epp[fault_index1] == 0xDF)
		{
			LCD_moveCursor(1,0);
			LCD_displayString("P002:Overheat");
		}
		else
		{
			LCD_moveCursor(1,0);
			LCD_displayString(" ");
		}

		if(fault_index2 < eeprom_index && arr_epp[fault_index2] == 0xEF)
		{
			LCD_moveCursor(2,0);
			LCD_displayString("P001:TooClose");
		}
		else if(fault_index2 < eeprom_index && arr_epp[fault_index2] == 0xDF)
		{
			LCD_moveCursor(2,0);
			LCD_displayString("P002:Overheat");
		}
		else
		{
			LCD_moveCursor(2,0);
			LCD_displayString(" ");
		}


        if (j==page-1)
        {
            LCD_moveCursor(3, 0);
            LCD_displayString("--End of List--");
        }

		_delay_ms(2000);
	}

	}
	timer_flag = TRUE;
}


void stop_monitoring(void)
{
	LCD_clearScreen();
	LCD_moveCursor(0,0);
	LCD_displayString("Monitor");
	LCD_moveCursor(1,0);
	LCD_displayString("Stopped!!");
	LCD_moveCursor(2,0);
	LCD_displayString("Return to");
	LCD_moveCursor(3,0);
	LCD_displayString("Main Menu");
	_delay_ms(3000);
}

void no_values(void)
{
	Timer_init(&Timer_Configurations);
	while(timer_flag)
	{
	LCD_moveCursor(0,0);
	LCD_displayString("Temp:");
	LCD_moveCursor(0,6);
	LCD_displayString("---");
	LCD_displayCharacter(' ');
	LCD_moveCursor(1,0);
	LCD_displayString("Distance:");
	LCD_moveCursor(1,10);
	LCD_displayString("---");
	LCD_moveCursor(2,0);
	LCD_displayString("Win1:");
	LCD_moveCursor(2,5);
	LCD_displayString("---");
	LCD_moveCursor(3,0);
	LCD_displayString("Win2:");
	LCD_moveCursor(3,6);
	LCD_displayString("---");
	}
	timer_flag = TRUE;
}
