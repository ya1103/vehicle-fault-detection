/*
 * ultra_sonic.c
 *
 *  Created on: Oct 1, 2025
 *      Author: Yousef
 */

#include "std_types.h"

#include "avr/io.h"
#include "ultra_sonic.h"
#include "icu.h"
#include "gpio.h"
#include "avr/delay.h"


static uint8 g_edge_count = 0;
static uint16 g_high_time = 0;

void ULTRA_SONIC_init(void){
	ICU_ConfigType ICU_Configuration = {F_CPU_8_ICU, RAISING};
	ICU_init(&ICU_Configuration);
	ICU_setCallBack(ULTRA_SONIC_edgeProcessing);

	/* Set trigger pin as output */
	GPIO_setupPinDirection(ULTRA_SONIC_TRIGGER_PORT, ULTRA_SONIC_TRIGGER_PIN, PIN_OUTPUT);
	GPIO_writePin(ULTRA_SONIC_TRIGGER_PORT, ULTRA_SONIC_TRIGGER_PIN, LOGIC_LOW);

	/* Set echo pin as input */
	GPIO_setupPinDirection(ULTRA_SONIC_ECHO_PORT, ULTRA_SONIC_ECHO_PIN, PIN_INPUT);
}


/* This is the call back function */
void ULTRA_SONIC_edgeProcessing(void){
	g_edge_count++;
	if(g_edge_count == 1){

		/* Clear Timer value to start counting from this point */
		ICU_clearTimerValue();

		/* Set to rising edge to measure high time */
		ICU_setEdgeDetectionType(FALLING);
	} else if(g_edge_count == 2){

		/* Read high time from timer counter */
		g_high_time = ICU_getInputCaptureValue();

		/* Set back to normal operation for Rising edge on PD6
		 * To be able to measure new distance again*/
		ICU_setEdgeDetectionType(RAISING);



	}
}

void ULTRA_SONIC_trigger(void){
	/* Set high for 10us but let it for 20 due to proteus over processing*/
	GPIO_writePin(ULTRA_SONIC_TRIGGER_PORT, ULTRA_SONIC_TRIGGER_PIN, LOGIC_HIGH);
	_delay_us(10);
	GPIO_writePin(ULTRA_SONIC_TRIGGER_PORT, ULTRA_SONIC_TRIGGER_PIN, LOGIC_LOW);
}

uint16 ULTRA_SONIC_readDistance(void){

	ULTRA_SONIC_trigger();
	while(1){

		/* What for high time to be completed */
		if(g_edge_count == 2){
			/* clear edge count for another measurement */
			g_edge_count = 0;

			/* Calculate and return distance
			 * Speed of sound = 34000 cm/s
			 * Time for one tick in g_high_time = 0.5 us
			 * To convert form us to s divide by 10^6
			 * Then multiply time by speed to return distance
			 * divide by two to get displacement not distance */
			return (uint16)( (g_high_time / 58)+1);

		}
	}
}
