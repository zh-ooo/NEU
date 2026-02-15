#include "stm32f10x.h"                  // Device header
#include <string.h>
#include "smg.h"

#define DEV_ADDR     0x02    // 匹配上位机DevAddress
#define READ_FUNC    0x01    // 读功能码
#define WRITE_FUNC   0x02    // 写功能码
uint8_t tx_buf[14] = {0};

void Serial3_Init(void)
{
    GPIO_InitTypeDef  GPIO_InitStructure;
    USART_InitTypeDef USART_InitStruct;
    NVIC_InitTypeDef NVIC_InitStructure;
    
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;//复用推挽输出
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
    
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;//上拉输入
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
    
    
    USART_InitStruct.USART_BaudRate = 115200;//设置波特率
    USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//硬件流控制,一般不使用
    USART_InitStruct.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;//设置发送接收模式
    USART_InitStruct.USART_Parity = USART_Parity_No;//有无校验位，Even奇校验，Odd偶校验
    USART_InitStruct.USART_StopBits = USART_StopBits_1;//停止位
    USART_InitStruct.USART_WordLength = USART_WordLength_8b;//字长
    
    USART_Init(USART3, &USART_InitStruct);
    
    USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;//中断触发通道
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;//中断通道使能
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;//配置抢占优先级
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;//配置响应优先级
	NVIC_Init(&NVIC_InitStructure);
	
	USART_Cmd(USART3, ENABLE);
}

//发送一个字节
void Serial3_SendByte(uint8_t Byte)
{
	USART_SendData(USART3, Byte);
	while(USART_GetFlagStatus(USART3, USART_FLAG_TXE) == RESET);//等待标志位TXE置0，发送数据寄存器空
}

//发送一个数组
void Serial3_SendArray(uint8_t *Array, uint16_t Length)
{
	uint16_t i;
	for(i = 0; i <Length; i++)
	{
		Serial3_SendByte(Array[i]);
	}
}

//发送一个字符串“Hello World”
void Serial3_SendString(uint8_t *String)
{
	uint16_t i;
	for(i = 0; String[i] != '\0'; i++)
	{
		Serial3_SendByte(String[i]);
	}
}

// Modbus CRC16计算（与上位机完全一致）
uint16_t Modbus_CRC16(uint8_t *dat, uint16_t len)
{
    uint16_t val = 0xFFFF;
    uint16_t poly = 0xA001;
    for(uint16_t j=0; j<len; j++) {
        val ^= dat[j];
        for(uint8_t i=0; i<8; i++) {
            val = (val & 0x0001) ? ((val >> 1) ^ poly) : (val >> 1);
        }
    }
    return val;
}

// 发送轮询响应帧
void Serial3_Send_RS485(void)
{
    uint16_t crc_val;
	
    // 1. 填充帧字段
    tx_buf[0]  = DEV_ADDR;                // 从机地址
    tx_buf[1]  = READ_FUNC;               // 功能码
    tx_buf[2]  = 0x09;                    // 有效数据长度
    tx_buf[3]  = 0x02;                    // DataBuffer[0]
//    tx_buf[4]  = 0x0A;               		 // 自动模式
    tx_buf[5]  = SV;                      // SV值50kg
    tx_buf[6]  = 0x00;                    // 预留位
    tx_buf[7]  = 0x0A;                    // 加水
    tx_buf[8]  = 0x0A;                    // 有水
    tx_buf[9]  = PV/100;                    // 实际称量值高位
    tx_buf[10] = PV%100;                    // 实际称量值低位
    tx_buf[11] = 0x10;                    // 50kg量程
    
    // 2. 计算CRC16并填充
    crc_val = Modbus_CRC16(tx_buf, 12);
    tx_buf[12] = crc_val & 0xFF;          // CRC低位
    tx_buf[13] = (crc_val >> 8) & 0xFF;   // CRC高位
    
    
	Serial3_SendArray(tx_buf,14);
}

void USART3_IRQHandler(void)
{
    
	if (USART_GetITStatus(USART3, USART_IT_RXNE) == SET)
	{   
		USART_ClearITPendingBit(USART3, USART_IT_RXNE);
	}
}