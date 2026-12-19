#ifndef TIMER_H
#define TIMER_H

#ifdef cplusplus
 extern "C" {
#endif

#include "gd32f10x.h"
	 
extern volatile uint32_t time_slice;
	
void TIME1_Init(uint16_t arr,uint16_t psc);
uint32_t gt_get_sub(uint32_t c);
uint32_t gt_get(void);

#ifdef cplusplus
}
#endif

#endif
