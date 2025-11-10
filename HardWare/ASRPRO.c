#include "ASRPRO.h"
#include <stdbool.h>

/*************************************************************************
 * 项目: ASR-PRO语音识别模块驱动
 * 版本: V1.0
 * 日期: 2025.11.9
 * MCU: STM32F103C8T6
 * 接口: USART2 (PA2-TX, PA3-RX)
 * 波特率: 115200
 * 说明: 移植自usart3，适配串口2用于ASR-PRO语音模块
 *************************************************************************/

// 接收缓冲区
char ASRPRO_RxPacket[20];
uint8_t ASRPRO_RxFlag = 0;

// 发送缓冲区
static int Send_buf[10] = {0};

/**
 * @brief  初始化USART2用于ASR-PRO语音模块
 * @param  无
 * @retval 无
 */
void ASRPRO_Init(void)
{
	// 使能时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);
	
	// 配置GPIO
	GPIO_InitTypeDef GPIO_InitStructure;
	
	// USART2_TX - PA2 (复用推挽输出)
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	// USART2_RX - PA3 (浮空输入)
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	// 配置USART2
	USART_InitTypeDef USART_InitStructure;
	USART_InitStructure.USART_BaudRate = 38400;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_Parity = USART_Parity_No;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	USART_Init(USART2, &USART_InitStructure);
	
	// 使能接收中断
	USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);
	
	// 配置NVIC
	// 注意：NVIC_PriorityGroupConfig 已在 Serial.c 中设置为 NVIC_PriorityGroup_2
	// 整个系统只需设置一次，这里直接配置中断优先级即可
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 3;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	
	// 使能USART2
	USART_Cmd(USART2, ENABLE);
}

/**
 * @brief  获取接收到的字符串
 * @param  str: 用于存储接收数据的字符串指针
 * @retval 1-接收到新数据, 0-没有新数据
 * @note   调用后会自动清除接收标志
 */
uint8_t ASRPRO_GetString(char *str)
{
	if (ASRPRO_RxFlag == 1)
	{
		uint8_t i = 0;
		while (ASRPRO_RxPacket[i] != '\0' && i < 20)
		{
			str[i] = ASRPRO_RxPacket[i];
			i++;
		}
		str[i] = '\0';
		ASRPRO_RxFlag = 0;  // 清除标志
		return 1;
	}
	return 0;
}

/**
 * @brief  获取接收到的整数
 * @param  num: 用于存储转换后整数的指针
 * @retval 1-接收到新数据, 0-没有新数据
 * @note   调用后会自动清除接收标志，使用atoi转换
 */
uint8_t ASRPRO_GetNumber(int *num)
{
	if (ASRPRO_RxFlag == 1)
	{
		*num = 0;
		uint8_t i = 0;
		int sign = 1;
		
		// 处理负号
		if (ASRPRO_RxPacket[0] == '-')
		{
			sign = -1;
			i = 1;
		}
		
		// 转换数字
		while (ASRPRO_RxPacket[i] >= '0' && ASRPRO_RxPacket[i] <= '9')
		{
			*num = *num * 10 + (ASRPRO_RxPacket[i] - '0');
			i++;
		}
		*num *= sign;
		
		ASRPRO_RxFlag = 0;  // 清除标志
		return 1;
	}
	return 0;
}

/**
 * @brief  发送单个字节
 * @param  Data: 要发送的字节
 * @retval 无
 */
void ASRPRO_SendByte(uint8_t Data)
{
	while(USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET);
	USART_SendData(USART2, Data);
	while(USART_GetFlagStatus(USART2, USART_FLAG_TC) == RESET);
}

/**
 * @brief  发送命令（带帧头帧尾）
 * @param  len: 数据长度
 * @retval 无
 */
void ASRPRO_SendCmd(int len)
{
	int i = 0;
	
	ASRPRO_SendByte(0xAA);  // 帧头
	ASRPRO_SendByte(0x55);
	
	for(i = 0; i < len; i++)
	{
		ASRPRO_SendByte(Send_buf[i]);
	}
	
	ASRPRO_SendByte(0x55);  // 帧尾
	ASRPRO_SendByte(0xAA);
}

/**
 * @brief  发送3个参数的命令
 * @param  dat1, dat2, dat3: 要发送的数据
 * @retval 无
 */
void ASRPRO_SendCMD1(int dat1, int dat2, int dat3)
{
	Send_buf[0] = (int)(dat1);
	Send_buf[1] = (int)(dat2);
	Send_buf[2] = (int)(dat3);
	
	ASRPRO_SendCmd(3);
}

/**
 * @brief  发送2个参数的命令
 * @param  dat1, dat2: 要发送的数据
 * @retval 无
 */
void ASRPRO_SendCMD2(int dat1, int dat2)
{
	Send_buf[0] = (int)(dat1);
	Send_buf[1] = (int)(dat2);
	
	ASRPRO_SendCmd(2);
}

/**
 * @brief  USART2中断处理函数
 * @param  无
 * @retval 无
 * @note   接收格式: 
 *         1. 单字节16进制数据（0x01, 0x02等）→ 转换为 "01", "02"
 *         2. 字符串数据（以\r\n结尾）→ 直接存储字符串
 */
void USART2_IRQHandler(void)
{
	static uint8_t RxState = 0;      // 0=等待, 1=接收中, 2=收到\r
	static uint8_t pRxPacket = 0;
	static uint32_t lastRxTime = 0;  // 用于超时判断
	
	if (USART_GetITStatus(USART2, USART_IT_RXNE) == SET)
	{
		uint8_t RxData = USART_ReceiveData(USART2);
		
		// 调试：显示所有接收到的原始字节（16进制）
		extern void Serial_SendString(char *String);
		Serial_SendString("[0x");
		// 转换为16进制字符串
		char hex[3];
		uint8_t high = (RxData >> 4);
		uint8_t low = (RxData & 0x0F);
		hex[0] = high > 9 ? high - 10 + 'A' : high + '0';
		hex[1] = low > 9 ? low - 10 + 'A' : low + '0';
		hex[2] = '\0';
		Serial_SendString(hex);
		Serial_SendString("] ");
		
		if (RxState == 0)
		{
			// 等待接收数据
			if (ASRPRO_RxFlag == 0)
			{
				// 不过滤任何数据，全部处理
				
				// 判断是单字节数字还是字符串
				if (RxData < 0x20)  // 控制字符（0x01-0x1F），认为是单字节数字
				{
					// 单字节数字模式：转换为字符串 "01", "02"
					ASRPRO_RxPacket[0] = (RxData / 10) + '0';
					ASRPRO_RxPacket[1] = (RxData % 10) + '0';
					ASRPRO_RxPacket[2] = '\0';
					ASRPRO_RxFlag = 1;
				}
				else  // 可打印字符，认为是字符串
				{
					// 字符串模式：开始接收
					RxState = 1;
					pRxPacket = 0;
					ASRPRO_RxPacket[pRxPacket] = RxData;
					pRxPacket++;
				}
			}
		}
		else if (RxState == 1)
		{
			// 接收字符串中
			if (RxData == '\r')
			{
				RxState = 2;  // 收到\r，等待\n
			}
			else
			{
				if (pRxPacket < 19)  // 防止溢出
				{
					ASRPRO_RxPacket[pRxPacket] = RxData;
					pRxPacket++;
				}
				else
				{
					// 缓冲区满，重置
					RxState = 0;
					pRxPacket = 0;
				}
			}
		}
		else if (RxState == 2)
		{
			// 等待\n
			if (RxData == '\n')
			{
				// 接收完成
				RxState = 0;
				ASRPRO_RxPacket[pRxPacket] = '\0';
				ASRPRO_RxFlag = 1;
			}
			else
			{
				// 不是\n，继续接收
				RxState = 1;
				if (pRxPacket < 19)
				{
					ASRPRO_RxPacket[pRxPacket] = '\r';
					pRxPacket++;
					if (pRxPacket < 19)
					{
						ASRPRO_RxPacket[pRxPacket] = RxData;
						pRxPacket++;
					}
				}
			}
		}
		
		USART_ClearITPendingBit(USART2, USART_IT_RXNE);
	}
}
