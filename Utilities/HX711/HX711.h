#ifndef __HX711_H
#define __HX711_H

#include "gd32f10x.h"
#include "systick.h"
extern long  Weight_object;
extern char temp1[30];
extern long weight_integer; 

#define  HX711_DOUT    	gpio_input_bit_get(GPIOD, GPIO_PIN_0)          
#define  HX711_SCK(X)  	gpio_bit_write(GPIOD, GPIO_PIN_1, (FlagStatus)X)

void HX711_Init(void);
unsigned long HX711_Read(void);
void Get_Maopi(void);
void Get_Weight(void);
#endif

