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
  GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP; // �����������
  GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GPIOB, &GPIO_InitStruct);

  GPIO_InitStruct.GPIO_Pin = GPIO_Pin_11;
  GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING; // ��������
  GPIO_Init(GPIOB, &GPIO_InitStruct);

  USART_InitStruct.USART_BaudRate = 9600;
  USART_InitStruct.USART_WordLength = USART_WordLength_8b;
  USART_InitStruct.USART_Parity = USART_Parity_No;
  USART_InitStruct.USART_StopBits = USART_StopBits_1;
  USART_InitStruct.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
  USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
  USART_Init(USART3, &USART_InitStruct);

  USART_ITConfig(USART3, USART_IT_RXNE, ENABLE); // ʹ��USART3�����ж�
  USART_ITConfig(USART3, USART_IT_IDLE, ENABLE); // ʹ��USART3�����ж�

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

// ʹ��printfʱ����·�����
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
// 数据接收中断
void USART3_IRQHandler(void) {
  // 接收中断
  if (USART_GetITStatus(USART3, USART_IT_RXNE) == SET) {
    // 读取数据（读取DR会自动清除RXNE标志）
    uint8_t data = USART_ReceiveData(USART3);
    
    // 存储数据
    if (JDY31_RxDataNum < RXMAX - 1) {  // 留一个位置给'\0'
      JDY31_RxData[JDY31_RxDataNum++] = data;
    }
  }
  
  // 空闲中断（一帧数据接收完成）
  if (USART_GetITStatus(USART3, USART_IT_IDLE) == SET) {
    // 清除空闲中断标志（必须先读SR，再读DR）
    volatile uint32_t temp;
    temp = USART3->SR;  // 读SR寄存器
    temp = USART3->DR;  // 读DR寄存器
    (void)temp;         // 避免编译器警告
    
    // 添加字符串结束符
    JDY31_RxData[JDY31_RxDataNum] = '\0';
    JDY31_RxFlag = 1;
  }
}
#include "../HardWare/MYRTC.h"
#include "./Delay.h"
#include "stdlib.h"
#include "string.h"
#include "../User/main.h"

// ��ջ���������
static void Clear_BuffData(void) {
  memset(JDY31_RxData, 0, RXMAX);
  JDY31_RxDataNum = 0;
  JDY31_RxFlag = 0;
}

/**
 * @brief  获取接收到的数据（自动清除标志）
 * @param  buffer: 用于存储数据的缓冲区
 * @retval 接收到的字节数，0表示没有新数据
 */
uint8_t JDY31_GetData(char *buffer) {
  if (JDY31_RxFlag == 1) {
    // 复制数据到用户缓冲区
    uint8_t len = JDY31_RxDataNum;
    memcpy(buffer, JDY31_RxData, len);
    buffer[len] = '\0';
    
    // 自动清除标志和重置计数器
    JDY31_RxFlag = 0;
    JDY31_RxDataNum = 0;
    
    return len;  // 返回接收的字节数
  }
  return 0;  // 没有新数据
}

// ���ַ�ת��Ϊ���� (ASCII '0'-'9' ת��Ϊ 0-9)
static uint8_t charToDigit(char c) {
  if (c >= '0' && c <= '9') {
    return c - '0';
  }
  return 0;
}

// ����4λ�����ַ�Ϊ���� (���� "2025" -> 2025)
static uint16_t parse4Digit(char *str) {
  return (charToDigit(str[0]) * 1000) + (charToDigit(str[1]) * 100) +
         (charToDigit(str[2]) * 10) + charToDigit(str[3]);
}

// ����2λ�����ַ�Ϊ���� (���� "06" -> 6)
static uint8_t parse2Digit(char *str) {
  return (charToDigit(str[0]) * 10) + charToDigit(str[1]);
}

void JDY31_DataAnylize(void) {
  if (JDY31_RxFlag == 1) {
    if (strstr((char *)JDY31_RxData, "Time")) {
      char *time_pos = strstr((char *)JDY31_RxData, "Time");
      if (time_pos) {
        // �ƶ��� "Time" �ַ���֮��
        time_pos += 4; // "Time" ����Ϊ4

        // ��ȡСʱ (�� Time ��һλ�� ':' ֮��)
        char hour_str[3] = {0}; // �����λ����
        int i = 0;
        while (*time_pos != ':' && *time_pos != '\0' && i < 2) {
          hour_str[i++] = *time_pos++;
        }

        // ȷ���ҵ��� ':'
        if (*time_pos == ':') {
          time_pos++; // ���� ':'

          // ��ȡ���� (�� ':' �� ';' ֮��)
          char minute_str[3] = {0};
          i = 0;
          while (*time_pos != ';' && *time_pos != '\0' && i < 2) {
            minute_str[i++] = *time_pos++;
          }

          // ת��Ϊ���ֲ�����
          u8 hour = atoi(hour_str);
          u8 minute = atoi(minute_str);

          MyRTC_Time[3] = hour;   // ����λ�洢Сʱ
          MyRTC_Time[4] = minute; // ����λ�洢����
        }
      }
    }
    if (strstr((char *)JDY31_RxData, "Year")) {
      char *year_pos = strstr((char *)JDY31_RxData, "Year");
      if (year_pos) {
        // �ƶ��� "Year" �ַ���֮��
        year_pos += 4; // "Year" ����Ϊ4

        // ��ȡ�� (�� Year ��һλ�� ':' ֮��)
        char year_str[5] = {0}; // �����λ����
        int i = 0;
        while (*year_pos != ':' && *year_pos != '\0' && i < 4) {
          year_str[i++] = *year_pos++;
        }

        // ȷ���ҵ��˵�һ�� ':'
        if (*year_pos == ':') {
          year_pos++; // ������һ�� ':'

          // ��ȡ�� (�ӵ�һ�� ':' ���ڶ��� ':' ֮��)
          char month_str[3] = {0};
          i = 0;
          while (*year_pos != ':' && *year_pos != '\0' && i < 2) {
            month_str[i++] = *year_pos++;
          }

          // ȷ���ҵ��˵ڶ��� ':'
          if (*year_pos == ':') {
            year_pos++; // �����ڶ��� ':'

            // ��ȡ�� (�ӵڶ��� ':' �� ';' ֮��)
            char day_str[3] = {0};
            i = 0;
            while (*year_pos != ';' && *year_pos != '\0' && i < 2) {
              day_str[i++] = *year_pos++;
            }

            // ת��Ϊ���ֲ�����
            u16 year = parse4Digit(year_str) - 6;
            u8 month = parse2Digit(month_str);
            u8 day = parse2Digit(day_str);

            MyRTC_Time[0] = year;  // ��0λ�洢��
            MyRTC_Time[1] = month; // ��1λ�洢��
            MyRTC_Time[2] = day;   // ��2λ�洢��
          }
        }
      }
    }
	if (strstr((char *)JDY31_RxData, "Temp")) {
      char *temp_pos = strstr((char *)JDY31_RxData, "Temp");
      if (temp_pos) {
        // �ƶ��� "Temp" �ַ���֮��
        temp_pos += 4; // "Temp" ����Ϊ4

        // ��ȡ���ֲ��� (�� Temp ��һλ�� ';' ֮��)
        char temp_str[4] = {0}; // �����λ����
        int i = 0;
        while (*temp_pos != ';' && *temp_pos != '\0' && i < 3) {
          temp_str[i++] = *temp_pos++;
        }

        // ת��Ϊ���ֲ����浽data.flag.alarm
        int temp_value = atoi(temp_str);
        data.flag.alarm = (u8)temp_value;
      }
    }
	//JDY31_Printf("%s", JDY31_RxData);	//�ش�����

    MyRTC_SetTime();
    Delay_ms(2000);
    JDY31_RxFlag = 0;
    Clear_BuffData();
  }
}
