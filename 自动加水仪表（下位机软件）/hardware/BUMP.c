#include "stm32f10x.h"                  // Device header
#include "BUMP.h"

void BUMP_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE ); //配置时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);    //开启复用总线时钟
	
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable , ENABLE); //关闭JTAG,打开SW
	GPIO_InitTypeDef GPIO_InitStructure;
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_5;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOB,&GPIO_InitStructure);
	
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, DISABLE);//关闭复用总线时钟
	
    SPEED_ONE_OFF;
	SPPED_TWO_OFF;
	SPEED_THREE_OFF;
	OUTSIDE_VALVE_OFF;
	INSIDE_VALVE_OFF;
	STOP_BUMP;
}
