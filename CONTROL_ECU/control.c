/*
 * control.c
 *
 *  Created on: Oct 23, 2025
 *      Author: Yousef
 */
#include "adc.h"
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include "external_eeprom.h"
#include "LM35_sensor.h"
#include "dcmotor.h"
#include "uart.h"
#include "twi.h"
#include "ultra_sonic.h"
#include "timer.h"
#include "common_macros.h"
#include "lcd.h"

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

/* Defines for push buttons of windows */
#define WINDOW1_OPEN_BUTTON				PC2
#define WINDOW1_CLOSE_BUTTON			PC3
#define WINDOW2_OPEN_BUTTON				PC4
#define WINDOW2_CLOSE_BUTTON			PC5

typedef enum{
	CLOSED, OPEN
}WINDOW_STATE;

/* First byte address in EEPROM */
uint16 firstByteAddress = 0xFFF0;

/* current available byte address in EEPROM
 * initially to be same as first byte as no data is written on system initialization */
uint16 currentByteAddress;

/* Initially monitoring is off until ECU receives a command */
boolean monitoringStatus = FALSE;

/* Variable to store temp from sensor */
uint8 temperature;
/* Flag is raised if temperature is more than 90
 * and logged only once in EEPROM
 * initally to be False */
uint8 tempFlag = FALSE;

/* Variable to store temp from sensor */
uint8 distance;
/* Flag is raised if distance is less than 10 cm
 * and logged only once in EEPROM
 * initally to be False */
uint8 distanceFlag = FALSE;

/* To count number of overflows that happened due Timer2 */
uint8 g_ticks = 0;

/* Byte rececived by UART interrupt */
volatile uint8 UART_byteReceived = IDLE;

/* Interrupt Service Routine */
ISR(USART_RXC_vect){
	UART_byteReceived = UDR;
}


void timer2_handler(void)
{
	g_ticks++;

	/* Turn off window after 1 sec ==> 61 overflows*/
	if(g_ticks == 61)
	{

		DCMOTOR1_Rotate(STOP, 0);
		DCMOTOR2_Rotate(STOP, 0);

		/* Disable normal interrupt unitl required */
		TIMSK &= ~(1<<TOIE2);

		g_ticks = 0;
	}

}
void initiateComponents(void);

int main(){
	/* current available byte address in EEPROM
    initially to be same as first byte as no data is written on system initialization */
	currentByteAddress = firstByteAddress;

	/* Initiate timer0 settings for Window2 */
	Timer_setCallBack(&timer2_handler, Timer2);
	Timer_ConfigType Timer2_Configuration;
	Timer2_Configuration.timer_id = Timer2;
	Timer2_Configuration.timer_InitialValue = 0;
	Timer2_Configuration.timer_clock = Timer2_1024;
	Timer2_Configuration.timer_CompareMatchValue = 0;
	Timer2_Configuration.timer_mode = Normal;
	Timer_init(&Timer2_Configuration);
	/* Disable normal interrupt unitl required */
	TIMSK &= ~(1<<TOIE2);


	/* Initiate UART frame */
	UART_ConfigType UART_Configuration;
	UART_Configuration.baud_rate = 9600;
	UART_Configuration.bit_data = EIGHT_BIT;
	UART_Configuration.parity = PARITY_OFF;
	UART_Configuration.stop_bit = TWO_BIT;
	UART_init(&UART_Configuration);

	/* Initiate state of windows to OFF */
	WINDOW_STATE Window1 = CLOSED;
	WINDOW_STATE Window2 = CLOSED;

	/* Enable global interrupts for UART ISR*/
	sei();

	/* Initiate counters for iterations required later on */
	uint8 byteEEPROM = 0;
	uint8 EEPROM_counter = 0;

	for(uint16 addr = 0xFFF0; addr < 0xFFF2; addr++) {
	    EEPROM_writeByte(addr, 0xFF);
	    _delay_ms(10);
	}


	while(1){

		switch(UART_byteReceived)
		{
		case START_SYSTEM:
			initiateComponents();
			/* Change status to TRUE to start logging data */
			monitoringStatus = TRUE;
			break;
		case REQUEST_DATA:

			/* To synchronize with HMI */
			UART_sendByte('T');

			_delay_ms(20);

			/* Send temp value to HMI via UART */
			UART_sendByte(temperature);

			_delay_ms(20);

			/* To synchronize with HMI */
			UART_sendByte('D');

			_delay_ms(20);

			/* Send distance value to HMI via UART */
			UART_sendByte(distance);

			_delay_ms(20);

			/* To synchronize with HMI */
			UART_sendByte('1');

			_delay_ms(20);

			UART_sendByte(Window1);

			_delay_ms(20);

			/* To synchronize with HMI */
			UART_sendByte('2');

			_delay_ms(20);

			UART_sendByte(Window2);

			_delay_ms(20);

			break;
		case REQUEST_FAULTS:

			/* respond to HMI to start syncing before data transmission */
			UART_sendByte(BEGIN_SYNC);


			/* Check first if there's a DTC logged in EEPROM or not
			 * if yes then currentByteAdress should be greater than firsByteAddress by atleast 1 location */
			while(EEPROM_counter < NUMBER_OF_ERRORS){

				EEPROM_readByte(firstByteAddress + EEPROM_counter, &byteEEPROM);
				_delay_ms(100);

				UART_sendByte(byteEEPROM);
				_delay_ms(20);

				EEPROM_counter++;
			}

			/* Reset counter for next search */
			EEPROM_counter = 0;

			break;
		case STOP_SYSTEM:
			/* To stop logging temp and dist values */
			monitoringStatus = FALSE;
			break;
		default:
			break;
		}

		if(monitoringStatus == TRUE)
		{

			distance = ULTRA_SONIC_readDistance();
			if(distance < 10)
			{
				if(distanceFlag == FALSE)
				{
					distanceFlag = TRUE;

					/* log DTC accident might happened */
					EEPROM_writeByte(currentByteAddress, P001);
					_delay_ms(20);

					/* Increment current available byte address for next logging */
					currentByteAddress++;
				} else{
					// do nothing as error code was already logged once before
				}
			}

			temperature = LM35_getTemp();
			if(temperature > 90)
			{
				/* To log the error code only once in EEPROM */
				if(tempFlag == FALSE)
				{
					tempFlag = TRUE;

					/* log DTC accident might happened */
					EEPROM_writeByte(currentByteAddress, P002);
					_delay_ms(10);

					/* Increment current available byte address for next logging */
					currentByteAddress++;
				} else{
					// do nothing as error code was already logged once before
				}
			}

			/* check if open button for window 1 is pressed ==> LOGIC LOW
			 * else if check close button for window 1 is pressed ==> LOGIC LOW */
			if(BIT_IS_CLEAR(PINC, WINDOW1_OPEN_BUTTON) && (Window1 == CLOSED))
			{
				/* Change state to open */
				Window1 = OPEN;
				DCMOTOR1_Rotate(CW, 100);

				/* Enable normal interrupt */
				TIMSK |= (1<<TOIE2);
				/* Reset timer counter to get an interrupt after 1 second exactly */
				TCNT2 = 0;

			} else if(BIT_IS_CLEAR(PINC, WINDOW1_CLOSE_BUTTON) && (Window1 == OPEN))
			{
				/* Change state to closed */
				Window1 = CLOSED;
				DCMOTOR1_Rotate(ACW, 100);

				/* Enable normal interrupt */
				TIMSK |= (1<<TOIE2);
				/* Reset timer counter to get an interrupt after 1 second exactly */
				TCNT2 = 0;
			}

			/* check if open button for window 2 is pressed ==> LOGIC LOW
			 * else if check close button for window 2 is pressed ==> LOGIC LOW */
			if(BIT_IS_CLEAR(PINC, WINDOW2_OPEN_BUTTON) && (Window2 == CLOSED))
			{
				/* Change state to open */
				Window2 = OPEN;
				DCMOTOR2_Rotate(CW, 100);

				/* Enable normal interrupt */
				TIMSK |= (1<<TOIE2);
				/* Reset timer counter to get an interrupt after 1 second exactly */
				TCNT2 = 0;
			} else if(BIT_IS_CLEAR(PINC, WINDOW2_CLOSE_BUTTON) && (Window2 == OPEN))
			{
				/* Change state to closed */
				Window2 = CLOSED;
				DCMOTOR2_Rotate(ACW, 100);

				/* Enable normal interrupt */
				TIMSK |= (1<<TOIE2);
				/* Reset timer counter to get an interrupt after 1 second exactly */
				TCNT2 = 0;
			}

		}

	}
}


void initiateComponents(void){

	/* Temp sensor initialization */
	LM35_init();

	/* ADC initialization */
	ADC_ConfigType ADC_Configuration;
	ADC_Configuration.ref_volt = INTERNAL;
	ADC_Configuration.prescaler = F_CPU_128;
	ADC_init(&ADC_Configuration);

	/* I2C initialization */
	TWI_ConfigType TWI_Configuration;
	TWI_Configuration.address = 0x01;
	TWI_Configuration.bit_rate = 400000;
	TWI_init(&TWI_Configuration);

	/* DC motors initialization */
	DCMOTORS_init();
	/* Enable all push buttons as internal pull up */
	DDRC &= ~(0x0F << 2);
	PORTC |= (0x0F << 2);

	/* Ultra sonic sensor initialization */
	ULTRA_SONIC_init();

	_delay_ms(50);

//	LCD_init();

}










