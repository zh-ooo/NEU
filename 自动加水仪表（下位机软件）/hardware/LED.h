#ifndef __LED_H
#define __LED_H 

/* --- 显示灯驱动字符串设置区 ----------------------------------------------------------------------------------- */
#define CONST_LIGHT_ON     			GPIO_ResetBits(GPIOC,GPIO_Pin_0)   	//定量灯开关
#define CONST_LIGHT_OFF    			GPIO_SetBits(GPIOC,GPIO_Pin_0)

#define UNCONST_LIGHT_ON   			GPIO_ResetBits(GPIOC,GPIO_Pin_1)  	//不定量灯开关
#define UNCONST_LIGHT_OFF  			GPIO_SetBits(GPIOC,GPIO_Pin_1)

#define DRAIN_LIGHT_ON     			GPIO_ResetBits(GPIOC,GPIO_Pin_2)    //排水灯开关
#define DRAIN_LIGHT_OFF    			GPIO_SetBits(GPIOC,GPIO_Pin_2)

#define SPEED_ONE_LIGHT_ON   		GPIO_ResetBits(GPIOC,GPIO_Pin_3)    //速度1灯开关
#define SPEED_ONE_LIGHT_OFF  		GPIO_SetBits(GPIOC,GPIO_Pin_3)

#define SPEED_TWO_LIGHT_ON   		GPIO_ResetBits(GPIOC,GPIO_Pin_4)    //速度2灯开关
#define SPEED_TWO_LIGHT_OFF  		GPIO_SetBits(GPIOC,GPIO_Pin_4)

#define SPEED_THREE_LIGHT_ON    GPIO_ResetBits(GPIOA,GPIO_Pin_12)  	//速度3灯开关
#define SPEED_THREE_LIGHT_OFF   GPIO_SetBits(GPIOA,GPIO_Pin_12)

#define INSIDE_LIGHT_ON	        GPIO_ResetBits(GPIOB,GPIO_Pin_7)   	//内排灯开关
#define INSIDE_LIGHT_OFF	      GPIO_SetBits(GPIOB,GPIO_Pin_7)

#define OUTSIDE_LIGHT_ON        GPIO_ResetBits(GPIOB,GPIO_Pin_8)    //外排灯开关
#define OUTSIDE_LIGHT_OFF       GPIO_SetBits(GPIOB,GPIO_Pin_8)

#define WATER_LEVEL_LIGHT_ON        GPIO_ResetBits(GPIOA,GPIO_Pin_15)    //外排灯开关
#define WATER_LEVEL_LIGHT_OFF       GPIO_SetBits(GPIOA,GPIO_Pin_15)

void LED_Init(void);

#endif
