#include "stm32f10x.h"    

void SPI2_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI2,ENABLE); //开SPI2总线
	
	GPIO_InitTypeDef  GPIO_InitStructure;
	SPI_InitTypeDef   SPI_InitStruct;
		
	
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_13 | GPIO_Pin_15;
	GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_14 | GPIO_Pin_12;
	GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStructure);
	
	      /*SPI_CR1[5:3]--波特率控制*/
	      /*000: fPCLK/2       001: fPCLK/4      010: fPCLK/8         011: fPCLK/16*/
	      /*100: fPCLK/32      101: fPCLK/64     110: fPCLK/128       111: fPCLK/256*/ 
	SPI_InitStruct.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_128;                
	      /*SPI_CR1[0]--时钟相位       0：第一个时钟边沿开始采集数据  1：第二个时钟边沿开始采集数据 */                                                                
	SPI_InitStruct.SPI_CPHA              = SPI_CPHA_1Edge;   
	      /*SPI_CR1[1]--时钟极性       0：空闲时，低电平  1：空闲时，高电平 */         
	SPI_InitStruct.SPI_CPOL              = SPI_CPOL_Low;
	      /*SPI_CR1[11]--数据帧格式    0：8位帧格式  1：16位帧格式 */        
	SPI_InitStruct.SPI_DataSize          = SPI_DataSize_8b;
	      /*SPI_CR1[15]--双向模式使能  0：双线双向  1：单线双向 */  
	SPI_InitStruct.SPI_Direction         = SPI_Direction_2Lines_FullDuplex;
	      /*SPI_CR1[7]--帧格式         0：先发MSB  1：先发LSB */  
	SPI_InitStruct.SPI_FirstBit          = SPI_FirstBit_MSB;
	      /*SPI_CR1[2]--主从模式选择   0：从模式  1：主模式 */  
	SPI_InitStruct.SPI_Mode              = SPI_Mode_Master;
				/*SPI_CR1[9]--软件从设备管理 0：禁止软件从设备管理 1：启用软件从设备管理 */  
	SPI_InitStruct.SPI_NSS               = SPI_NSS_Soft;
	
  SPI_Init(SPI2,&SPI_InitStruct); // 调初始化函数
	
	SPI_Cmd(SPI2,ENABLE); //使能SPI2
	
}

uint8_t spi2_write_one_byte(uint8_t data)     
{
	uint8_t timeout = 0;
		/*读SPI的发送状态位，=0，非空；=1，空*/
	while(SPI_I2S_GetFlagStatus(SPI2,SPI_I2S_FLAG_TXE) == 0x0) 
	{
		timeout ++;
		if(timeout>200) //等待
		{
		 timeout = 0;
		 return 1;
		}
	}
	timeout =0;
	
	SPI_I2S_SendData(SPI2,data);
			/*读SPI的数据接收状态位，=0，空；=1，非空*/
	 while(SPI_I2S_GetFlagStatus(SPI2,SPI_I2S_FLAG_RXNE)== 0x0)
	 {
		 timeout++;
		 if(timeout>200) //等待
		 {
			 timeout=0;
			 return 1;
		 }	 
	 }
	 
	 SPI_I2S_ReceiveData(SPI2); //读取SPI2的接收数据，清空接收缓冲区
	 
	 return 0;
	
}
/* --- 通过SPI2读1个字节数据 ----------------------- */
uint8_t spi2_read_one_byte(void)
{
	uint8_t timeout = 0;
		/*读SPI的发送状态位，=0，非空；=1，空*/
	while(SPI_I2S_GetFlagStatus(SPI2,SPI_I2S_FLAG_TXE)== 0x0)
	{
		timeout ++;
		if(timeout > 200)
		{
		 timeout = 0;
		 return 1;
		}
	}
	timeout = 0;
	
	SPI_I2S_SendData(SPI2,0xFF);//发送任意一个字节数据，产生读时钟脉冲
	
		/*读SPI的数据接收状态位，=0，空；=1，非空*/
	while(SPI_I2S_GetFlagStatus(SPI2,SPI_I2S_FLAG_RXNE)== 0x0)
	{
	 timeout ++;
	 if(timeout > 200)
	 {
		 timeout = 0;
		 return 1;
	 }	 
	}
	return SPI_I2S_ReceiveData(SPI2);//读取SPI2的接收数据，返回数据
	
}
