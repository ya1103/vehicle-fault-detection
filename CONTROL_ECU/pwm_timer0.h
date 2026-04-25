/*
 * pwm_timer0.h
 *
 *  Created on: Sep 25, 2025
 *      Author: Yousef
 */

#ifndef PWM_TIMER0_H_
#define PWM_TIMER0_H_

#include "std_types.h"

/************** Definitions **************************/
#define PWM_TIMER0_MAX_COUNT			255
#define PWM_TIMER0_MAX_DUTY_CYCLE		100


/************** Function Prototypes *******************/

void PWM_Timer0_Start(uint8 duty_cycle);

#endif /* PWM_TIMER0_H_ */
