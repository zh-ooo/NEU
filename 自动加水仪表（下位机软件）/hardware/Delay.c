#include "stm32f10x.h"                  // Device header

void Delay_us(u16 nus)
{	 		  	  
    for (uint32_t count = 0; count < (nus * 72); count++) { // 系统时钟为72MHz
        __NOP(); 
    }
} 

void Delay_ms(u16 nms)
{
	for (uint32_t count = 0; count < nms ; count++)
		{
			Delay_us(1000);
		}
}
