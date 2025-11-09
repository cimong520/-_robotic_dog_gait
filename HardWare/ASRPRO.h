#ifndef __ASRPRO_H
#define __ASRPRO_H

#include "stm32f10x.h"
#include <stdint.h>

// ASR-PRO语音识别模块接收缓冲区
extern char ASRPRO_RxPacket[20];
extern uint8_t ASRPRO_RxFlag;

// 初始化USART2用于ASR-PRO语音模块
void ASRPRO_Init(void);

// 接收数据处理函数
uint8_t ASRPRO_GetString(char *str);      // 获取字符串，返回1表示有新数据
uint8_t ASRPRO_GetNumber(int *num);       // 获取整数，返回1表示有新数据

// 发送单个字节
void ASRPRO_SendByte(uint8_t Data);

// 发送命令（带帧头帧尾）
void ASRPRO_SendCmd(int len);
void ASRPRO_SendCMD1(int dat1, int dat2, int dat3);
void ASRPRO_SendCMD2(int dat1, int dat2);

#endif
