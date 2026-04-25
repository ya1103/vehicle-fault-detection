/*
 * dcmotor.c
 *
 *  Created on: Sep 26, 2025
 *      Author: Yousef
 */

#include "dcmotor.h"
#include "std_types.h"
#include "pwm_timer0.h"
#include "gpio.h"

void DCMOTORS_init(void){

	/* Set pins as output */
	GPIO_setupPinDirection(DCMOTOR_IN1_PORT, DCMOTOR_IN1_PIN, PIN_OUTPUT);
	GPIO_setupPinDirection(DCMOTOR_IN2_PORT, DCMOTOR_IN2_PIN, PIN_OUTPUT);
	GPIO_setupPinDirection(DCMOTOR_IN3_PORT, DCMOTOR_IN3_PIN, PIN_OUTPUT);
	GPIO_setupPinDirection(DCMOTOR_IN4_PORT, DCMOTOR_IN4_PIN, PIN_OUTPUT);
	GPIO_setupPinDirection(DCMOTOR_EN_PORT, DCMOTOR_EN_PIN, PIN_OUTPUT);

	/* Initiate to off */
	GPIO_writePin(DCMOTOR_IN1_PORT, DCMOTOR_IN1_PIN, LOGIC_LOW);
	GPIO_writePin(DCMOTOR_IN2_PORT, DCMOTOR_IN2_PIN, LOGIC_LOW);
	GPIO_writePin(DCMOTOR_IN3_PORT, DCMOTOR_IN3_PIN, LOGIC_LOW);
	GPIO_writePin(DCMOTOR_IN4_PORT, DCMOTOR_IN4_PIN, LOGIC_LOW);
	GPIO_writePin(DCMOTOR_EN_PORT, DCMOTOR_EN_PIN, LOGIC_HIGH);


}

void DCMOTOR1_Rotate(DcMotor_State state, uint8 speed){
	switch(state){
	case CW:
		GPIO_writePin(DCMOTOR_IN1_PORT, DCMOTOR_IN1_PIN, LOGIC_HIGH);
		GPIO_writePin(DCMOTOR_IN2_PORT, DCMOTOR_IN2_PIN, LOGIC_LOW);
		break;
	case ACW:
		GPIO_writePin(DCMOTOR_IN2_PORT, DCMOTOR_IN2_PIN, LOGIC_HIGH);
		GPIO_writePin(DCMOTOR_IN1_PORT, DCMOTOR_IN1_PIN, LOGIC_LOW);
		break;
	case STOP:
		GPIO_writePin(DCMOTOR_IN1_PORT, DCMOTOR_IN1_PIN, LOGIC_LOW);
		GPIO_writePin(DCMOTOR_IN2_PORT, DCMOTOR_IN2_PIN, LOGIC_LOW);
		break;
	}

	PWM_Timer0_Start(speed);
}

void DCMOTOR2_Rotate(DcMotor_State state, uint8 speed){
    switch(state){
    case CW:
        GPIO_writePin(DCMOTOR_IN3_PORT, DCMOTOR_IN3_PIN, LOGIC_HIGH);
        GPIO_writePin(DCMOTOR_IN4_PORT, DCMOTOR_IN4_PIN, LOGIC_LOW);
        break;
    case ACW:
        GPIO_writePin(DCMOTOR_IN4_PORT, DCMOTOR_IN4_PIN, LOGIC_HIGH);
        GPIO_writePin(DCMOTOR_IN3_PORT, DCMOTOR_IN3_PIN, LOGIC_LOW);
        break;
    case STOP:
        GPIO_writePin(DCMOTOR_IN3_PORT, DCMOTOR_IN3_PIN, LOGIC_LOW);
        GPIO_writePin(DCMOTOR_IN4_PORT, DCMOTOR_IN4_PIN, LOGIC_LOW);
        break;
    }

    PWM_Timer0_Start(speed);
}

