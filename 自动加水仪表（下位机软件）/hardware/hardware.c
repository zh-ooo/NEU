/* --------------------------------------------------------------------------------------
  @file ：hardware.c
 * --------------------------------------------------------------------------------------- */
#include "hardware.h" 
 
/* --- LED灯控制端口初始化函数 ------------------------------------------------- */
void LED_Light_GPIO_Init(void)
{
	GPIO_InitTypeDef   GPIO_InitStructure;  //声明GPIO端口初始化结构变量
	
  /* LED指示灯驱动端口GPIOC初始化 */
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);	//打开GPIOC总线
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2  | GPIO_Pin_3 | GPIO_Pin_4;				
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; //输出推挽模式
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;	
	GPIO_Init(GPIOC, &GPIO_InitStructure);
			/* 熄灭LED指示灯 */
	GPIO_SetBits(GPIOC,GPIO_Pin_0);
	GPIO_SetBits(GPIOC,GPIO_Pin_1);
	GPIO_SetBits(GPIOC,GPIO_Pin_2);
	GPIO_SetBits(GPIOC,GPIO_Pin_3);
	GPIO_SetBits(GPIOC,GPIO_Pin_4);

}
/* ---  The End  ----------------------------------------------------------------------------------------- */