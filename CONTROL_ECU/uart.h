 /******************************************************************************
 *
 * Module: UART
 *
 * File Name: uart.h
 *
 * Description: Header file for the UART AVR driver
 *
 * Author: Mohamed Tarek
 *
 *******************************************************************************/

#ifndef UART_H_
#define UART_H_

#include "std_types.h"

/*******************************************************************************
 *                    		Definitions       			                        *
 *******************************************************************************/

/* from main control.c file to use in ISR for RX */
extern volatile uint8 UART_byteReceived;


/* Baud rate definition for uart */

typedef uint32 UART_BaudRateType;

typedef enum{
	FIVE_BIT, SIX_BIT, SEVEN_BIT, EIGHT_BIT, NINE_BIT=9
} UART_BitDataType;

typedef enum{
	PARITY_OFF, PARITY_EVEN = 2, PARITY_ODD = 3
} UART_PARITY_MODE;

typedef enum{
	ONE_BIT, TWO_BIT
} UART_STOP_BIT;

typedef struct{
	UART_BitDataType bit_data;
	UART_PARITY_MODE parity;
	UART_STOP_BIT stop_bit;
	UART_BaudRateType baud_rate;
} UART_ConfigType;

/*******************************************************************************
 *                      Functions Prototypes                                   *
 *******************************************************************************/

/*
 * Description :
 * Functional responsible for Initialize the UART device by:
 * 1. Setup the Frame format like number of data bits, parity bit type and number of stop bits.
 * 2. Enable the UART.
 * 3. Setup the UART baud rate.
 */
void UART_init(const UART_ConfigType *ptrToStruct);

/*
 * Description :
 * Functional responsible for send byte to another UART device.
 */
void UART_sendByte(const uint8 data);

/*
 * Description :
 * Functional responsible for receive byte from another UART device.
 */
uint8 UART_receiveByte(void);

/*
 * Description :
 * Send the required string through UART to the other UART device.
 */
void UART_sendString(const uint8 *Str);

/*
 * Description :
 * Receive the required string until the '#' symbol through UART from the other UART device.
 */
void UART_receiveString(uint8 *Str); // Receive until #

#endif /* UART_H_ */
