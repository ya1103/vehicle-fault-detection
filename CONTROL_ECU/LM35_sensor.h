/*
 * sensor.h
 *
 *  Created on: Sep 24, 2025
 *      Author: Yousef
 */

#ifndef LM35_SENSOR_H_
#define LM35_SENSOR_H_

#include "std_types.h"
#include "gpio.h"


/******************** Definitions **********************/

#define LM35_SENSOR_CHANNEL_ID 				0
#define LM35_SENSOR_MAX_TEMP				150
#define LM35_SENSOR_MAX_VOLT				1.5



/******************** Function Prototype **********************/

uint8 LM35_getTemp(void);

void LM35_init(void);

#endif /* LM35_SENSOR_H_ */
