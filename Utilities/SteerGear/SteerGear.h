#ifndef __STEERGEAR_H
#define __STEERGEAR_H

#include "gd32f10x.h"

/* 推杆舵机推出/回收后等待到位的时间（ms），对应原代码 50 次 Delay_ms(100) */
#define ST1_MOVE_MS   5000

void TIM2_PWM_Init(uint32_t arr,uint32_t psc);
void St1_Ctrl(uint8_t state);
void St1_Update(void);
void St2_Ctrl(uint8_t angle);

#endif
