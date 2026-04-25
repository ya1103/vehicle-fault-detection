/*
 * sensor.c
 *
 *  Created on: Sep 24, 2025
 *      Author: Yousef
 */


#include "std_types.h"
#include "adc.h"
#include "LM35_sensor.h"

uint8 LM35_getTemp(void){
	uint16 digital_value = ADC_readChannel(LM35_SENSOR_CHANNEL_ID);

	return (uint8)( ((uint32)digital_value * LM35_SENSOR_MAX_TEMP * ADC_REF_VOLT_VALUE) / ((uint32)ADC_MAXIMUM_VALUE * LM35_SENSOR_MAX_VOLT));


}

void LM35_init(void){
	GPIO_setupPinDirection(PORTA_ID, LM35_SENSOR_CHANNEL_ID, PIN_INPUT);
}
