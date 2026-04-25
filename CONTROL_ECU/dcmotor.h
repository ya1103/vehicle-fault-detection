/*
 * dcmotor.h
 *
 *  Created on: Sep 26, 2025
 *      Author: Yousef
 */

#ifndef DCMOTOR_H_
#define DCMOTOR_H_

#include "std_types.h"
#include "gpio.h"

/*************** Definitions ****************/

typedef enum {
	CW, ACW, STOP
}DcMotor_State;


#define DCMOTOR_IN1_PORT            PORTB_ID
#define DCMOTOR_IN1_PIN             PIN0_ID
#define DCMOTOR_IN2_PORT            PORTB_ID
#define DCMOTOR_IN2_PIN             PIN1_ID


#define DCMOTOR_EN_PORT            PORTB_ID
#define DCMOTOR_EN_PIN             PIN3_ID

#define DCMOTOR_IN3_PORT            PORTB_ID
#define DCMOTOR_IN3_PIN             PIN4_ID
#define DCMOTOR_IN4_PORT            PORTB_ID
#define DCMOTOR_IN4_PIN             PIN5_ID


/************ Function Prototypes **********/

void DCMOTORS_init(void);

void DCMOTOR1_Rotate(DcMotor_State state, uint8 speed);

void DCMOTOR2_Rotate(DcMotor_State state, uint8 speed);

#endif /* DCMOTOR_H_ */
