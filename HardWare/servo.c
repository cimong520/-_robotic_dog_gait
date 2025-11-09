#include "servo.h"

/*****************���絥Ƭ�����******************
											STM32
 * �ļ�			:	�������ģ��c�ļ�                   
 * �汾			: V1.0
 * ����			: 2024.9.27
 * MCU			:	STM32F103C8T6
 * �ӿ�			:	������							
 * BILIBILI	:	���絥Ƭ�����
 * CSDN			:	���絥Ƭ�����
 * ����			:	����

**********************BEGIN***********************/


void Servo_Init(void)
{
	// 使能定时器时钟
	RCC_APB1PeriphClockCmd(SERVO_TIM_CLK, ENABLE);
	
	// 使能GPIO时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	// GPIO初始化结构体
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;  // 复用推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	
	// 初始化舵机1引脚
	GPIO_InitStructure.GPIO_Pin = SERVO1_GPIO_PIN;
	GPIO_Init(SERVO1_GPIO_PORT, &GPIO_InitStructure);
	
	// 初始化舵机2引脚
	GPIO_InitStructure.GPIO_Pin = SERVO2_GPIO_PIN;
	GPIO_Init(SERVO2_GPIO_PORT, &GPIO_InitStructure);
	
	// 初始化舵机3引脚
	GPIO_InitStructure.GPIO_Pin = SERVO3_GPIO_PIN;
	GPIO_Init(SERVO3_GPIO_PORT, &GPIO_InitStructure);
	
	// 初始化舵机4引脚
	GPIO_InitStructure.GPIO_Pin = SERVO4_GPIO_PIN;
	GPIO_Init(SERVO4_GPIO_PORT, &GPIO_InitStructure);
	
	// 配置定时器内部时钟
	TIM_InternalClockConfig(SERVO_TIM);
	
	// 配置时基单元
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStructure.TIM_Period = SERVO_PWM_PERIOD - 1;      // ARR
	TIM_TimeBaseInitStructure.TIM_Prescaler = SERVO_PWM_PRESCALER - 1; // PSC
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(SERVO_TIM, &TIM_TimeBaseInitStructure);
	
	// 配置PWM输出通道（4个通道使用相同配置）
	TIM_OCInitTypeDef TIM_OCInitStructure;
	TIM_OCStructInit(&TIM_OCInitStructure);
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse = 1500;  // 初始中位90度
	
	// 初始化4个通道
	TIM_OC1Init(SERVO_TIM, &TIM_OCInitStructure);  // 通道1 - 舵机1
	TIM_OC2Init(SERVO_TIM, &TIM_OCInitStructure);  // 通道2 - 舵机2
	TIM_OC3Init(SERVO_TIM, &TIM_OCInitStructure);  // 通道3 - 舵机3
	TIM_OC4Init(SERVO_TIM, &TIM_OCInitStructure);  // 通道4 - 舵机4
	
	// 使能定时器
	TIM_Cmd(SERVO_TIM, ENABLE);
}	

/**
 * @brief 舵机1角度设置
 * @param Angle 角度值，范围0-180度
 */
void Servo1_SetAngle(float Angle)
{
	// 限制角度范围
	if(Angle < 0) Angle = 0;
	if(Angle > 180) Angle = 180;
	
	// 计算PWM脉宽
	uint16_t pwm = (uint16_t)(Angle / 180.0f * (SERVO_PWM_MAX - SERVO_PWM_MIN) + SERVO_PWM_MIN);
	
	// 设置通道1的CCR值
	TIM_SetCompare1(SERVO_TIM, pwm);
}

/**
 * @brief 舵机2角度设置
 * @param Angle 角度值，范围0-180度
 */
void Servo2_SetAngle(float Angle)
{
	if(Angle < 0) Angle = 0;
	if(Angle > 180) Angle = 180;
	
	uint16_t pwm = (uint16_t)(Angle / 180.0f * (SERVO_PWM_MAX - SERVO_PWM_MIN) + SERVO_PWM_MIN);
	TIM_SetCompare2(SERVO_TIM, pwm);
}

/**
 * @brief 舵机3角度设置
 * @param Angle 角度值，范围0-180度
 */
void Servo3_SetAngle(float Angle)
{
	if(Angle < 0) Angle = 0;
	if(Angle > 180) Angle = 180;
	
	uint16_t pwm = (uint16_t)(Angle / 180.0f * (SERVO_PWM_MAX - SERVO_PWM_MIN) + SERVO_PWM_MIN);
	TIM_SetCompare3(SERVO_TIM, pwm);
}

/**
 * @brief 舵机4角度设置
 * @param Angle 角度值，范围0-180度
 */
void Servo4_SetAngle(float Angle)
{
	if(Angle < 0) Angle = 0;
	if(Angle > 180) Angle = 180;
	
	uint16_t pwm = (uint16_t)(Angle / 180.0f * (SERVO_PWM_MAX - SERVO_PWM_MIN) + SERVO_PWM_MIN);
	TIM_SetCompare4(SERVO_TIM, pwm);
}

/**
 * @brief 同时设置所有舵机角度
 * @param Angle1-4 各舵机角度值，范围0-180度
 */
void Servo_SetAllAngles(float Angle1, float Angle2, float Angle3, float Angle4)
{
	Servo1_SetAngle(Angle1);
	Servo2_SetAngle(Angle2);
	Servo3_SetAngle(Angle3);
	Servo4_SetAngle(Angle4);
}
/**
 * @brief 前面两条腿控制
 * @param 舵机1角度参数
 * @param 舵机2角度参数
 * @return 
 * @example 
 */
void Forelegs(float Angle1, float Angle2)
{
	Servo1_SetAngle(Angle1);
	Servo2_SetAngle(Angle2);
}
/**
 * @brief 后面两条腿控制
 * @param 舵机3角度参数
 * @param 舵机4角度参数
 * @return 
 * @example 
 */
void Hindlegs(float Angle1, float Angle2)
{
	Servo3_SetAngle(Angle1);
	Servo4_SetAngle(Angle2);
}
/**
 * @brief 兼容旧代码 - 控制舵机1
 */
void Servo_SetAngle(float Angle)
{
	Servo1_SetAngle(Angle);
}

/**
 * @brief 兼容旧代码 - PWM设置
 */
void PWM_SetCompare3(uint16_t Compare)
{
	TIM_SetCompare1(SERVO_TIM, Compare);
}
/**
 * @brief 兼容旧代码 - PWM设置
 */
void Servo_Test(void)
{
	float angle[4] = {0};  // 舵机角度
	for(int i = 0;i<4;i++){
				angle[i]+= 30;
		}
		Servo_SetAllAngles(angle[0],angle[1],angle[2],angle[3]);
		if(angle[0] >=180){
			for(int i = 0;i<4;i++){
				angle[i] = 0;
			}
			Servo_SetAllAngles(angle[0],angle[1],angle[2],angle[3]);
		}
}


