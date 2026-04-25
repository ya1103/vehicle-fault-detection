/*
 * pwm_timer0.c
 *
 *  Created on: Sep 25, 2025
 *      Author: Yousef
 */

#include "pwm_timer0.h"
#include "common_macros.h"
#include "gpio.h"
#include "std_types.h"
#include "avr/io.h"



void PWM_Timer0_Start(uint8 duty_cycle){

	/* Setup pin OC0 as output pin */
	DDRB |= (1<<PB3);

	/*  Fast PWM mode  */
	TCCR0 |= (1<<WGM00) | (1<<WGM01);

	/*  Non-inverting  */
	TCCR0 |= (1<<COM01);

	/* Prescaler of 64*/
	TCCR0 |= (1<<CS00) | (1<<CS01);

	/* Initiate counter to zero */
	TCNT0 = 0;

	/* Compare Value */
	OCR0 = (uint8)( ( (uint32)duty_cycle * PWM_TIMER0_MAX_COUNT ) / (uint32)PWM_TIMER0_MAX_DUTY_CYCLE) ;
}
