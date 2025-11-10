#include "JDY31.h"
#include "OLED.h"
#include "stm32f10x.h" // Device header
#include <stdarg.h>
#include <stdio.h>

u8 JDY31_RxData[RXMAX];

uint8_t JDY31_RxFlag;

void JDY31_Init(void) {
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  USART_InitTypeDef USART_InitStruct = {0};
  NVIC_InitTypeDef NVIC_InitStruct = {0};

  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
  RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);

  GPIO_InitStruct.GPIO_Pin = GPIO_Pin_10;
  GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP; // 复用推挽输出
  GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GPIOB, &GPIO_InitStruct);

  GPIO_InitStruct.GPIO_Pin = GPIO_Pin_11;
  GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING; // 浮空输入
  GPIO_Init(GPIOB, &GPIO_InitStruct);

  USART_InitStruct.USART_BaudRate = 9600;
  USART_InitStruct.USART_WordLength = USART_WordLength_8b;
  USART_InitStruct.USART_Parity = USART_Parity_No;
  USART_InitStruct.USART_StopBits = USART_StopBits_1;
  USART_InitStruct.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
  USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
  USART_Init(USART3, &USART_InitStruct);

  USART_ITConfig(USART3, USART_IT_RXNE, ENABLE); // 使能USART3接收中断
  USART_ITConfig(USART3, USART_IT_IDLE, ENABLE); // 使能USART3接收中断

  NVIC_InitStruct.NVIC_IRQChannel = USART3_IRQn;
  NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
  NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;
  NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;
  NVIC_Init(&NVIC_InitStruct);

  USART_Cmd(USART3, ENABLE);
}

void JDY31_SendByte(uint8_t Byte) {
  USART_SendData(USART3, Byte);
  while (USART_GetFlagStatus(USART3, USART_FLAG_TXE) == RESET)
    ;
}

void JDY31_SendArray(uint8_t *Array, uint16_t Length) {
  uint16_t i;
  for (i = 0; i < Length; i++) {
    JDY31_SendByte(Array[i]);
  }
}

void JDY31_SendString(char *String) {
  uint8_t i;
  for (i = 0; String[i] != '\0'; i++) {
    JDY31_SendByte(String[i]);
  }
}

uint32_t JDY31_Pow(uint32_t X, uint32_t Y) {
  uint32_t Result = 1;
  while (Y--) {
    Result *= X;
  }
  return Result;
}

void JDY31_SendNumber(uint32_t Number, uint8_t Length) {
  uint8_t i;
  for (i = 0; i < Length; i++) {
    JDY31_SendByte(Number / JDY31_Pow(10, Length - i - 1) % 10 + '0');
  }
}

// 使用printf时解除下方屏蔽
/*
int fputc(int ch, FILE *f)
{
        JDY31_SendByte(ch);
        return ch;
}
*/

void JDY31_Printf(char *format, ...) {
  char String[100];
  va_list arg;
  va_start(arg, format);
  vsprintf(String, format, arg);
  va_end(arg);
  JDY31_SendString(String);
}

// void USART3_IRQHandler(void)
//{
//	if (USART_GetITStatus(USART3, USART_IT_RXNE) == SET)
//	{
//		JDY31_RxData = USART_ReceiveData(USART3);
//		JDY31_RxFlag = 1;
//		USART_ClearITPendingBit(USART3, USART_IT_RXNE);
//	}
// }
u8 JDY31_RxDataNum = 0;
// 数据接收
void USART3_IRQHandler(void) {
  if (USART_GetITStatus(USART3, USART_IT_RXNE) == SET) {
    USART_ClearITPendingBit(USART3, USART_IT_RXNE);
    uint8_t data = USART_ReceiveData(USART3);
    JDY31_RxData[JDY31_RxDataNum++] = data;
    if (JDY31_RxDataNum >= RXMAX) {
      JDY31_RxDataNum = 0;
    }
  }
  if (USART_GetITStatus(USART3, USART_IT_IDLE)) {
    USART3->DR;
    JDY31_RxFlag = 1;
  }
}
#include "../HardWare/MYRTC.h"
#include "./Delay.h"
#include "stdlib.h"
#include "string.h"
#include "../User/main.h"

// 清空缓存区数据
void Clear_BuffData(void) {
  memset(JDY31_RxData, 0, RXMAX);
  JDY31_RxDataNum = 0;
  JDY31_RxFlag = 0;
}

// 将字符转换为数字 (ASCII '0'-'9' 转换为 0-9)
uint8_t charToDigit(char c) {
  if (c >= '0' && c <= '9') {
    return c - '0';
  }
  return 0;
}

// 解析4位数字字符为整数 (例如 "2025" -> 2025)
uint16_t parse4Digit(char *str) {
  return (charToDigit(str[0]) * 1000) + (charToDigit(str[1]) * 100) +
         (charToDigit(str[2]) * 10) + charToDigit(str[3]);
}

// 解析2位数字字符为整数 (例如 "06" -> 6)
uint8_t parse2Digit(char *str) {
  return (charToDigit(str[0]) * 10) + charToDigit(str[1]);
}

void JDY31_DataAnylize(void) {
  if (JDY31_RxFlag == 1) {
    if (strstr((char *)JDY31_RxData, "Time")) {
      char *time_pos = strstr((char *)JDY31_RxData, "Time");
      if (time_pos) {
        // 移动到 "Time" 字符串之后
        time_pos += 4; // "Time" 长度为4

        // 提取小时 (从 Time 后一位到 ':' 之间)
        char hour_str[3] = {0}; // 最多两位数字
        int i = 0;
        while (*time_pos != ':' && *time_pos != '\0' && i < 2) {
          hour_str[i++] = *time_pos++;
        }

        // 确保找到了 ':'
        if (*time_pos == ':') {
          time_pos++; // 跳过 ':'

          // 提取分钟 (从 ':' 到 ';' 之间)
          char minute_str[3] = {0};
          i = 0;
          while (*time_pos != ';' && *time_pos != '\0' && i < 2) {
            minute_str[i++] = *time_pos++;
          }

          // 转换为数字并保存
          u8 hour = atoi(hour_str);
          u8 minute = atoi(minute_str);

          MyRTC_Time[3] = hour;   // 第三位存储小时
          MyRTC_Time[4] = minute; // 第四位存储分钟
        }
      }
    }
    if (strstr((char *)JDY31_RxData, "Year")) {
      char *year_pos = strstr((char *)JDY31_RxData, "Year");
      if (year_pos) {
        // 移动到 "Year" 字符串之后
        year_pos += 4; // "Year" 长度为4

        // 提取年 (从 Year 后一位到 ':' 之间)
        char year_str[5] = {0}; // 最多四位数字
        int i = 0;
        while (*year_pos != ':' && *year_pos != '\0' && i < 4) {
          year_str[i++] = *year_pos++;
        }

        // 确保找到了第一个 ':'
        if (*year_pos == ':') {
          year_pos++; // 跳过第一个 ':'

          // 提取月 (从第一个 ':' 到第二个 ':' 之间)
          char month_str[3] = {0};
          i = 0;
          while (*year_pos != ':' && *year_pos != '\0' && i < 2) {
            month_str[i++] = *year_pos++;
          }

          // 确保找到了第二个 ':'
          if (*year_pos == ':') {
            year_pos++; // 跳过第二个 ':'

            // 提取日 (从第二个 ':' 到 ';' 之间)
            char day_str[3] = {0};
            i = 0;
            while (*year_pos != ';' && *year_pos != '\0' && i < 2) {
              day_str[i++] = *year_pos++;
            }

            // 转换为数字并保存
            u16 year = parse4Digit(year_str) - 6;
            u8 month = parse2Digit(month_str);
            u8 day = parse2Digit(day_str);

            MyRTC_Time[0] = year;  // 第0位存储年
            MyRTC_Time[1] = month; // 第1位存储月
            MyRTC_Time[2] = day;   // 第2位存储日
          }
        }
      }
    }
	if (strstr((char *)JDY31_RxData, "Temp")) {
      char *temp_pos = strstr((char *)JDY31_RxData, "Temp");
      if (temp_pos) {
        // 移动到 "Temp" 字符串之后
        temp_pos += 4; // "Temp" 长度为4

        // 提取数字部分 (从 Temp 后一位到 ';' 之间)
        char temp_str[4] = {0}; // 最多三位数字
        int i = 0;
        while (*temp_pos != ';' && *temp_pos != '\0' && i < 3) {
          temp_str[i++] = *temp_pos++;
        }

        // 转换为数字并保存到data.flag.alarm
        int temp_value = atoi(temp_str);
        data.flag.alarm = (u8)temp_value;
      }
    }
	//JDY31_Printf("%s", JDY31_RxData);	//回传测试

    MyRTC_SetTime();
    Delay_ms(2000);
    JDY31_RxFlag = 0;
    Clear_BuffData();
  }
}
