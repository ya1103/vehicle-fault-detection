/*
 * ultra_sonic.h
 *
 *  Created on: Oct 1, 2025
 *      Author: Yousef
 */

#ifndef ULTRA_SONIC_H_
#define ULTRA_SONIC_H_

#include "gpio.h"

/*******************************************************************************
 *                    		Definitions       			                        *
 *******************************************************************************/

#define ULTRA_SONIC_TRIGGER_PORT 			PORTD_ID
#define ULTRA_SONIC_TRIGGER_PIN				PIN7_ID

#define ULTRA_SONIC_ECHO_PORT 				PORTD_ID
#define ULTRA_SONIC_ECHO_PIN				PIN6_ID

/*******************************************************************************
 *                      Functions Prototypes                                   *
 *******************************************************************************/
void ULTRA_SONIC_init(void);

void ULTRA_SONIC_edgeProcessing(void);

void ULTRA_SONIC_trigger(void);

uint16 ULTRA_SONIC_readDistance(void);

#endif /* ULTRA_SONIC_H_ */
