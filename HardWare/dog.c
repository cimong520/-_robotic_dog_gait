#include "dog.h"
#include "servo.h"
#include "delay.h"
#include "../HardWare/OLED.h"
#include <string.h>  // strcmp 函数

// ==================== 命令表 ====================
// CommandCmd 已在 dog.h 中定义，这里直接使用

const CommandCmd cmd_table[] = {
	{"0" , 0},{"stop",0 },{"停止" ,  0},
	{"1" , 1},{"shake",1},{"摇手" ,  1},
	{"2" , 2},{"forward",2},{"前进", 2},
	{"3" , 3},{"back", 3 },{"后退" , 3},
	{"4" , 4},{"right", 4},{"右转" , 4},
	{"5" , 5},{"left", 5},{"左转" , 5},
};
//命令解析函数
uint8_t Dog_ParseCommand(char *cmd){
	for(int i = 0; i < (sizeof(cmd_table) / sizeof(cmd_table[0])); i++){  // 除法，不是减法！
		if(strcmp(cmd, cmd_table[i].command) == 0){
			return cmd_table[i].state;
		}
	}
	return 0xFF;//无效命令;
}
// ==================== 状态机相关变量 ====================
uint8_t dog_state = 0;           // 当前状态：0=停止, 1=摇手, 2=前进, 3=后退, 4=右转, 5=左转
static uint8_t step_index = 0;   // 当前步骤索引
static uint32_t last_step_time = 0;  // 上次执行步骤的时间
static const uint16_t step_delay = 100;  // 每步延时（ms）

// 动作参数
static const float stand = 90.0f;
static const float step = 40.0f;  // 步幅（正常值）
/**
 * @brief վ��
 * @param 
 */
void Stand (void){
	Servo_SetAllAngles(90, 90, 90,90);
}
/**
 * @brief ſ��
 * @param 
 */
void Down (void){
	Servo_SetAllAngles(155, 10, 170,10);
}
/**
 * @brief 前进 - 对角步态
 * @param 无
 * 
 * 舵机布局和角度规律：
 *   舵机1(右前)：增大向前，减小向后
 *   舵机2(左前)：减小向前，增大向后
 *   舵机3(左后)：减小向前，增大向后
 *   舵机4(右后)：增大向前，减小向后
 * 
 * 对角步态：右前+左后同时，左前+右后同时
 */
void March(void)
{
	float stand = 90;      // 站立角度
	float step = 40;       // 步幅
	uint16_t t = 100;      // 延时
	
	
		// 步骤1：站立姿态
		Servo_SetAllAngles(stand, stand, stand, stand);
		Delay_ms(t);
		
		// 步骤2：右前+左后向前迈，左前+右后向后推
		// 右前增大=向前，左前增大=向后，左后减小=向前，右后增大=向后
		Servo_SetAllAngles(
			stand + step,  // 右前向前
			stand ,  // 左前不动
			stand - step,  // 左后向前
			stand    // 右后不动
		);
		Delay_ms(t);
		
		// 步骤3：左前和右后向后
		Servo_SetAllAngles(
			stand + step,  // 右前向前
			stand + step,  // 左前向后
			stand - step,  // 左后向前
			stand - step   // 右后向后
		);
		Delay_ms(t);
		// 步骤4：右前和左后垂直
		Servo_SetAllAngles(
			stand,  // 右前垂直
			stand + step,  // 左前向后
			stand ,  // 左后垂直
			stand - step   // 右后向后
		);
		Delay_ms(t);
		// 步骤5：左前和右后垂直
		Servo_SetAllAngles(
			stand,  // 右前垂直
			stand ,  // 左前垂直
			stand ,  // 左后垂直
			stand - step   // 右后垂直
		);
		Delay_ms(t);
		// 步骤6：左前和右后向前
		Servo_SetAllAngles(
			stand ,  // 右前垂直
			stand - step,  // 左前向前
			stand ,  // 左后垂直
			stand + step   // 右后向前
		);
		Delay_ms(t);
		// 步骤7：右前和左后向后
		Servo_SetAllAngles(
			stand - step,  // 右前向后
			stand - step,  // 左前向前
			stand + step,  // 左后向后
			stand + step   // 右后向前
		);
		Delay_ms(t);
		// 步骤8：右前和左后垂直
		Servo_SetAllAngles(
			stand ,  // 右前垂直
			stand - step,  // 左前向前
			stand ,  // 左后垂直
			stand + step   // 右后向前
		);
		Delay_ms(t);
		// 步骤9：左前和右后垂直
		Servo_SetAllAngles(
			stand ,  // 右前垂直
			stand ,  // 左前垂直
			stand ,  // 左后垂直
			stand    // 右后垂直
		);
		Delay_ms(t);
	
}

/**
 * @brief 先后走
 * @param 
 */
void Back (void){
	float stand = 90;      // 站立角度
	float step = 40;       // 步幅
	uint16_t t = 100;      // 延时
	
		// 步骤9：左前和右后垂直
		Servo_SetAllAngles(
			stand ,  // 右前垂直
			stand ,  // 左前垂直
			stand ,  // 左后垂直
			stand    // 右后垂直
		);
		Delay_ms(t);
		Delay_ms(t);
		// 步骤8：右前和左后垂直
		Servo_SetAllAngles(
			stand ,  // 右前垂直
			stand - step,  // 左前向前
			stand ,  // 左后垂直
			stand + step   // 右后向前
		);
		Delay_ms(t);
		// 步骤7：右前和左后向后
		Servo_SetAllAngles(
			stand - step,  // 右前向后
			stand - step,  // 左前向前
			stand + step,  // 左后向后
			stand + step   // 右后向前
		);
		Delay_ms(t);
		// 步骤6：左前和右后向前
		Servo_SetAllAngles(
			stand ,  // 右前垂直
			stand - step,  // 左前向前
			stand ,  // 左后垂直
			stand + step   // 右后向前
		);
		Delay_ms(t);
		// 步骤5：左前和右后垂直
		Servo_SetAllAngles(
			stand,  // 右前垂直
			stand ,  // 左前垂直
			stand ,  // 左后垂直
			stand - step   // 右后垂直
		);
		Delay_ms(t);
		// 步骤4：右前和左后垂直
		Servo_SetAllAngles(
			stand,  // 右前垂直
			stand + step,  // 左前向后
			stand ,  // 左后垂直
			stand - step   // 右后向后
		);
		Delay_ms(t);
		// 步骤3：左前和右后向后
		Servo_SetAllAngles(
			stand + step,  // 右前向前
			stand + step,  // 左前向后
			stand - step,  // 左后向前
			stand - step   // 右后向后
		);
		Delay_ms(t);
		// 步骤2：右前+左后向前迈，左前+右后向后推
		// 右前增大=向前，左前增大=向后，左后减小=向前，右后增大=向后
		Servo_SetAllAngles(
			stand + step,  // 右前向前
			stand ,  // 左前不动
			stand - step,  // 左后向前
			stand    // 右后不动
		);
		Delay_ms(t);
		// 步骤1：站立姿态
		Servo_SetAllAngles(stand, stand, stand, stand);
		Delay_ms(t);
	
	
}

/**
 * @brief 右转
 * @param task_func 
 */
void Turn_Right (void){
	float stand = 90;      // 站立角度
	float step = 40;       // 步幅
	uint16_t t = 100;      // 延时
	// 步骤1：站立姿态
	Servo_SetAllAngles(stand, stand, stand, stand);
	Delay_ms(t);
	// 步骤2：右前向后，左后向前
	Servo_SetAllAngles(
		stand - step,  // 右前向后
		stand ,  		// 左前垂直
		stand - step,  // 左后向前
		stand    	// 右后垂直
	);
	Delay_ms(t);
	// 步骤3：左前向后，右后向前
	Servo_SetAllAngles(
		stand - step,  // 右前向后
		stand + step,  	// 左前向后
		stand - step,  // 左后向前
		stand + step   	// 右后向前
	);
	Delay_ms(t);
	// 步骤4：右前垂直，左后垂直
	Servo_SetAllAngles(
		stand ,  // 右前垂直
		stand + step,  	// 左前向后
		stand ,  // 左后垂直
		stand + step   	// 右后向前
	);
	Delay_ms(t);
	// 步骤5：左前垂直，右后垂直
	Servo_SetAllAngles(
		stand ,  // 右前垂直
		stand ,  	// 左前垂直
		stand ,  // 左后垂直
		stand    	// 右后垂直
	);
	Delay_ms(t);
}
/**
 * @brief 左转
 * @param task_func 
 */
void Turn_Left (void){
	float stand = 90;      // 站立角度
	float step = 40;       // 步幅
	uint16_t t = 100;      // 延时
// 步骤5：左前垂直，右后垂直
	Servo_SetAllAngles(
		stand ,  // 右前垂直
		stand ,  	// 左前垂直
		stand ,  // 左后垂直
		stand    	// 右后垂直
	);
	Delay_ms(t);
	// 步骤4：右前垂直，左后垂直
	Servo_SetAllAngles(
		stand ,  // 右前垂直
		stand + step,  	// 左前向后
		stand ,  // 左后垂直
		stand + step   	// 右后向前
	);
	Delay_ms(t);
	// 步骤3：左前向后，右后向前
	Servo_SetAllAngles(
		stand - step,  // 右前向后
		stand + step,  	// 左前向后
		stand - step,  // 左后向前
		stand + step   	// 右后向前
	);
	Delay_ms(t);
	// 步骤2：右前向后，左后向前
	Servo_SetAllAngles(
		stand - step,  // 右前向后
		stand ,  		// 左前垂直
		stand - step,  // 左后向前
		stand    	// 右后垂直
	);
	Delay_ms(t);
	// 步骤1：站立姿态
	Servo_SetAllAngles(stand, stand, stand, stand);
	Delay_ms(t);
}
/**
 * @brief 摇摆
 * @param task_func 
 */
void Wiggle (void){
	float stand = 90;      // 站立角度
	float step = 50;       // 步幅
	uint16_t t = 200;      // 延时
	// 步骤1：站立姿态
	Servo_SetAllAngles(stand, stand, stand, stand);
	Delay_ms(t);
	// 步骤2：四条腿向前
	Servo_SetAllAngles(stand+step, stand-step, stand-step, stand+step);
	Delay_ms(t);
	// 步骤3：站立姿态
	Servo_SetAllAngles(stand, stand, stand, stand);
	Delay_ms(t);
	// 步骤4：四条腿向后
	Servo_SetAllAngles(stand-step, stand+step, stand+step, stand-step);
	Delay_ms(t);
	// 步骤5：站立姿态
	Servo_SetAllAngles(stand, stand, stand, stand);
	Delay_ms(t);
}
/**
 * @brief 摇腿1
 * @param 摇摆的范围可以为正负
 * @param 摇摆次数
 */
void Shake_Leg1(int8_t angle,uint8_t time){
	float stand = 90;      // 站立角度
	uint16_t t = 200;      // 延时
	Stand ();
	for(;time>0;time--){
		Servo1_SetAngle(stand+angle);
		Delay_ms(t);
		Servo1_SetAngle(stand);
		Delay_ms(t);
	}
}
	
	

// ==================== 状态机函数 ====================

/**
 * @brief 设置小狗状态
 * @param state 目标状态
 */
void Dog_SetState(uint8_t state)
{
	if (dog_state != state)
	{
		dog_state = state;
		step_index = 0;  // 重置步骤索引
		
		// 如果切换到停止状态，立即站立
		if (state == 0 || state == 1)
		{
			Stand();
		}
	}
}

/**
 * @brief 获取系统时间（毫秒）
 * @note 需要在项目中实现，这里使用简单的计数器
 */
static uint32_t GetTick(void)
{
	// 这里需要返回系统运行时间（毫秒）
	// 可以使用 SysTick 或其他定时器
	// 临时方案：使用外部定义的函数
	extern uint32_t Task_GetSystemTime(void);
	return Task_GetSystemTime();
}

/**
 * @brief 前进状态机（非阻塞）
 */
static void March_StateMachine(void)
{
	uint32_t current_time = GetTick();
	
	// 检查是否到达执行时间
	if (current_time - last_step_time < step_delay)
	{
		return;  // 还没到时间，直接返回
	}
	
	last_step_time = current_time;
	
	// 执行对应步骤
	switch(step_index)
	{
		case 0:
			Servo_SetAllAngles(stand, stand, stand, stand);
			break;
		case 1:
			Servo_SetAllAngles(stand + step, stand, stand - step, stand);
			break;
		case 2:
			Servo_SetAllAngles(stand + step, stand + step, stand - step, stand - step);
			break;
		case 3:
			Servo_SetAllAngles(stand, stand + step, stand, stand - step);
			break;
		case 4:
			Servo_SetAllAngles(stand, stand, stand, stand - step);
			break;
		case 5:
			Servo_SetAllAngles(stand, stand - step, stand, stand + step);
			break;
		case 6:
			Servo_SetAllAngles(stand - step, stand - step, stand + step, stand + step);
			break;
		case 7:
			Servo_SetAllAngles(stand, stand - step, stand, stand + step);
			break;
		case 8:
			Servo_SetAllAngles(stand, stand, stand, stand);
			step_index = 0;  // 循环回到第一步
			break;
		default:
			step_index = 0;
			break;
	}
	
	if (step_index >= 8)
	{
		step_index = 0;  // 循环
	}
	else
	{
		step_index++;
	}
}

/**
 * @brief 后退状态机（非阻塞）
 */
static void Back_StateMachine(void)
{
	uint32_t current_time = GetTick();
	
	if (current_time - last_step_time < step_delay)
	{
		return;
	}
	
	last_step_time = current_time;
	
	// 后退是前进的反向
	switch(step_index)
	{
		case 0:
			Servo_SetAllAngles(stand, stand, stand, stand);
			break;
		case 1:
			Servo_SetAllAngles(stand, stand - step, stand, stand + step);
			break;
		case 2:
			Servo_SetAllAngles(stand - step, stand - step, stand + step, stand + step);
			break;
		case 3:
			Servo_SetAllAngles(stand, stand - step, stand, stand + step);
			break;
		case 4:
			Servo_SetAllAngles(stand, stand, stand, stand - step);
			break;
		case 5:
			Servo_SetAllAngles(stand, stand + step, stand, stand - step);
			break;
		case 6:
			Servo_SetAllAngles(stand + step, stand + step, stand - step, stand - step);
			break;
		case 7:
			Servo_SetAllAngles(stand + step, stand, stand - step, stand);
			break;
		case 8:
			Servo_SetAllAngles(stand, stand, stand, stand);
			step_index = 0;
			return;
	}
	
	step_index++;
}

/**
 * @brief 右转状态机（非阻塞）
 */
static void TurnRight_StateMachine(void)
{
	uint32_t current_time = GetTick();
	
	if (current_time - last_step_time < step_delay)
	{
		return;
	}
	
	last_step_time = current_time;
	
	switch(step_index)
	{
		case 0:
			Servo_SetAllAngles(stand, stand, stand, stand);
			break;
		case 1:
			Servo_SetAllAngles(stand - step, stand, stand - step, stand);
			break;
		case 2:
			Servo_SetAllAngles(stand - step, stand + step, stand - step, stand + step);
			break;
		case 3:
			Servo_SetAllAngles(stand, stand + step, stand, stand + step);
			break;
		case 4:
			Servo_SetAllAngles(stand, stand, stand, stand);
			step_index = 0;
			return;
	}
	
	step_index++;
}

/**
 * @brief 左转状态机（非阻塞）
 */
static void TurnLeft_StateMachine(void)
{
	uint32_t current_time = GetTick();
	
	if (current_time - last_step_time < step_delay)
	{
		return;
	}
	
	last_step_time = current_time;
	
	switch(step_index)
	{
		case 0:
			Servo_SetAllAngles(stand, stand, stand, stand);
			break;
		case 1:
			Servo_SetAllAngles(stand, stand + step, stand, stand + step);
			break;
		case 2:
			Servo_SetAllAngles(stand - step, stand + step, stand - step, stand + step);
			break;
		case 3:
			Servo_SetAllAngles(stand - step, stand, stand - step, stand);
			break;
		case 4:
			Servo_SetAllAngles(stand, stand, stand, stand);
			step_index = 0;
			return;
	}
	
	step_index++;
}

/**
 * @brief 摇手状态机（非阻塞）
 */
static void Shake_StateMachine(void)
{
	static uint8_t shake_count = 0;
	uint32_t current_time = GetTick();
	
	if (current_time - last_step_time < 200)  // 摇手慢一点
	{
		return;
	}
	
	last_step_time = current_time;
	
	if (step_index == 0)
	{
		Servo1_SetAngle(stand + 40);
		step_index = 1;
	}
	else
	{
		Servo1_SetAngle(stand);
		step_index = 0;
		shake_count++;
		
		// 摇3次后停止
		if (shake_count >= 3)
		{
			shake_count = 0;
			dog_state = 0;  // 切换到停止状态
		}
	}
}

/**
 * @brief 静止表情
 */
void still_expression (void)
{
	uint32_t current_time = GetTick();
	if(current_time - last_step_time <500 ){
		return;
	}
	last_step_time = current_time;
	step_index++;
	if((step_index%4) == 1){
		OLED_ShowImage(0,0,128,64,biao2);
		OLED_Update();
	}
	else if((step_index%4) ==2){
		OLED_ShowImage(0,0,128,64,biao3);
		OLED_Update();
	}
	else if((step_index%4) ==3){
		OLED_ShowImage(0,0,128,64,biao8);
		OLED_Update();
	}
	else if((step_index%4) == 0){
		OLED_ShowImage(0,0,128,64,biao3);
		OLED_Update();
	}
	
}

/**
 * @brief 状态机主函数（在主循环中调用）
 */
void Dog_StateMachine(void)
{
	switch(dog_state)
	{
		case 0:  // 停止
			// 什么都不做，保持站立
			still_expression();
			break;
			
		case 1:  // 摇手
			Shake_StateMachine();
			break;
			
		case 2:  // 前进
			March_StateMachine();
			break;
			
		case 3:  // 后退
			Back_StateMachine();
			break;
			
		case 4:  // 右转
			TurnRight_StateMachine();
			break;
			
		case 5:  // 左转
			TurnLeft_StateMachine();
			break;
			
		default:
			
			dog_state = 0;  // 未知状态，切换到停止
			break;
	}
}
