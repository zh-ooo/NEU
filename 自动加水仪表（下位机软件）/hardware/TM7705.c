#include "TM7705.h"
#include "spi2.h"
#include "stm32f10x.h"    
#include "Delay.h"  

// Header:向TM7705指定寄存器写入数据
// File Name: TM7705_write_reg
// Author:
// Date:reg_name--寄存器名称； data--写入数据
void delay(u16 n)
{	 		  	  
	u16 i,j;

	for(i=0; i<n; i++)
		for(j=0; j<8000; j++);		
} 

void TM7705_write_reg(uint8_t reg_name,uint8_t data)
{
	uint8_t comm_reg_data = 0;
	
	comm_reg_data = reg_name<<4 | 0x0;  /*TM7705通信寄存器数据配置（写入目标寄存器地址+通道1）*/
	
	spi2_write_one_byte(comm_reg_data);
	
	spi2_write_one_byte(data);
	
}
/* --- 读TM7705的采样数据 --------------------------------------------------------------------- */
uint16_t TM7705_read_data(void)
{
	uint8_t comm_reg_data = 0;

	uint8_t  TH_data = 0, TL_data = 0;
	uint16_t data = 0;
	
	comm_reg_data = TM7705_reg_data <<4 | 0x08;  /*TM7705通信寄存器数据配置（数据寄存器+通道1）*/

	while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_12)== 0x01)    /*DRDY检测为高电平，数据无更新*/
		delay(1);
		/*DRDY检测为低电平，数据已经更新，读取数据*/
	spi2_write_one_byte(comm_reg_data);
	TH_data = spi2_read_one_byte();			
	TL_data = spi2_read_one_byte();
	
	data = TH_data;
	data =(data<<8)|TL_data;
	
	return data;
	
}
/* ---  TM7705初始化  ---------------------------------------------------------------------------- */
void TM7705_init(void)
{ 
	SPI2_Init();
	/* ===  配置寄存器值解析  =================================================================
	 * ===    工作模式 [7:6]--00:正常模式；01:自校准；10:零标度校准；11:满标度校准
	 * ===    增益选择 [5:3]--000:1; 001:2; 010:4; 011:8; 100:16; 101:32; 110:64; 111:128 
	 * ===    单/双极性[2]--0:双极性; 1:单极性
	 * ===             [1:0]---00:可不考虑  ========*/
  TM7705_write_reg(TM7705_reg_config,0x14);   //正常模式，增益为4，单极性
	
	/* ===  时钟寄存器输出更新速率值（Hz）解析  ================================================
	* ===    高位值    [7:3]--00000
	 * ===    更新速率 [2:0]--000:20; 001:25; 010:100; 011:200; 100:50; 101:60; 110:250; 111:500 
	 * ========*/
	TM7705_write_reg(TM7705_reg_clock,0x04);    //输出更新率为20mS
	
}
/* ---  TM7705  自校准  ---------------------------------------------------------------------------- */
void TM7705_calibration_self(void)
{
	uint8_t reg_data = 0x54;    //自校准模式，增益4，单极性
	
	/*通道1自校准*/
	TM7705_write_reg(TM7705_reg_config,reg_data);
 	
	while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_12)== 0x01)    /*DRDY检测为低电平，数据已经更新*/
		delay(1);
}
