#include "stm32f10x.h"
#include "../HardWare/Serial.h"

/**
 * @brief 舵机PWM诊断测试
 * 在main函数中调用此函数进行诊断
 */
void Servo_Diagnostic(void)
{
    Serial_SendString("\r\n========== 舵机诊断测试 ==========\r\n");
    
    // 1. 检查TIM2时钟
    if (RCC->APB1ENR & RCC_APB1Periph_TIM2) {
        Serial_SendString("[OK] TIM2时钟已使能\r\n");
    } else {
        Serial_SendString("[ERROR] TIM2时钟未使能!\r\n");
    }
    
    // 2. 检查GPIOA时钟
    if (RCC->APB2ENR & RCC_APB2Periph_GPIOA) {
        Serial_SendString("[OK] GPIOA时钟已使能\r\n");
    } else {
        Serial_SendString("[ERROR] GPIOA时钟未使能!\r\n");
    }
    
    // 3. 检查PA0配置
    uint32_t crl = GPIOA->CRL;
    uint32_t pa0_mode = (crl >> 0) & 0x0F;  // PA0是CRL的bit0-3
    Serial_SendString("PA0配置: 0x");
    Serial_SendNumber(pa0_mode, 2);
    if (pa0_mode == 0x0B) {  // 复用推挽输出，50MHz
        Serial_SendString(" [OK] 复用推挽输出\r\n");
    } else {
        Serial_SendString(" [ERROR] 配置错误!\r\n");
    }
    
    // 4. 检查TIM2配置
    Serial_SendString("TIM2->CR1: 0x");
    Serial_SendNumber(TIM2->CR1, 4);
    Serial_SendString("\r\n");
    
    if (TIM2->CR1 & TIM_CR1_CEN) {
        Serial_SendString("[OK] TIM2已使能\r\n");
    } else {
        Serial_SendString("[ERROR] TIM2未使能!\r\n");
    }
    
    // 5. 检查TIM2预分频和周期
    Serial_SendString("TIM2->PSC: ");
    Serial_SendNumber(TIM2->PSC, 4);
    Serial_SendString(" (应该是71)\r\n");
    
    Serial_SendString("TIM2->ARR: ");
    Serial_SendNumber(TIM2->ARR, 5);
    Serial_SendString(" (应该是19999)\r\n");
    
    // 6. 检查通道1配置
    Serial_SendString("TIM2->CCMR1: 0x");
    Serial_SendNumber(TIM2->CCMR1, 4);
    Serial_SendString("\r\n");
    
    Serial_SendString("TIM2->CCER: 0x");
    Serial_SendNumber(TIM2->CCER, 4);
    Serial_SendString("\r\n");
    
    if (TIM2->CCER & TIM_CCER_CC1E) {
        Serial_SendString("[OK] 通道1输出已使能\r\n");
    } else {
        Serial_SendString("[ERROR] 通道1输出未使能!\r\n");
    }
    
    // 7. 检查CCR1值
    Serial_SendString("TIM2->CCR1: ");
    Serial_SendNumber(TIM2->CCR1, 5);
    Serial_SendString("\r\n");
    
    // 8. 检查计数器
    Serial_SendString("TIM2->CNT: ");
    Serial_SendNumber(TIM2->CNT, 5);
    Serial_SendString(" (应该在0-19999之间变化)\r\n");
    
    Serial_SendString("==================================\r\n\r\n");
}
