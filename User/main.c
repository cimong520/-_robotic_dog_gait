#include "../System/Initialization.h"
#include "../System/Initialization_Data.h"
#include "../HardWare/OLED.h"
#include "../HardWare/buzzer.h"
#include "../HardWare/key.h"
#include "../HardWare/esp8266.h"
#include "../HardWare/Serial.h"
#include "../HardWare/dog.h"
#include "../HardWare/JDY31.h"

#include "./main.h"
#include "./menu.h"
#include <string.h>



uint8_t main_mode_flag  = 0, main_key_flag = 0 ;


/**
 * @brief 数据显示逻辑
 * 在这里显示各模块的数据
 */
//void ShowData(void){
//    OLED_Clear();
//    if(connect_flag == 2){
//		OLED_ShowImage(0,0,16,16,wifi_int);
//		OLED_ShowImage(16,0,16,16,server_int);
//	}else if(connect_flag == 1){
//		OLED_ShowImage(0,0,16,16,wifi_int);
//		OLED_ShowImage(16,0,16,16,server_out);
//	}
//	else {
//		OLED_ShowImage(0,0,16,16,wifi_out);
//		OLED_ShowImage(16,0,16,16,server_out);
//	}
//	OLED_Printf(32,0,8,"   %02d/%02d/%02d\n    %02d:%02d:%02d\n",MyRTC_Time[0],MyRTC_Time[1],MyRTC_Time[2],MyRTC_Time[3],MyRTC_Time[4],MyRTC_Time[5]);
//	
//    // 默认显示系统信息
//    OLED_Printf(0, 16, 16, "系统就绪你好新\n%d\n%d",data.flag.y,data.flag.z);
//    OLED_Update();
//}
//模式选择



// 手动连接巴法云的函数
void Connect_To_BaFa_Cloud(void)
{
    static uint32_t last_connect_time = 0;
    uint32_t current_time = Task_GetSystemTime();
    
    // 防止重复连接（5秒内只能连接一次）
    if(current_time - last_connect_time < 5000) {
        Serial_SendString("请等待5秒后再尝试连接...\r\n");
        return;
    }
    
    // 检查是否已经连接到云端
    if(connect_flag == 2) {
        Serial_SendString("巴法云已连接，无需重复连接\r\n");
        return;
    }
    
    // 检查WiFi连接状态 - 如果有IP地址就认为已连接
    if(connect_flag >= 1 || strstr(saved_status, "已连接") || strstr(saved_ip, "172.168")) {
        Serial_SendString("=== 开始连接巴法云 ===\r\n");
        Serial_SendString("密钥: 51d78bea923947ebbeace0075d96cc21\r\n");
        Serial_SendString("上传主题: tang1\r\n");
        Serial_SendString("控制主题: tang2\r\n");
        Serial_SendString("发送连接指令...\r\n");
        
        Connect_tothe_cloud(CMD_CONNECT_BAFA);
        last_connect_time = current_time;
        
        Serial_SendString("巴法云连接指令已发送，等待响应...\r\n");
        Serial_SendString("===================\r\n");
    } else {
        Serial_SendString("错误: WiFi未连接，无法连接巴法云\r\n");
        Serial_SendString("当前连接状态: ");
        Serial_SendString(saved_status);
        Serial_SendString("\r\n");
    }
}



int main(void)
{	
	SystemInit();  
	Delay_Init();	
	Initialization();  // 系统初始化（包含OLED、按键、ESP8266、任务系统等
	
	
	static uint8_t num1 = 0;
	static uint16_t dogtime = 0;
	Serial_SendString("mode");
	while(1)
	{	
		// 蓝牙调试：显示接收到的数据
		char bluetooth_buffer[RXMAX];
		uint8_t rx_len = JDY31_GetData(bluetooth_buffer);
		if (rx_len > 0) {
			// 显示接收到的字节数
			Serial_SendString("[蓝牙] 收到 ");
			Serial_SendNumber(rx_len, 2);
			Serial_SendString(" 字节: HEX[");
			
			// 显示原始数据（16进制）
			for(int i = 0; i < rx_len; i++) {
				if(bluetooth_buffer[i] < 0x10) Serial_SendString("0");
				Serial_SendNumber(bluetooth_buffer[i], 2);
				Serial_SendString(" ");
			}
			Serial_SendString("] STR[");
			Serial_SendString(bluetooth_buffer);
			Serial_SendString("]\r\n");
			
			// 回显给手机
			JDY31_Printf("收到: %s\r\n", bluetooth_buffer);
		}
		uint8_t state = Dog_ParseCommand(bluetooth_buffer);
		Serial_SendString("[调试] 解析结果: ");
		Serial_SendNumber(state, 2);
		Serial_SendString("\r\n");
		if(state != 0xFF){
			Serial_SendString("[调试] 设置状态: ");
			Serial_SendNumber(state, 2);
			Serial_SendString("\r\n");
			Dog_SetState(state);
		}else {
			Serial_SendString("[调试] 无效命令\r\n");
		}

		// 语音控制：接收ASRPRO指令并设置小狗状态
		if(ASRPRO_GetNumber(&data.Variable.com_num)){
			Serial_SendString("收到指令:");
			Serial_SendNumber(data.Variable.com_num, 2);
			Serial_SendString(" (原始:");
			
			// 显示原始接收的字符串
			extern char ASRPRO_RxPacket[20];
			Serial_SendString(ASRPRO_RxPacket);
			Serial_SendString(")\r\n");
			
			// 过滤掉无效指令（00或其他无效值）
			if(data.Variable.com_num > 0 && data.Variable.com_num <= 5){
				// 设置小狗状态
				Dog_SetState(data.Variable.com_num);
			}
		}
		
		// 状态机：根据当前状态执行动作（非阻塞）
		Dog_StateMachine();
		
		uint32_t current_time = Task_GetSystemTime();

		// 按键4：测试摇腿（阻塞式，仅用于测试）
		if(Get_Key_4() == 4){ 
			Shake_Leg1(90, 5);
		}
		
		// 按键2：测试前进（阻塞式，仅用于测试）
		if(Get_Key_2() == 2){
			March();
		}
		
		// 按键1：长按忘记WiFi，短按查看WiFi信息
		static uint32_t key1_press_time = 0;
		static uint8_t key1_pressed = 0;
		
		if(GPIO_ReadInputDataBit(KEY1_GPIO_PORT, KEY1_GPIO_PIN) == 0 && !key1_pressed) {
			// 按键刚按下，记录时间
			key1_press_time = Task_GetSystemTime();
			key1_pressed = 1;
		}
		else if(GPIO_ReadInputDataBit(KEY1_GPIO_PORT, KEY1_GPIO_PIN) != 0 && key1_pressed) {
			// 按键释放，判断按下时长
			uint32_t press_duration = Task_GetSystemTime() - key1_press_time;
			
			if(press_duration > 2000) {
				// 长按超过2秒：忘记WiFi
				Serial_SendString("\r\n[按键1长按] 忘记WiFi配置\r\n");
				WIFI_FORGET_WIFI();
			} else {
				// 短按：查看WiFi信息
				Serial_SendString("\r\n[按键1短按] 查询WiFi信息\r\n");
				WIFI_GET_INFO();
			}
			
			key1_pressed = 0;
		}
		
		// 按键3：手动模式下控制继电器（按一次开，再按一次关）
		if(Get_Key_3() == 3 && mode_flag == 1) {
			static uint8_t local_relay_state = 0;  // 本地继电器状态（不影响motor_flag）
			
			// 切换本地状态
			local_relay_state = !local_relay_state;
			
			if(local_relay_state) {
				// 开启继电器
				relay_ON();
				Serial_SendString("[本地按键] 开启继电器\r\n");
			} else {
				// 关闭继电器
				relay_OFF();
				Serial_SendString("[本地按键] 关闭继电器\r\n");
			}
			
			// 注意：不修改 data.flag.motor_flag，避免触发 Process_Cloud_Control
		}
		
		
		
		data.flag.x++;
		Task_RunScheduler();
	}
}

