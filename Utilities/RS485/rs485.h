#ifndef __RS485_H
#define __RS485_H

#include "gd32f10x.h"
#include "systick.h"  // GD32的延时头文件，替代原delay.h

/* 接收缓存大小：与 main.c 里的 RS485_BUF[32] 对应，防止应答帧超长越界 */
#define RS485_RX_SIZE  32					// 接收缓存大小

/* 应答帧判定参数（9600 波特率，1 字节约 1ms） */
#define RS485_WAIT_FIRST_MS   100			// 等待应答首字节的超时时间
#define RS485_FRAME_GAP_MS      5			// 字节间空闲多久算一帧结束（3.5 字符约 4ms）

//Remap
#define RS485_COM2					USART2
#define RS485_COM2_CLK				RCU_USART2
#define RS485_COM2_TX_PIN			GPIO_PIN_8
#define RS485_COM2_RX_PIN			GPIO_PIN_9
#define RS485_COM2_GPIO_PORT		GPIOD
#define RS485_COM2_GPIO_CLK   		RCU_GPIOD


extern uint8_t RS485_RX_BUF[RS485_RX_SIZE];	// 接收缓冲区数组
extern uint8_t RS485_RX_CNT;   				// 接收数据计数

// 模式控制引脚定义（PB14）
#define RS485_TX_EN(X)		gpio_bit_write(GPIOB, GPIO_PIN_14, (bit_status)X) // 0:接收模式, 1:发送模式

// 从设备地址
#define Soil_Sensor_Add		0x01      //土壤温湿度传感器地址

// 函数声明
void RS485_Init(void);											//初始化（不使能接收中断）
void RS485_Query(void);											//发送问询帧并开始等待应答
void RS485_Poll(void);											//主循环轮询接收+判帧（不阻塞）
void RS485_Send_Data(uint8_t *buf, uint16_t len);				//发送数据
void RS485_Receive_Data(uint8_t *buf, uint8_t *crc_flag);		//取出已就绪的帧并校验（不阻塞）
uint16_t CRC16_Modbus(uint8_t *buf, uint16_t len);				//Modbus CRC16

#endif
