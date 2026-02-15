#ifndef __BUMP_H
#define	__BUMP_H
#include "stm32f10x.h"
 
#define SPEED_ONE_ON       	 GPIO_ResetBits(GPIOB,GPIO_Pin_2)     
#define SPEED_ONE_OFF      	 GPIO_SetBits(GPIOB,GPIO_Pin_2)
#define SPPED_TWO_ON       	 GPIO_ResetBits(GPIOB,GPIO_Pin_3)
#define SPPED_TWO_OFF      	 GPIO_SetBits(GPIOB,GPIO_Pin_3)
#define SPEED_THREE_ON     	 GPIO_ResetBits(GPIOB,GPIO_Pin_4)
#define SPEED_THREE_OFF      GPIO_SetBits(GPIOB,GPIO_Pin_4)

#define OUTSIDE_VALVE_ON   	 GPIO_ResetBits(GPIOB,GPIO_Pin_0)  //内排、外排阀开关
#define OUTSIDE_VALVE_OFF  	 GPIO_SetBits(GPIOB,GPIO_Pin_0)
#define INSIDE_VALVE_ON    	 GPIO_ResetBits(GPIOB,GPIO_Pin_1)
#define INSIDE_VALVE_OFF   	 GPIO_SetBits(GPIOB,GPIO_Pin_1)

#define START_BUMP         	 GPIO_ResetBits(GPIOB,GPIO_Pin_5)  //水泵启停
#define STOP_BUMP          	 GPIO_SetBits(GPIOB,GPIO_Pin_5)


void BUMP_Init(void);
 
#endif
