/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : cooling.c
  * @brief          : Handles cooling logic
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "cooling.h"

//Cooling variables
uint32_t cooling_timer_pump = 0;
uint32_t cooling_timer_fan = 0;
uint32_t startup_timer_pump = 0;
boolean cooling_startup = FALSE;

//Fan
boolean steady_temperatures_achieved_fan[] = {true, true}; //LOT if fan temperatures have returned to steady state, implemented to stop double counting
U8 fan_readings_below_HYS_threshold = 0;
U8 rad_fan_state = RAD_FAN_OFF;

//Pump
TIM_HandleTypeDef* PUMP_PWM_Timer;
U32 PUMP_Channel;
float pump_percent;
boolean steady_temperatures_achieved_pump[] = {true, true}; //LOT if pump temperatures have returned to ready state
U8 pump_readings_below_HYS_threshold = 0;
Pump_Status current_Pump_State = OFF;
uint32_t pump_pwm_signal = PUMP_OFF;
U8 digital_pump_state = PUMP_DIGITAL_OFF; //if no pump pwm and just digital

void init_Pump(TIM_HandleTypeDef* timer_address, U32 channel){
	PUMP_PWM_Timer = timer_address;
	PUMP_Channel = channel;
	HAL_TIM_PWM_Start(PUMP_PWM_Timer, PUMP_Channel); //turn on PWM generation
	__HAL_TIM_SET_COMPARE(PUMP_PWM_Timer, PUMP_Channel, PUMP_100_PERCENT);
}

float inv_temp = 0;
float motor_temp = 0;
//float linear_temp_range = COOLING_MAXIMUM_TEMP - 0.0; //range is from [THRESH, MAXIUMUM_TEMP]
float linear_pump_range = PUMP_100_PERCENT - PUMP_20_PERCENT;

void update_cooling() {

	float inv_temp = fvcControllerTemp_C.data;
	float motor_temp = fvcMotorTemp_C.data;

	// Set upper bound for temperature
	float above_inv_temp = 0.0;//TODO: CHANGED FOR TESTING, use: inv_temp - INVERTER_PUMP_POWER_ON_THRESH;
	float above_motor_temp = 0.0;//TODO: CHANGED FOR TESTING, use: motor_temp - MOTOR_PUMP_THRESH_C;

	// TODO: TESTING VARIABLES
	float testing_time_interval_ms = 5000.0;
	float testing_timer = 0.0;
	float testing_growth = 5.0;
	if (HAL_GetTick() - testing_timer > testing_time_interval){
		above_inv_temp += testing_growth;
		above_motor_temp += testing_growth;
		testing_timer = HAL_GetTick();
	}
	// TODO: TESTING VARIABLES

	if ((above_inv_temp > 0 || above_motor_temp > 0 || (swButon4_state.data)) && current_Pump_State == OFF) {
		cooling_startup = TRUE;	//If the inverter or motor are above the temperature threshold, then turn on the pump.
								//Can also be manually turned on using button4.
	}
	else if ((above_inv_temp < 0 && above_motor_temp < 0) && current_Pump_State == DYANAMIC_COOLING){
		current_Pump_State = OFF; //If temperatures are below the threshold and the pump is not doing startup
								  //then it will turn off
	}

	if (cooling_startup && current_Pump_State == OFF) {
		startup_timer_pump = HAL_GetTick(); //Starts timer for STARTUP_FULL to turn off after STARTUP_DURATION_ms
		current_Pump_State = STARTUP_COOLING;
	}
	else if (current_Pump_State == STARTUP_COOLING && HAL_GetTick() - startup_timer_pump > STARTUP_DURATION_ms) {
		current_Pump_State = DYANAMIC_COOLING; //After STARTUP_FULL's full duration then DYANAMIC_COOLING is used
		cooling_startup = FALSE;
	}

	switch (current_Pump_State) {
		case OFF:
			pump_pwm_signal = PUMP_OFF;
			break;

		case STARTUP_COOLING:
			pump_pwm_signal = PUMP_100_PERCENT;
			break;

		case DYANAMIC_COOLING:
			float highest_temp = fmaxf(above_inv_temp, above_motor_temp);
			if (highest_temp < 0) { highest_temp = 0; }
			if (highest_temp > COOLING_MAXIMUM_TEMP) { highest_temp = COOLING_MAXIMUM_TEMP; }
			pump_pwm_signal = PUMP_100_PERCENT - ((highest_temp / COOLING_MAXIMUM_TEMP) * (linear_pump_range));
			break;
	}

	__HAL_TIM_SET_COMPARE(PUMP_PWM_Timer, PUMP_Channel, pump_pwm_signal);

	//radiator fan
	if ((inv_temp > INVERTER_FAN_THRESH_C) || (motor_temp > MOTOR_FAN_THRESH_C) || (swButon4_state.data)) {
			rad_fan_state = RAD_FAN_ON;
			cooling_timer_fan = HAL_GetTick();
	} else if ((inv_temp < INVERTER_FAN_THRESH_C - COOLING_HYSTERESIS_C) && (motor_temp < MOTOR_FAN_THRESH_C - COOLING_HYSTERESIS_C) && (HAL_GetTick()-cooling_timer_fan > COOLING_HANGOVER_ms)) {
			rad_fan_state = RAD_FAN_OFF;
	}
}
