/*
 * adc_sensor.h
 *
 *  Created on: Dec 25, 2024
 *      Author: Bheem
 */

#ifndef INC_ADC_SENSOR_H_
#define INC_ADC_SENSOR_H_

#include "main.h"

// Global variables for sensor states and ADC buffer
extern uint16_t adc_buffer[3];        // DMA buffer for ADC data
extern int currentState[3];          // Current state of the sensors
extern int previousState[3];         // Previous state of the sensors
extern uint16_t minThreshold[3];     // Minimum threshold for each sensor
extern uint16_t sensorDistance[3];   // Distance limits for each sensor
extern uint8_t state_change_flag;    // Flag to indicate a state change
extern uint8_t sensor1State, sensor2State, sensor3State; // Individual sensor states

// Function prototypes
void Start_ADC_DMA(void);            // Start ADC in DMA mode
void Stop_ADC_DMA(void);             // Stop ADC in DMA mode
void updateSensorStates(void);       // Update sensor states based on ADC values
//void processData(void);              // Process data from sensors
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc); // Callback for ADC conversion complete

#endif /* INC_ADC_SENSOR_H_ */
