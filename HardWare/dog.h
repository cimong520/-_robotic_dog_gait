#ifndef __DOG_H
#define __DOG_H

#include <stdint.h>
#include "../System/Task.h"

// 命令映射结构体
typedef struct {
    const char *command;
    uint8_t state;
} CommandCmd;

// 命令表和解析函数
extern const CommandCmd cmd_table[];
extern const uint8_t cmd_table_size;
uint8_t Dog_ParseCommand(char *cmd);

// 基本动作函数（阻塞式，执行一次完整动作）
void Stand (void);
void Down (void);
void March (void);
void Back (void);
void Turn_Right (void);
void Turn_Left (void);
void Wiggle (void);
void Shake_Leg1(int8_t angle,uint8_t time);

// 状态机相关（非阻塞式，用于循环执行）
extern uint8_t dog_state;  // 当前状态：0=停止, 1=摇手, 2=前进, 3=后退, 4=右转, 5=左转

void Dog_SetState(uint8_t state);     // 设置小狗状态
void Dog_StateMachine(void);          // 状态机主函数（在主循环中调用）

//表情设置
void still_expression (void); //静止时的表情

#endif
