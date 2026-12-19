#include "gd32f10x.h"
#include "gd32f10x_eval.h"
#include "systick.h"
#include <stdio.h>
#include <string.h>

#include "timer.h"
#include "sensor.h"
#include "slave.h"
#include "main.h"
#include "bh1750.h"
#include "rs485.h"
#include "SendData.h"
#include "Relay.h"
#include "SteerGear.h"
#include "uart4.h"

// ===================== 全局变量定义 =====================
SaveDataTypeDef  SaveData;               // 传感器+状态结构体

uint8_t crc_flag=0;			             // 485数据有效标志
uint8_t RS485_BUF[32];		             // 485接收缓冲区
float RS485_Data[7]={0};	             // 485解析数据

// 时间片调度变量（单位 ms，来自 TIMER1 的 1ms 时基）
uint32_t RK3588_send_tick;               // RK3588上报
uint32_t RS485_query_tick;               // 土壤传感器问询
uint32_t BH1750_read_tick;               // 光照读取


// ===================== 主函数 =====================
int main(void)
{
	// 1. 系统初始化
	nvic_priority_group_set(NVIC_PRIGROUP_PRE2_SUB2);  // 中断分组
	systick_config();                                   // 系统滴答延时

	// 2. 外设初始化
	//    串口一律不使能接收中断：USART0 用 DMA 收，其余三路靠主循环轮询
	UART4_Hardware_Init(115200); // 超声波水位
	TIME1_Init(10-1, 10800-1);   // 定时器1：1ms 时基（只累加 time_slice）

	Relay_Init();	            // 继电器初始化
	TIM2_PWM_Init(199,10800-1);	// 舵机PWM初始化

	Init_BH1750();              // 光照传感器
	sensor_Init();              // 七合一传感器

	RK3588_SlaveInit();         // RK3588/上位机通信（DMA 接收）
	RS485_Init();               // RS485初始化

	// 3. 时间片变量初始化
	RK3588_send_tick = gt_get() + RK3588_SEND_PERIOD_MS;
	RS485_query_tick = gt_get() + RS485_QUERY_PERIOD_MS;
	BH1750_read_tick = gt_get() + BH1750_READ_PERIOD_MS;

	// ===================== 主循环 =====================
	while (1)
	{
		// 1. 串口轮询收数据（全部不用接收中断）
		RK3588_Poll();      // RK3588下行指令（DMA环形缓冲，收满一帧才交给下面解析）
		sensor_Poll();      // 七合一环境传感器
		UART4_Poll();       // 超声波水位
		RS485_Poll();       // 土壤传感器应答

		// 2. RK3588指令处理（喷灌、土壤推杆）
		RK3588_Check();

		// 3. 继电器脉冲、推杆舵机的时间片推进（都不阻塞）
		Relay_Update();
		St1_Update();

		// 4. RS485数据取出（非阻塞，只取已经收好的完整帧）
		RS485_Receive_Data(RS485_BUF, &crc_flag);
		if(crc_flag)
		{
			switch(RS485_BUF[0])
			{
				case Soil_Sensor_Add:
					// 数据解析
					RS485_Data[0] = ((RS485_BUF[3]<<8)|RS485_BUF[4])/10.0f;   // 水分
					RS485_Data[1] = ((RS485_BUF[5]<<8)|RS485_BUF[6])/10.0f;   // 温度
					RS485_Data[2] = ((RS485_BUF[7]<<8)|RS485_BUF[8]);         // EC
					RS485_Data[3] = ((RS485_BUF[9]<<8)|RS485_BUF[10])/10.0f;  // PH
					RS485_Data[4] = ((RS485_BUF[11]<<8)|RS485_BUF[12]);       // N
					RS485_Data[5] = ((RS485_BUF[13]<<8)|RS485_BUF[14]);       // P
					RS485_Data[6] = ((RS485_BUF[15]<<8)|RS485_BUF[16]);       // K

					// 存入结构体
					SaveData.soil_h = (uint8_t)RS485_Data[0];
					SaveData.soil_t = RS485_Data[1];
					SaveData.soil_e = (uint16_t)RS485_Data[2];
					SaveData.ph     = RS485_Data[3];
					SaveData.soil_n = (uint16_t)RS485_Data[4];
					SaveData.soil_p = (uint16_t)RS485_Data[5];
					SaveData.soil_k = (uint16_t)RS485_Data[6];
					break;

				default:
					break;
			}
		}

		// 5. 七合一传感器数据处理（CO2/TVOC/PM2.5/PM10/温湿度）
		sensor_process_received_data();
		SaveData.co2       = Sensor_Data[1];
		SaveData.tvoc      = Sensor_Data[3];
		SaveData.air_pm2_5 = Sensor_Data[4];
		SaveData.air_pm10  = Sensor_Data[5];
		SaveData.temp      = Sensor_Data[6];
		SaveData.humidity  = Sensor_Data[7];

		

		// ===================== 时间片轮询调度 =====================
		// 定时1：每 1.6s 问询一次土壤传感器，应答由 RS485_Poll() 收
		if(gt_get_sub(RS485_query_tick) == 0)
		{
			RS485_query_tick = gt_get() + RS485_QUERY_PERIOD_MS;
			RS485_Query();
		}

		// 定时2：每 1.5s 上传数据到 RK3588
		if(gt_get_sub(RK3588_send_tick) == 0)
		{
			RK3588_send_tick = gt_get() + RK3588_SEND_PERIOD_MS;
			DataToArray(SaveData, sizeof(SaveData));
		}
	}
}

// ===================== 通用串口收发函数 =====================
/*******************************************************
功　能：非阻塞读一个字节（所有串口的轮询接收都走这里）
参　数：usart_periph -> 串口；ch -> 读到的字节
返回值：1=读到数据，0=当前没有数据
********************************************************/
uint8_t UART_Rx_Poll(uint32_t usart_periph, uint8_t *ch)
{
	if(RESET == usart_flag_get(usart_periph, USART_FLAG_RBNE)) {
		return 0;
	}

	*ch = (uint8_t)usart_data_receive(usart_periph);

	return 1;
}

/*******************************************************
功　能：通过指定串口发送一段数据
参　数：usart_periph -> 串口；data_addr -> 数据首地址；data_len -> 长度
返回值：无
********************************************************/
void USART_SendData(uint32_t usart_periph, const uint8_t *data_addr, uint16_t data_len)
{
	for (uint16_t i = 0; i < data_len; i++) {
		usart_data_transmit(usart_periph, data_addr[i]);
		while(usart_flag_get(usart_periph, USART_FLAG_TBE) == RESET);
	}
}
