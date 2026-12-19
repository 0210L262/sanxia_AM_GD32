#ifndef __ESP8266_H_
#define __ESP8266_H_

#include "gd32f10x.h"
#include "string.h"
#include "stdio.h"
#include "uart4.h"
#include "systick.h"
#include "mqtt_handle.h"



//extern char ssid[];
//extern char password[];

extern uint8_t enconnect_state;

uint8_t ESP8266_SCOM(char *sdat,uint8_t mode);
void ESP8266_Software_Init(void);			

#endif
