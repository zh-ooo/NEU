#include "stm32f10x.h"                  // Device header
#include "Delay.h"   
#include "LED.h"
#include "key.h"
#include "smg.h"
#include "timer.h"
#include "bump.h"
#include "beep.h"
#include "tm7705.h"
#include "spi2.h"
#include "usart3.h"

enum State {
    state1=0,
	state2,
	state3,
	state4
};

enum State cur_state=state1; 

enum Auto_State {
    auto_state1=0,
	auto_state2
};

enum Auto_State auto_cur_state=auto_state1;  

uint8_t key4=0,key5=0,key6=0;
uint8_t Auto=0,a;
//按键上水启停的标志位
uint8_t key7=0;
//按键排水启停的标志位
uint8_t key9=0;

uint16 TM7705_Data[10] = {0}; 
uint8_t i=0;
uint16 ave_value,process_pv;
char str_data[100];

void tool_mode(void);
uint8_t step;
void Auto_tool_mode(void);
uint8_t auto_step;
void warring_action(void);

int main(void)
{
	LED_Init(); 
	Key_Init();
	SMG_Init();
	BUMP_Init();
	BEEP_Init();
	Timer_Init();
	TM7705_init();  //调用TM7705初始化函数
	TM7705_calibration_self(); //TM7705自校准
	Serial3_Init();
	tx_buf[4]=0x0B;
	while(1)
	{
		TM7705_Data[i] = TM7705_read_data();  //读TM7705的采样数据
		i++;
		if(i>10)
		{
			i=0;
			ave_value = average_Value_Cal(TM7705_Data);
			process_pv = turn_realdate(ave_value);
			if(process_pv < 30000)
			PV = process_pv;
			Serial3_Send_RS485();
//			sprintf(str_data,"%u %c %u",PV/100,'.',PV%100);	
//			Serial3_SendString(str_data);
			warring_action();
			if(Auto==0)
			{
			  tool_mode();
				switch(cur_state)
					{
						case state1://手动待机模式
							
						break;
						case state2://定量加水模式

							if(step==0)//自动去皮，打开水泵
							{
								Smooth_PV=PV;
								START_BUMP;
								step=1;								
							}
							else if(step==1)//速度1
							{
								key5=1;
								SPEED_ONE_ON;
								SPPED_TWO_OFF;
								SPEED_THREE_OFF;
								if(PV>SV*60)
								step=2;								
							}
							else if(step==2)//速度2
							{
								key5=2;
								SPEED_ONE_OFF;
								SPPED_TWO_ON;
								SPEED_THREE_OFF;
								if(PV>SV*80)
								step=3;	
							}
							else if(step==3)//速度3
							{
								key5=3;
								SPEED_ONE_OFF;
								SPPED_TWO_OFF;
								SPEED_THREE_ON;
								if(PV>SV*95)
								step=4;								
							}
					        else if(step==4)//结束
							{
								STOP_BUMP;
								SPEED_ONE_OFF;
								SPPED_TWO_OFF;
								SPEED_THREE_OFF;								
								key5=0;//清除速度选择标志位，让灯熄灭
								key7=0;//清除上水标志位，回到state1
								cur_state=state1;
							}
							
						break;
						case state3://不定量加水模式

							if(key5==1)//速度1
							{
								step=1;
								START_BUMP;
								SPEED_ONE_ON;
								SPPED_TWO_OFF;
								SPEED_THREE_OFF;								
							}
							if(key5==2)//速度2
							{
								step=2;
								START_BUMP;
								SPEED_ONE_OFF;
								SPPED_TWO_ON;
								SPEED_THREE_OFF;								
							}
							if(key5==3)//速度3
							{
								step=3;
								START_BUMP;
								SPEED_ONE_OFF;
								SPPED_TWO_OFF;
								SPEED_THREE_ON;								
							}							

						break;
						case state4://排水模式
								if(key6==1)//内排
								{
									OUTSIDE_VALVE_OFF;
									INSIDE_VALVE_ON;								
								}
								else if(key6==2)//外派
								{
									OUTSIDE_VALVE_ON;
									INSIDE_VALVE_OFF;		
								}
						break;

						default:break;
					}				
			}
			if(Auto==1)
			{
				Auto_tool_mode();
				switch(auto_cur_state)
				{
					case auto_state1://自动待机
						
					break;
					case auto_state2://自动运行

							if(auto_step==0)//自动去皮，打开水泵
							{
								Smooth_PV=PV;
								START_BUMP;
								auto_step=1;								
							}
							else if(auto_step==1)//速度1
							{				
								SPEED_ONE_ON;
								SPPED_TWO_OFF;
								SPEED_THREE_OFF;
								SPEED_ONE_LIGHT_ON;
								SPEED_TWO_LIGHT_OFF;
								SPEED_THREE_LIGHT_OFF;
								if(PV>SV*60)
								auto_step=2;								
							}
							else if(auto_step==2)//速度2
							{
								SPEED_ONE_OFF;
								SPPED_TWO_ON;
								SPEED_THREE_OFF;
								SPEED_ONE_LIGHT_OFF;
								SPEED_TWO_LIGHT_ON;
								SPEED_THREE_LIGHT_OFF;
								if(PV>SV*80)
								auto_step=3;	
							}
							else if(auto_step==3)//速度3
							{
								SPEED_ONE_OFF;
								SPPED_TWO_OFF;
								SPEED_THREE_ON;
								SPEED_ONE_LIGHT_OFF;
								SPEED_TWO_LIGHT_OFF;
								SPEED_THREE_LIGHT_ON;
								if(PV>SV*95)
								auto_step=4;								
							}
					        else if(auto_step==4)//停止加水
							{
								STOP_BUMP;
								SPEED_ONE_OFF;
								SPPED_TWO_OFF;
								SPEED_THREE_OFF;
								SPEED_ONE_LIGHT_OFF;
								SPEED_TWO_LIGHT_OFF;
								SPEED_THREE_LIGHT_OFF;
								Delay_ms(100);//SMG稳定读数
								auto_step=5;
							}
					        else if(auto_step==5)//开启内排水
							{
								OUTSIDE_VALVE_OFF;
								INSIDE_VALVE_ON;
								
								INSIDE_LIGHT_ON;
								OUTSIDE_LIGHT_OFF;
								if(PV<200)
								auto_step=6;
							}
					        else if(auto_step==6)//停止内排水
							{
								OUTSIDE_VALVE_OFF;
								INSIDE_VALVE_OFF;
								
								INSIDE_LIGHT_OFF;
								OUTSIDE_LIGHT_OFF;
								Delay_ms(100);
								key7=0;
								auto_cur_state=auto_state1;	
							}
					break;
					
				}
			}
				
		 }
	 }
}

void warring_action(void)
{
	if(GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_7) == RESET)
	{
		WATER_LEVEL_LIGHT_ON;
		if(Auto==0&&cur_state==state2&&PV>5000)	
		{
			BEEP_ON;
			key7=0;
			step=0;
		}
		else if(Auto==0&&cur_state==state3&&PV>6000)
		{
			BEEP_ON;
			key7=0;
			step=0;	
		}
		else if(Auto==1&&auto_cur_state==auto_state2&&PV>5000)
		{
			BEEP_ON;
			key7=0;
			auto_step=0;		
		}
		else if(Auto==1&&PV<5000&&PV>0)
		{
			BEEP_OFF;
		}
		else if(Auto==0&&cur_state==state3&&PV<6000&&PV>0)
		{
			BEEP_OFF;
		}
		else if(Auto==0&&cur_state==state2&&PV<5000&&PV>0)
		{
			BEEP_OFF;
		}
		else
		{
			BEEP_OFF;
		}
	}
	else
	{
		WATER_LEVEL_LIGHT_OFF;
		BEEP_ON;
		key7=0;
		step=0;
		auto_step=0;	
	}	
}

void Auto_tool_mode(void)
{
	if(key7==0)
	{
		Smooth_PV=0;//清除去皮
		STOP_BUMP;//结束加水
		SPEED_ONE_OFF;
		SPPED_TWO_OFF;
		SPEED_THREE_OFF;
		OUTSIDE_VALVE_OFF;
		INSIDE_VALVE_OFF;
		INSIDE_LIGHT_OFF;
		OUTSIDE_LIGHT_OFF;		
		CONST_LIGHT_OFF;
	    UNCONST_LIGHT_OFF;
		DRAIN_LIGHT_OFF;
		SPEED_ONE_LIGHT_OFF;
		SPEED_TWO_LIGHT_OFF;
		SPEED_THREE_LIGHT_OFF;
		auto_step=0;		
		auto_cur_state=auto_state1;	
	}
	if(key7==1)
	{
		if(auto_step>0&&auto_step<4)
		{
			CONST_LIGHT_ON;
			UNCONST_LIGHT_OFF;			
		}
		else
		{
			CONST_LIGHT_OFF;
			UNCONST_LIGHT_OFF;			
		}
		auto_cur_state=auto_state2;	
	}
}
void tool_mode(void)
{
	if(key4==1)//定量
	{
		if(key7==0)//上水停止
		{
			Smooth_PV=0;//清除去皮
			STOP_BUMP;//结束加水
			SPEED_ONE_OFF;
			SPPED_TWO_OFF;
			SPEED_THREE_OFF;				
			CONST_LIGHT_ON;
			UNCONST_LIGHT_OFF;
			DRAIN_LIGHT_OFF;
			step=0;//重新开始
			cur_state=state1;			
		}
		if(key7==1)//上水启动
		{
			UNCONST_LIGHT_OFF;
			DRAIN_LIGHT_OFF;	
			CONST_LIGHT_ON;
			Delay_ms(5);
			CONST_LIGHT_OFF;
			Delay_ms(5);
			cur_state=state2;
		}
		
	}
	else if(key4==2)//不定量
	{
	    if(key7==0)//上水停止
		{
			STOP_BUMP;//结束加水
			SPEED_ONE_OFF;
			SPPED_TWO_OFF;
			SPEED_THREE_OFF;	
			UNCONST_LIGHT_ON;
			CONST_LIGHT_OFF;
			DRAIN_LIGHT_OFF;
			step=0;
			cur_state=state1;	
		}
	    if(key7==1)//上水启动
		{
			UNCONST_LIGHT_OFF;
			DRAIN_LIGHT_OFF;	
			UNCONST_LIGHT_ON;
			Delay_ms(5);
			UNCONST_LIGHT_OFF;
			Delay_ms(5);
			cur_state=state3;
		}		
	}
	else if(key4==3)//排水
	{
		DRAIN_LIGHT_ON;
		CONST_LIGHT_OFF;
		UNCONST_LIGHT_OFF;
		if(key9==1)
		{
			cur_state=state4;
		}
		if(key9==0)
		{
			INSIDE_VALVE_OFF;
			OUTSIDE_VALVE_OFF;
			cur_state=state1;
		}
	}
	else
	{
		CONST_LIGHT_OFF;
		UNCONST_LIGHT_OFF;
		DRAIN_LIGHT_OFF;
	}
	//速度
	if(key5==1)
	{
		if(step==0)
		{
			SPEED_ONE_LIGHT_ON;
			SPEED_TWO_LIGHT_OFF;
			SPEED_THREE_LIGHT_OFF;			
		}
		if(step==1)
		{
			SPEED_TWO_LIGHT_OFF;
			SPEED_THREE_LIGHT_OFF;
			SPEED_ONE_LIGHT_ON;
			Delay_ms(5);
			SPEED_ONE_LIGHT_OFF;
			Delay_ms(5);		
		}

	}
	else if(key5==2)
	{
		if(step==0)
		{
			SPEED_ONE_LIGHT_OFF;
			SPEED_TWO_LIGHT_ON;
			SPEED_THREE_LIGHT_OFF;		
		}
		if(step==2)
		{
			SPEED_ONE_LIGHT_OFF;
			SPEED_THREE_LIGHT_OFF;
			SPEED_TWO_LIGHT_ON;
			Delay_ms(5);
			SPEED_TWO_LIGHT_OFF;
			Delay_ms(5);				
		}

	}
	else if(key5==3)
	{
		if(step==0)
		{
			SPEED_ONE_LIGHT_OFF;
			SPEED_TWO_LIGHT_OFF;
			SPEED_THREE_LIGHT_ON;
		}
		if(step==3)
		{
			SPEED_ONE_LIGHT_OFF;
			SPEED_TWO_LIGHT_OFF;
			SPEED_THREE_LIGHT_ON;
			Delay_ms(5);
			SPEED_THREE_LIGHT_OFF;
			Delay_ms(5);				
		}		

	}
	else
	{
		SPEED_ONE_LIGHT_OFF;
		SPEED_TWO_LIGHT_OFF;
		SPEED_THREE_LIGHT_OFF;
	}
	
	if(key6==1)//内排
	{
		INSIDE_LIGHT_ON;
		OUTSIDE_LIGHT_OFF;
	}
	else if(key6==2)//外排
	{
		INSIDE_LIGHT_OFF;
		OUTSIDE_LIGHT_ON;
	}

	else
	{
		INSIDE_LIGHT_OFF;
		OUTSIDE_LIGHT_OFF;
	}
}

//外部中断服务函数
void EXTI9_5_IRQHandler(void)
{
    if(EXTI_GetITStatus(EXTI_Line5) != RESET)
    {
	    Delay_ms(10); 
        key9=0;
        EXTI_ClearITPendingBit(EXTI_Line5); 
    }
 
    if(EXTI_GetITStatus(EXTI_Line6) != RESET)
    {
		Delay_ms(10); 
        key9=1;
        EXTI_ClearITPendingBit(EXTI_Line6); 
    }
	if(EXTI_GetITStatus(EXTI_Line8) != RESET)
    {
		 Delay_ms(10); 
		if(cur_state==state1&&auto_cur_state==auto_state1)
		{
			SV++;
		}

        EXTI_ClearITPendingBit(EXTI_Line8); 
    }
	if(EXTI_GetITStatus(EXTI_Line9) != RESET)
    {
		 Delay_ms(10); 
		if(cur_state==state1&&auto_cur_state==auto_state1)
		{
			SV--;
		} 
        EXTI_ClearITPendingBit(EXTI_Line9); 
    }
}
void EXTI15_10_IRQHandler(void)
{
	if(EXTI_GetITStatus(EXTI_Line10) != RESET)
    {
	    Delay_ms(10); 
		a++;
		if(a==1)
		{
          Auto=1;
		  tx_buf[4]=0x0A;
		} 
		if(a==2)
		{
		  a=0;
          Auto=0;
		  tx_buf[4]=0x0B;
		}
        EXTI_ClearITPendingBit(EXTI_Line10); 
    }
    if(EXTI_GetITStatus(EXTI_Line11) != RESET)
    {
		Delay_ms(10); 
		if(Auto==0)
		{
			if(key4==3)
			{
				key4=0;
			}
			key4++;		
		}
        EXTI_ClearITPendingBit(EXTI_Line11); 
    }
	if(EXTI_GetITStatus(EXTI_Line12) != RESET)
    {
		 Delay_ms(10); 
		if(Auto==0)
		{
			if(key5==3)
			{
				key5=0;
			}	
			key5++;			
		}
        EXTI_ClearITPendingBit(EXTI_Line12); 
    }
	if(EXTI_GetITStatus(EXTI_Line13) != RESET)
    {
		 Delay_ms(10);
		if(Auto==0)
		{
			if(key6==2)
			{
				key6=0;
			}
			key6++;		 		
		}
        EXTI_ClearITPendingBit(EXTI_Line13); 
    }
 
    if(EXTI_GetITStatus(EXTI_Line14) != RESET)
    {
		Delay_ms(10); 
        key7=1;
        EXTI_ClearITPendingBit(EXTI_Line14); 
    }
	if(EXTI_GetITStatus(EXTI_Line15) != RESET)
    {
		Delay_ms(10); 
		key7=0;
        EXTI_ClearITPendingBit(EXTI_Line15); 
    }
}
