#ifndef slave_H
#define slave_H

#ifdef cplusplus
 extern "C" {
#endif

#include "gd32f10x.h"

/* RK3588 下行指令帧长度：55 AA cmd d1 d2 CC BB */
#define RK3588_FRAME_LEN   7

extern uint8_t RK3588_RXData[];
extern	uint8_t RK3588_flag;

void RK3588_SlaveInit(void);
void RK3588_Poll(void);

#ifdef cplusplus
}
#endif

#endif
