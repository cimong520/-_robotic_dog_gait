/**
 * 4个舵机控制示例代码
 * 
 * 硬件连接：
 *   舵机1信号线 → PA6 (TIM3_CH1)
 *   舵机2信号线 → PA7 (TIM3_CH2)
 *   舵机3信号线 → PB0 (TIM3_CH3)
 *   舵机4信号线 → PB1 (TIM3_CH4)
 *   所有舵机电源 → 5V独立电源
 *   所有舵机地线 → GND（与STM32共地）
 */

#include "../HardWare/servo.h"
#include "../HardWare/Serial.h"
#include "../System/Delay.h"

/**
 * @brief 示例1：单独控制每个舵机
 */
void Example1_IndividualControl(void)
{
    Serial_SendString("\r\n=== 示例1：单独控制 ===\r\n");
    
    // 舵机1转到0度
    Serial_SendString("舵机1 → 0度\r\n");
    Servo1_SetAngle(0);
    Delay_ms(1000);
    
    // 舵机2转到45度
    Serial_SendString("舵机2 → 45度\r\n");
    Servo2_SetAngle(45);
    Delay_ms(1000);
    
    // 舵机3转到90度
    Serial_SendString("舵机3 → 90度\r\n");
    Servo3_SetAngle(90);
    Delay_ms(1000);
    
    // 舵机4转到180度
    Serial_SendString("舵机4 → 180度\r\n");
    Servo4_SetAngle(180);
    Delay_ms(1000);
}

/**
 * @brief 示例2：同时控制所有舵机
 */
void Example2_SimultaneousControl(void)
{
    Serial_SendString("\r\n=== 示例2：同时控制 ===\r\n");
    
    // 所有舵机同时转到90度（中位）
    Serial_SendString("所有舵机 → 90度\r\n");
    Servo_SetAllAngles(90, 90, 90, 90);
    Delay_ms(2000);
    
    // 所有舵机同时转到不同角度
    Serial_SendString("舵机1-4 → 0, 60, 120, 180度\r\n");
    Servo_SetAllAngles(0, 60, 120, 180);
    Delay_ms(2000);
}

/**
 * @brief 示例3：波浪动作
 */
void Example3_WaveMotion(void)
{
    Serial_SendString("\r\n=== 示例3：波浪动作 ===\r\n");
    
    for(int i = 0; i < 3; i++)
    {
        // 依次转动
        Servo1_SetAngle(180);
        Delay_ms(200);
        Servo2_SetAngle(180);
        Delay_ms(200);
        Servo3_SetAngle(180);
        Delay_ms(200);
        Servo4_SetAngle(180);
        Delay_ms(200);
        
        // 依次复位
        Servo1_SetAngle(0);
        Delay_ms(200);
        Servo2_SetAngle(0);
        Delay_ms(200);
        Servo3_SetAngle(0);
        Delay_ms(200);
        Servo4_SetAngle(0);
        Delay_ms(200);
    }
}

/**
 * @brief 示例4：扫描动作
 */
void Example4_ScanMotion(void)
{
    Serial_SendString("\r\n=== 示例4：扫描动作 ===\r\n");
    
    // 从0度扫描到180度
    for(float angle = 0; angle <= 180; angle += 10)
    {
        Servo_SetAllAngles(angle, angle, angle, angle);
        Delay_ms(100);
    }
    
    // 从180度扫描回0度
    for(float angle = 180; angle >= 0; angle -= 10)
    {
        Servo_SetAllAngles(angle, angle, angle, angle);
        Delay_ms(100);
    }
}

/**
 * @brief 示例5：机械臂抓取动作
 */
void Example5_RobotArmGrab(void)
{
    Serial_SendString("\r\n=== 示例5：机械臂抓取 ===\r\n");
    
    // 初始位置
    Serial_SendString("初始位置\r\n");
    Servo_SetAllAngles(90, 90, 90, 0);  // 底座、肩、肘、爪子
    Delay_ms(1000);
    
    // 伸展
    Serial_SendString("伸展\r\n");
    Servo_SetAllAngles(45, 45, 135, 0);
    Delay_ms(1000);
    
    // 抓取
    Serial_SendString("抓取\r\n");
    Servo4_SetAngle(90);  // 爪子闭合
    Delay_ms(1000);
    
    // 提起
    Serial_SendString("提起\r\n");
    Servo_SetAllAngles(45, 90, 90, 90);
    Delay_ms(1000);
    
    // 旋转
    Serial_SendString("旋转\r\n");
    Servo1_SetAngle(135);
    Delay_ms(1000);
    
    // 放下
    Serial_SendString("放下\r\n");
    Servo_SetAllAngles(135, 45, 135, 90);
    Delay_ms(1000);
    
    // 松开
    Serial_SendString("松开\r\n");
    Servo4_SetAngle(0);
    Delay_ms(1000);
    
    // 复位
    Serial_SendString("复位\r\n");
    Servo_SetAllAngles(90, 90, 90, 0);
    Delay_ms(1000);
}

/**
 * @brief 主测试函数
 */
void Servo_MultiTest(void)
{
    Serial_SendString("\r\n");
    Serial_SendString("========================================\r\n");
    Serial_SendString("    4舵机控制系统测试\r\n");
    Serial_SendString("========================================\r\n");
    Serial_SendString("硬件连接：\r\n");
    Serial_SendString("  舵机1 → PA6 (TIM3_CH1)\r\n");
    Serial_SendString("  舵机2 → PA7 (TIM3_CH2)\r\n");
    Serial_SendString("  舵机3 → PB0 (TIM3_CH3)\r\n");
    Serial_SendString("  舵机4 → PB1 (TIM3_CH4)\r\n");
    Serial_SendString("========================================\r\n\r\n");
    
    // 运行各个示例
    Example1_IndividualControl();
    Delay_ms(1000);
    
    Example2_SimultaneousControl();
    Delay_ms(1000);
    
    Example3_WaveMotion();
    Delay_ms(1000);
    
    Example4_ScanMotion();
    Delay_ms(1000);
    
    Example5_RobotArmGrab();
    
    Serial_SendString("\r\n测试完成！\r\n");
}
