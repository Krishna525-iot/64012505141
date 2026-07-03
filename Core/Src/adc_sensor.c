// adc_sensor.c
#include "adc_sensor.h"
#include <string.h>
#include <stdio.h>

uint16_t adc_buffer[3];       // DMA buffer to store ADC results
uint8_t newState;

extern ADC_HandleTypeDef hadc1;      // ADC handle
extern DMA_HandleTypeDef hdma_adc1;

// Global variables for ADC and sensor states
uint16_t adc_buffer[3] = {0};            // DMA buffer for ADC data
int currentState[3] = {0, 0, 0};         // Current state of sensors
int previousState[3] = {0, 0, 0};        // Previous state of sensors
uint16_t minThreshold[3] = {2100, 2100, 2100}; // Example thresholds
uint16_t sensorDistance[3] = {3000, 3000, 3000}; // Example distance limits
uint8_t state_change_flag = 0;           // State change flag
uint8_t sensor1State = 0, sensor2State = 0, sensor3State = 0; // Individual sensor states


// Function to start ADC conversion using DMA
void Start_ADC_DMA(void)
{
    // Start ADC with DMA to store data in adc_buffer
    HAL_ADC_Start_DMA(&hadc1, (uint32_t*)adc_buffer, 3);
//    updateSensorStates();
}

void Stop_ADC_DMA(void)
{
    // Stop ADC conversion and DMA transfer
    HAL_ADC_Stop_DMA(&hadc1);  // Stop ADC in DMA mode
    HAL_DMA_Abort(&hdma_adc1); // Abort DMA transfer
}

// Callback function that gets called when the ADC conversion is complete
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
    if (hadc->Instance == ADC1) {
        // Process the results from the ADC channels
        updateSensorStates();
    }
}

// Function to update the sensor states
void updateSensorStates(void)
{
    for (int i = 0; i < 3; i++)
    {
        int sensorValue = adc_buffer[i];

        // Determine the new state based on thresholds
        uint8_t newState = (sensorValue >= minThreshold[i]  ) ? 1 : 0;//&& sensorValue <= sensorDistance[i]

        // Check if the state has changed
        if (newState != currentState[i]) {
            currentState[i] = newState; // Update current state
            previousState[i] = newState; // Track previous state
            state_change_flag = 1; // Indicate a state change
            handleSensorInput();
        }
    }
}

