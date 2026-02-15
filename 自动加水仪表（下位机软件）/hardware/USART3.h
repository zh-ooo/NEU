#ifndef __USART3_H
#define __USART3_H

#include "stm32f10x.h"                  // Device header

void Serial3_Init(void);
void Serial3_SendByte(uint8_t Byte);
void Serial3_SendString(uint8_t *String);
uint16_t Modbus_CRC16(uint8_t *dat, uint16_t len);
void Serial3_Send_RS485(void);
extern uint8_t tx_buf[14];
#endif