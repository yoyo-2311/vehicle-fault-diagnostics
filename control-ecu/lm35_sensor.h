/******************************************************************************
 *
 * Module: Temperature Sensor
 *
 * File Name: lm35_sensor.h
 *
 * Description: Header file for the LM35 Temperature Sensor driver
 *
 * Author: Youssef Sameh
 *
 *******************************************************************************/

#ifndef LM35_SENSOR_H_
#define LM35_SENSOR_H_

#include "std_types.h"
#include "adc.h"

/*******************************************************************************
 *                                Configurations                               *
 *******************************************************************************/

/* Select which ADC channel the LM35 is connected to */
#define SENSOR_CHANNEL_ID       CH_1

/* Select ADC reference voltage */
#define LM35_ADC_VREF REF_256V      /* REF_AVCC, REF_AREF, REF_256V */
/* Define numeric reference voltage values */

#if LM35_ADC_VREF == REF_256V
    #define LM35_ADC_VREF_VALUE 2560
#elif LM35_ADC_VREF == REF_AVCC
    #define LM35_ADC_VREF_VALUE 5000  /* 5.00 V in millivolts */
  /* 2.56 V in millivolts */
#elif LM35_ADC_VREF == REF_AREF
    #define LM35_ADC_VREF_VALUE 5000  /* external reference */
#endif
/* Select ADC prescaler */
#define LM35_ADC_SCALER         ADC_SCALER_128  /* example: ADC_SCALER_2, 4, 8, 16, 32, 64, 128 */

/* LM35 Sensor properties */
#define SENSOR_MAX_TEMPERATURE  150   /* Max 150 °C */
#define SENSOR_MAX_VOLT_VALUE   1.5   /* 1.5V at 150°C */


/*******************************************************************************
 *                      Functions Prototypes                                   *
 *******************************************************************************/

/* Initialize LM35 (internally initializes ADC with required settings) */
void LM35_init(void);

/* Get current temperature in Celsius */
uint8 LM35_getTemperature(void);

#endif /* LM35_SENSOR_H_ */
