#ifndef __SMG_H
#define __SMG_H 

#include "includes.h"

extern uint16_t Smooth_PV;
extern uint16_t PV;
extern uint16_t SV;
extern uint8_t place_value[6];

void SMG_Init(void);
uint16 average_Value_Cal(uint16 *data_arr);
uint16 turn_realdate(uint16 adc_data);
void data_change(uint16 *ADC_data);
void display_smgport(float real, uint16_t taget);
	
#endif