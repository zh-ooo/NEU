#ifndef _TM7705_H
#define _TM7705_H
#include "stm32f10x.h"                  // Device header

/* ===  TM7705  寄存器 宏定义  ========================================================== */
#define TM7705_reg_comm        0x00  //通信寄存器
#define TM7705_reg_config      0x01  //设置寄存器
#define TM7705_reg_clock       0x02  //时钟寄存器
#define TM7705_reg_data        0x03  //数据寄存器
#define TM7705_reg_test        0x04  //测试寄存器
#define TM7705_reg_Offset      0x06  //偏移寄存器
#define TM7705_reg_gain        0x07  //增益寄存器

void TM7705_init(void);                                 /*TM7705初始化*/ 
void delay(u16 n);
void TM7705_write_reg(uint8_t reg_name ,uint8_t data);      /*向TM7705指定寄存器写入数据*/
uint16_t TM7705_read_data(void);                          /*读TM7705的采样数据*/
void TM7705_calibration_self(void);                     /*TM7705 自校准 */

#endif 
