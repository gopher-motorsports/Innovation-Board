/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : cooling.h
  * @brief          : Header for cooling.c file
  *                   This file defines parameters used for cooling.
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

#ifndef __COOLING_H
#define __COOLING_H

#ifdef __cplusplus
extern "C" {
#endif

/* COOLING PARAMETERS --------------------------------------------------------*/
/* USER CODE BEGIN */
#define INVERTER_PUMP_POWER_ON_THRESH 45.0f //Low Threshold Turn On
#define MOTOR_PUMP_THRESH_C       45.0f // Motor temperature at which the cooling system turns on
#define STARTUP_DURATION_ms		 5000.0f 	// Amount of time that the pump stays on for when turning on
#define COOLING_HANGOVER_ms		 5000.0f 	// Amount of time cooling stays on after last press of button
#define INVERTER_FAN_THRESH_C    50.0f // Inverter temperature at which the cooling system turns on
#define MOTOR_FAN_THRESH_C       50.0f // Motor temperature at which the cooling system turns on
#define COOLING_MAXIMUM_TEMP	 15.0f // Temperature above the threshold at which the pump runs at 100 percent
#define COOLING_HYSTERESIS_C      5.0f // Hysteresis when confined to digital signal (on/off)
#define CAR_SPEED_FAN_HYS	      5.0f // Hysteresis on Car speed for turning on/off fans
#define CAR_SPEED_FAN_THRESH	  20.0f // Car speed at which air cooling from movement is enough
//#define USING_PUMP_PWM
#define PUMP_OFF		  	0  //0% duty cycle --> 0/30100
#define PUMP_20_PERCENT  	6020 //10% duty cycle --> 6020/30100
#define PUMP_50_PERCENT  	15050 //50% duty cycle --> 15050/30100
#define PUMP_100_PERCENT 	30100 //100% duty cycle --> 30100/30100
#define PUMP_COUNTER_PERIOD	30100
#define PUMP_PERCENT_OFFSET 0.5f //if the pump is on it will start at 50%
typedef enum
{
	OFF = 0,					// Value on startup
	STARTUP_COOLING = 1,		// When pump is turned on it will first hold 100 percent flow for several seconds
	DYANAMIC_COOLING = 2		// After STARTUP_FULL, if the temperature is not under range, the pump adjusts based on how high the temperature is.
} Pump_Status;
#define PUMP_DIGITAL_ON			  GPIO_PIN_RESET
#define PUMP_DIGITAL_OFF 		  GPIO_PIN_SET

/* USER CODE END */
/*----------------------------------------------------------------------------*/


#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
