/*
 * hmi.c
 *
 *  Created on: Oct 23, 2025
 *      Author: Yousef
 */


#include "keypad.h"
#include "lcd.h"
#include "timer.h"
#include "uart.h"
#include <avr/interrupt.h>
#include <avr/delay.h>

/* special code to start the sytem */
#define START_SYSTEM 					0xAF

/* special code to start sharing temperature */
#define REQUEST_DATA					0xBF

/* special code to sync uart before communication begins */
#define BEGIN_SYNC						0xCF

/* special code to start sharing faults */
#define REQUEST_FAULTS					0xDF

/* Number of DTC errors in the system */
#define NUMBER_OF_ERRORS				2

/* special code to indicate stop monitoring */
#define STOP_SYSTEM						0xEF

/* special code to know that uart bus is on idle and no data to be transmitted */
#define IDLE							0xFF

/* DTC for accident might happened */
#define P001 							0x01

/* DTC for engine high temperature */
#define P002 							0x02

typedef enum{
	CLOSED, OPEN
}WINDOW_STATE;

typedef enum{
	START, DATA, FAULTS, STOP
} currentOperation;

currentOperation systemStatus = STOP;

/* Flag to display legends once only in DATA mode*/
boolean dataLegendsTriggered = FALSE;
boolean faultLegendsTriggered = FALSE;

void timer_handler(void);
void display_menu(void);

uint8 g_ticks = 0;
boolean g_redisplayMenu = FALSE;

int main(){
	/* Initiate LCD */
	LCD_init();

	/* Initiate UART frame */
	UART_ConfigType UART_Configuration;
	UART_Configuration.baud_rate = 9600;
	UART_Configuration.bit_data = EIGHT_BIT;
	UART_Configuration.parity = PARITY_OFF;
	UART_Configuration.stop_bit = TWO_BIT;
	UART_init(&UART_Configuration);
	uint8 UART_tempReceived;
	uint8 UART_distReceived;
	uint8 UART_window1State;
	uint8 UART_window2State;
	uint8 UART_faultReceived;

	/* Initiate timer1 settings */
	Timer_setCallBack(&timer_handler, Timer1);
	Timer_ConfigType Timer_Configuration;
	Timer_Configuration.timer_id = Timer1;
	Timer_Configuration.timer_InitialValue = 0;
	Timer_Configuration.timer_clock = F_CPU_1024;
	Timer_Configuration.timer_CompareMatchValue = 39062 ; /*39062 To achieve an interrupt every 5sec */
	Timer_Configuration.timer_mode = Compare;
	Timer_init(&Timer_Configuration);


	/* Start the HMI system with menu display */
	display_menu();
	uint8 LCD_counter = 0;
	uint8 UART_counter = 0;

	while(1){
		if(g_redisplayMenu == TRUE)
		{
			display_menu();
		} else if(systemStatus == DATA)
		{
			if(dataLegendsTriggered == FALSE)
			{
				LCD_clearScreen();
				LCD_displayStringRowColumn(0, 0, "Temp:");
				LCD_displayStringRowColumn(1, 0, "Distance:");
				LCD_displayStringRowColumn(2, 0, "Window 1:");
				LCD_displayStringRowColumn(3, 0, "Window 2:");
				/* tirgger the flag to prevent previous info to be shown again */
				dataLegendsTriggered = TRUE;
			}

			/* Send command to Control ECU to fetch temperature */
			UART_sendByte(REQUEST_DATA);

			_delay_ms(20);


			/* Temperature received from Control ECU via UART */
			if(UART_receiveByte() == 'T')
			{
				/* if true save next received byte as temperature */
				UART_tempReceived = UART_receiveByte();

				/* Display Temperature */
				LCD_moveCursor(0, 6);
				if(UART_tempReceived>=100){
					LCD_intgerToString(UART_tempReceived);
					LCD_displayString(" C");
				} else if(UART_tempReceived >= 10){
					LCD_intgerToString(UART_tempReceived);
					/* clear the bit next to number */
					LCD_displayString(" C ");
				} else{
					LCD_intgerToString(UART_tempReceived);
					/* clear the bit next to number */
					LCD_displayString(" C  ");
				}


			}

			/* Distance received from Control ECU via UART */
			if(UART_receiveByte() == 'D')
			{
				/* if true save next received byte as distance */
				UART_distReceived = UART_receiveByte();

				/* Display distance */
				LCD_moveCursor(1, 10);
				if(UART_distReceived>=100){
					LCD_intgerToString(UART_distReceived);
					LCD_displayString(" cm");
				} else if(UART_distReceived >= 10){
					LCD_intgerToString(UART_distReceived);
					/* clear the bit next to number */
					LCD_displayString(" cm ");
				} else{
					LCD_intgerToString(UART_distReceived);
					/* clear the bit next to number */
					LCD_displayString(" cm  ");
				}
			}
			/* Window 1 state received from Control ECU via UART */
			if(UART_receiveByte() == '1')
				/* if true save next received byte as Window1 state */
				UART_window1State = UART_receiveByte();

			/* Window 1 state received from Control ECU via UART */
			if(UART_receiveByte() == '2')
				/* if true save next received byte as Window2 state */
				UART_window2State = UART_receiveByte();


			LCD_moveCursor(2, 10);
			if(UART_window1State == OPEN)
			{
				LCD_displayString("Open  ");
			} else if(UART_window1State == CLOSED)
			{
				LCD_displayString("Closed");
			}

			LCD_moveCursor(3, 10);
			if(UART_window2State == OPEN)
			{
				LCD_displayString("Open  ");
			} else if(UART_window2State == CLOSED)
			{
				LCD_displayString("Closed");
			}

			/* Reset all variables to save new ones later on */
			UART_distReceived = 0;
			UART_tempReceived = 0;
			UART_window1State = CLOSED;
			UART_window2State = CLOSED;

		} else if(systemStatus == FAULTS)
		{
			/* Use of flag to display errors once only not live viewing */
			if(faultLegendsTriggered == FALSE)
			{
				LCD_clearScreen();
				LCD_displayStringRowColumn(LCD_counter, 0, "Logged Faults:");
				LCD_counter++;
				faultLegendsTriggered = TRUE;


				UART_sendByte(REQUEST_FAULTS);

				_delay_ms(20);

				/* wait for initial respond to sync data */
				while(UART_receiveByte() != BEGIN_SYNC);

				UART_faultReceived = UART_receiveByte();

				_delay_ms(20);

				while(UART_counter < NUMBER_OF_ERRORS)
				{
					UART_counter++;

					if(UART_faultReceived == P001)
					{
						LCD_displayStringRowColumn(LCD_counter, 0, "P001:DisTooClose");
						LCD_counter++;
					} else if(UART_faultReceived == P002)
					{
						LCD_displayStringRowColumn(LCD_counter, 0, "P002:OverHeat");
						LCD_counter++;
					}

					/* Receive next error code and check at beginning of while if != End List */
					UART_faultReceived = UART_receiveByte();

				}



				/* After displaying all errors, display End-List to user */
				LCD_displayStringRowColumn(LCD_counter, 0, "--End of List--");

				/* reset counter for next fetching */
				UART_counter = 0;
				LCD_counter=0;
			}

		}
	}
}

void display_menu(void){

	/* Disable interrupts to get an input from user */
	cli();

	/* variable to save value of key */
	uint8 key;

	/* Clear to display options */
	LCD_clearScreen();
	LCD_displayStringRowColumn(0, 0, "1) Start Monitor");
	LCD_displayStringRowColumn(1, 0, "2) Show Values");
	LCD_displayStringRowColumn(2, 0, "3) Fetch Faults");
	LCD_displayStringRowColumn(3, 0, "4) Stop Monitor");


	/* Staying in while loop till user inputs only 1, 2, 3, 4 from keypad
	 * if any other key pressed it will be dismissed and stays in a loop
	 * till required key is pressed*/
	while(1)
	{
		key = KEYPAD_GetPressedKey();
		switch(key)
		{
		case 1:
			LCD_clearScreen();
			LCD_displayString("Starting System");

			/* Send command to Control ECU to initialize components */
			UART_sendByte(START_SYSTEM);

			g_redisplayMenu = FALSE;

			/* Alter system status to START */
			systemStatus = START;

			/* Reset timers and enable global interrupts */
			TCNT1 = 30000;
			sei();
			break;
		case 2:

			if(systemStatus == STOP)
			{
				/* disable menu temporarily */
				g_redisplayMenu = FALSE;

				LCD_clearScreen();
				LCD_displayString("System is OFF");

				/* To reduce waiting time to redisplay menu and enable global interrupts */
				TCNT1 = 30000;
				sei();
			} else{
				/* disable menu temporarily */
				g_redisplayMenu = FALSE;

				/* Alter system status to DATA */
				systemStatus = DATA;

				/* Reset flag to view legends and clear screen once only */
				dataLegendsTriggered = FALSE;

				/* Reset timers and enable global interrupts */
				Timer_resetCounter();
				sei();
			}

			break;
		case 3:

			if(systemStatus == STOP)
			{
				/* disable menu temporarily */
				g_redisplayMenu = FALSE;

				LCD_clearScreen();
				LCD_displayString("System is OFF");

				/* To reduce waiting time to redisplay menu and enable global interrupts */
				TCNT1 = 30000;
				sei();
			} else{
				/* disable menu temporarily */
				g_redisplayMenu = FALSE;

				/* Alter system status to FAULT */
				systemStatus = FAULTS;

				/* Reset flag to view legends and clear screen once only */
				faultLegendsTriggered = FALSE;

				/* Reset timers and enable global interrupts */
				Timer_resetCounter();
				sei();
			}

			break;
		case 4:
			LCD_clearScreen();
			LCD_displayString("Monitoring");
			LCD_moveCursor(1, 0);
			LCD_displayString("Stopped!");

			/* to indicate CONTROL ECU that operation has been stopped */
			UART_sendByte(STOP_SYSTEM);

			/* Alter system status to STOP to stop requesting any data from CONTROL ECU */
			systemStatus = STOP;


			/* disable menu temporarily */
			g_redisplayMenu = FALSE;

			/* Reset timers and enable global interrupts */
			Timer_resetCounter();
			sei();
			break;
		default:
			continue;
		}

		break;
	}

}

void timer_handler(void){
	g_ticks++;
	if((g_ticks == 2)){
		if(systemStatus == DATA)
		{
			LCD_clearScreen();
			LCD_displayStringRowColumn(0,0, "Display again?");
			LCD_displayStringRowColumn(1, 0, "Press 2 = Yes");
			LCD_displayStringRowColumn(2, 0, "Other= Main Menu");
			if(KEYPAD_GetPressedKey() != 2)
			{
				/* if any other key redisplay menu */
				g_redisplayMenu = TRUE;
			} else{
				/* else do nothing and keep fetching data for another 10 sec */
				Timer_resetCounter();

				/* Reset flag to clear screen and redisplay legends */
				dataLegendsTriggered = FALSE;

			}
		}else if(systemStatus == FAULTS)
		{
			LCD_clearScreen();
			LCD_displayStringRowColumn(0,0, "Display again?");
			LCD_displayStringRowColumn(1, 0, "Press 3 = Yes");
			LCD_displayStringRowColumn(2, 0, "Other= Main Menu");
			if(KEYPAD_GetPressedKey() != 3)
			{
				/* if any other key redisplay menu */
				g_redisplayMenu = TRUE;
			} else{
				/* else do nothing and keep fetching data for another 10 sec */
				Timer_resetCounter();

				/* Reset flag to clear screen and redisplay legends */
				faultLegendsTriggered = FALSE;

			}
		} else{
			/* redisplay menu  */
			g_redisplayMenu = TRUE;
		}
		g_ticks = 0;
	} else if(systemStatus == START){
		// do nothing till next tick and start counting again from 30000 to reduce boot up time
		TCNT1 = 30000;
	}
}
