/******************************************************************************
 *
 * Module: Temperature Sensor
 *
 * File Name: lm35_sensor.c
 *
 * Description: Source file for the LM35 Temperature Sensor driver
 *
 * Author: Youssef Sameh
 *
 *******************************************************************************/

#include "lm35_sensor.h"

/*
 * Description :
 * Initialize LM35 sensor (initialize ADC with required settings).
 */
ADC_ConfigType LM_Config=
{
		LM35_ADC_VREF,LM35_ADC_SCALER
};
void LM35_init(void)
{
	/* Initialize ADC with configured reference and scaler */
	ADC_init(&LM_Config);
}

/*
 * Description :
 * Function responsible for calculate the temperature from the ADC digital value.
 */
uint8 LM35_getTemperature(void) {
	uint16 adc_value = 0;
	uint8 temp_value = 0;
	/* Read ADC channel where the temperature sensor is connected */
	adc_value = ADC_read(SENSOR_CHANNEL_ID);
	/* Calculate based on reference voltage */
	temp_value = (uint8)(((float)adc_value * LM35_ADC_VREF_VALUE) / 10230UL);
	return temp_value;
}
