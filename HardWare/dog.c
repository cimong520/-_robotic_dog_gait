#include "dog.h"
#include "servo.h"
#include "delay.h"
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
	
	
