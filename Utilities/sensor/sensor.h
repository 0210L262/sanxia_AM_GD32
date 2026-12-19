#ifndef sensor_H
#define sensor_H

#ifdef cplusplus
 extern "C" {
#endif

#include "gd32f10x.h"

extern float Sensor_Data[];
extern uint16_t result1750;
extern float temp;

void sensor_Init(void);
void sensor_Poll(void);
void sensor_process_received_data(void);

#ifdef cplusplus
}
#endif

#endif
