#include "ADC_Manager.h"

void ADC_Start_Conversion(ADC_Config_t* ADC_Config)
{

}
 void ADC_Stop_Conversion(ADC_Config_t* ADC_Config)
{

}
void ADC_Manager(ADC_Config_t* ADC_Config)
{
	switch (ADC_Config->ADC_State)
	{
	case ADC_UNINIT : break ;
	case ADC_START_CONVERSION : break ;
	case ADC_CONVERSION_COMPLETE : break ;
	case ADC_READING_START : break ;
	case ADC_READING_COMPLETE : break ;
	}
}
