#ifndef ZIGBEE_H
#define ZIGBEE_H

#ifdef cplusplus
 extern "C" {
#endif

#include "gd32f10x.h"

extern uint8_t ZIGBEE_SendData[];
   
void ZIGBEE_Init(void);

#ifdef cplusplus
}
#endif

#endif
