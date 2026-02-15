#include "stm32f10x.h"                  // Device header
#include "Delay.h"   

uint16_t Smooth_PV=0;
uint16_t PV;
uint16_t SV;

void SMG_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2  | GPIO_Pin_3 | GPIO_Pin_4 |\
								GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7  | GPIO_Pin_8 | GPIO_Pin_9 |\
                                GPIO_Pin_10 | GPIO_Pin_11;	;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	
	GPIO_ResetBits(GPIOA,GPIO_Pin_11);
}

// Header:
// File Name: 去最大最小值再求平均值法
// Author:
// Date:data_arr数组名

uint16 average_Value_Cal(uint16 *data_arr)
{
	uint8 i,j;
	uint16 data,Data[10];
	uint32 data_sum;
	/*拷贝数据*/
	for(i=0;i<10;i++)
	{
		Data[i]= *data_arr;
		data_arr++;
	}
	/*把数据从小到大排序*/
	for(j=0;j<9;j++)
	{
		data = Data[0];
		for(i=0;i<(9-j);i++)
		{
			if(data>Data[i+1])
				Data[i]=Data[i+1];
			else
				data=Data[i+1];
		}
		Data[i]=data;
	}
	/*计算中间8个数据平均值*/
	data_sum=0;
	for(i=1;i<9;i++)
		data_sum = data_sum+Data[i];
	data=data_sum/8;
	
	return data;
}

uint16 turn_realdate(uint16 adc_data)
{ 
	uint16 pv;
	
	/*输入50mV~300mV; 放大4倍后为200mV~1200mV; 16位数据满度值位65535，对应满度输入电压位1225mV
   	                                         每1mV转换为数据的值位K=65535/1225;  
	  所以,输入50mV对应采样值为200*k = 10669,输入300mV对应采样值为1200*k = 64197
	*/
	
	/*限幅*/
	if(adc_data<10699)
		adc_data = 10699;
	if(adc_data>64197)
		adc_data = 64197;
	
	 /*电子秤称量范围0~span Kg; 产生50mV~300mV电压; 对应采样值为10669~64197;
	   称重值 weight_value = (adc_data-10669)/((64197-10699)/span) 
	                       = (adc_data-10669)*span/53528
	  */

	pv = (adc_data-10669)*50*100/(64197-10699); //50*100是取2位小数,50是量程

	
	if(pv > Smooth_PV)	//去皮重
			pv = pv - Smooth_PV; 
	else
		return 30000;

	return pv;
}


void display_smgport(uint16_t real, uint16_t taget)
{
    uint8_t segment_Code[] = {0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,0x88,0x83,0xc6,0xa1,0x86,0x8e};
                          /*0     1    2    3    4    5    6    7    8    9    A    b    C    d    E    F*/
    uint8_t place_value[6] = {0}; // 显示值数组
    uint16_t i = 0, io_data;
	uint16_t seg;
	
	// real 显示为 XX.XX，所以需要 4 位：十位、个位、十分位、百分位	
	place_value[0] = real/1000;
	place_value[1] = (real%1000) / 100;
	place_value[2] = (real%100) / 10;
	place_value[3] = real%10;

    // taget 显示为两位数，高位和低位
    place_value[4] = taget / 10;
    place_value[5] = taget % 10;
	
	seg = GPIO_ReadOutputData(GPIOA) & 0xf000; //只选中PA0~PA11十二个端口
	
    for(i = 0; i < 6; i++)
    {  

        if (i == 1) // 第二个数码管点亮小数点
        {
            seg &= 0xff7f; 
        }
        io_data = ((0x08 + i) << 8) | segment_Code[place_value[i]]|seg; //位选+段选
        GPIO_Write(GPIOA, io_data);  // 输出数据
        Delay_us(100);
    }
    GPIO_ResetBits(GPIOA, GPIO_Pin_11); // 数码管全部熄灭
}

// TIM2中断服务函数
void TIM2_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
    {
		display_smgport(PV,SV);
		GPIO_ResetBits(GPIOA, GPIO_Pin_11); // 数码管全部熄灭
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
    }
}