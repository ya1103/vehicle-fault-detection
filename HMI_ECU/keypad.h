/*
 * keypad.h
 *
 *  Created on: Sep 18, 2025
 *      Author: Yousef
 */

#ifndef KEYPAD_H_
#define KEYPAD_H_

#include "std_types.h"
#include "gpio.h"

/************************************************************************
 *			 				Definitions									*
 ************************************************************************/

/* rows and columns configuration number*/

#define KEYPAD_NUM_ROWS 							4
#define KEYPAD_NUM_COLS								4

/* Keypad port configuration */

#define KEYPAD_ROW_PORT							PORTB_ID
#define KEYPAD_FIRST_ROW_PIN_ID					PIN4_ID

#define KEYPAD_COL_PORT							PORTD_ID
#define KEYPAD_FIRST_COL_PIN_ID					PIN2_ID

/* Keypad button logic configurations */

#define KEYPAD_BUTTON_PRESSED  						LOGIC_LOW
#define KEYPAD_BUTTON_RELEASED 						LOGIC_HIGH

/************************************************************************
*			 			Function Prototypes								*
 ************************************************************************/

uint8 KEYPAD_GetPressedKey(void);

#endif /* KEYPAD_H_ */
