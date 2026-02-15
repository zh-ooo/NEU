#ifndef _SPI2_H
#define _SPI2_H

#include "stm32f10x.h"

void SPI2_Init(void);
uint8_t spi2_write_one_byte(uint8_t data);     //通过SPI2写1个字节数据
uint8_t spi2_read_one_byte(void);              //通过SPI2读1个字节数据

#endif
