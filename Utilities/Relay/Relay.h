#ifndef __RELAY_H
#define __RELAY_H
#include "gd32f10x.h"

/* 继电器脉冲宽度（ms），对应原代码里的 Delay_ms(100) */
#define RELAY_PULSE_MS   100

void Relay_Init(void);
void Relay_Handle1(uint8_t tp);
void Relay_Handle2(uint8_t tp);
void Relay_Update(void);

#endif
