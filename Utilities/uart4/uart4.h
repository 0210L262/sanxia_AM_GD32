#ifndef __UART4_H
#define __UART4_H

#include "gd32f10x.h"

//接收一次数据的最大长度
#define UART4_RX_SIZE 	200
extern uint16_t ultrasonic_water_level; // 最终解析出的水位值

extern uint8_t uart4_buffer[];
extern uint16_t uart4_length;

void UART4_Hardware_Init(uint32_t baudrate);		//串口初始化（不使能接收中断）
void UART4_Poll(void);							//串口轮询接收（主循环调用）
void UART4_Send_Byte(uint8_t byte);				//通过串口发送1个字节
void UART4_Send_String(char *src);					//通过串口发送1串字符
void UART4_Send_Length(uint8_t *buf,uint16_t length);//通过串口发送指定长度的数据
void UART4_Clear_Buffer(void);						//串口接收数组清空

#endif
