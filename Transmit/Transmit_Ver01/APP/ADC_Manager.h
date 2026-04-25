#ifndef _ADC_MANAGER_H_
#define _ADC_MANAGER_H_
#include "adc.h"
typedef enum
{
	ADC_UNINIT,
	ADC_START_CONVERSION,
	ADC_CONVERSION_COMPLETE,
	ADC_READING_START,
	ADC_READING_COMPLETE
} ADC_State_t;
typedef struct
{
	ADC_HandleTypeDef* hAdc;
	ADC_State_t        ADC_State;
	uint8_t            NumOfChan;
} ADC_Config_t;
extern void ADC_Start_Conversion(ADC_Config_t ADC_Config);
extern void ADC_Stop_Conversion(ADC_Config_t ADC_Config);
extern void ADC_Manager(ADC_Config_t ADC_Config);
#endif
