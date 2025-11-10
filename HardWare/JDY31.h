#ifndef __JDY31_H
#define __JDY31_H

#include "stm32f10x.h"

#include <stdio.h>

#define RXMAX  51

extern u8 JDY31_RxData[RXMAX];
extern uint8_t JDY31_RxFlag;

void JDY31_Init(void);
void JDY31_SendByte(uint8_t Byte);
void JDY31_SendArray(uint8_t *Array, uint16_t Length);
void JDY31_SendString(char *String);
void JDY31_SendNumber(uint32_t Number, uint8_t Length);
void JDY31_Printf(char *format, ...);
void JDY31_DataAnylize(void);

// 获取接收到的数据（自动清除标志和计数器）
uint8_t JDY31_GetData(char *buffer);


#endif
