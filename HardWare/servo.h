#ifndef __SERVO_H
#define	__SERVO_H
#include "stm32f10x.h"
#include "delay.h"
#include "sys.h"

/*****************���絥Ƭ�����******************
											STM32
 * �ļ�			:	�����������h�ļ�                   
 * �汾			: V1.0
 * ����			: 2024.9.27
 * MCU			:	STM32F103C8T6
 * �ӿ�			:	������							
 * BILIBILI	:	���絥Ƭ�����
 * CSDN			:	���絥Ƭ�����
 * ����			:	����

**********************BEGIN***********************/


/***************�����Լ��������****************/
// SERVO��� GPIO�궨��

/*************定时器配置宏定义*************/
// 定时器选择（可选TIM2/TIM3/TIM4/TIM5）
#define SERVO_TIM                   TIM3
#define SERVO_TIM_CLK               RCC_APB1Periph_TIM3
#define SERVO_TIM_IRQn              TIM3_IRQn

/*************舵机引脚定义*************/
// 舵机1 - 通道1
#define SERVO1_GPIO_PORT    GPIOA
#define SERVO1_GPIO_PIN     GPIO_Pin_6  // PA6 - TIM3_CH1

// 舵机2 - 通道2
#define SERVO2_GPIO_PORT    GPIOA
#define SERVO2_GPIO_PIN     GPIO_Pin_7  // PA7 - TIM3_CH2

// 舵机3 - 通道3
#define SERVO3_GPIO_PORT    GPIOB
#define SERVO3_GPIO_PIN     GPIO_Pin_0  // PB0 - TIM3_CH3

// 舵机4 - 通道4
#define SERVO4_GPIO_PORT    GPIOB
#define SERVO4_GPIO_PIN     GPIO_Pin_1  // PB1 - TIM3_CH4

/*************PWM参数配置*************/
#define SERVO_PWM_PERIOD    20000   // PWM周期 20ms (50Hz)
#define SERVO_PWM_PRESCALER 72      // 预分频器 (72MHz/72 = 1MHz)
#define SERVO_PWM_MIN       500     // 最小脉宽 0.5ms (0度)
#define SERVO_PWM_MAX       2500    // 最大脉宽 2.5ms (180度)

/*************角度范围配置*************/
#define SERVO_ANGLE_MIN     0       // 最小角度
#define SERVO_ANGLE_MAX     180     // 最大角度（可改为270或其他）

/*********************END**********************/

// 初始化函数
void Servo_Init(void);

// 单个舵机角度控制（0-180度）
void Servo1_SetAngle(float Angle);
void Servo2_SetAngle(float Angle);
void Servo3_SetAngle(float Angle);
void Servo4_SetAngle(float Angle);

// 所有舵机同时设置
void Servo_SetAllAngles(float Angle1, float Angle2, float Angle3, float Angle4);
//前腿和后腿控制
void Forelegs(float Angle1, float Angle2);
void Hindlegs(float Angle1, float Angle2);

// 兼容旧代码
void Servo_SetAngle(float Angle);  // 控制舵机1
void PWM_SetCompare3(uint16_t Compare);  // 兼容函数

void Servo_Test(void);


#endif



