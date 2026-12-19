#ifndef ch4_H
#define ch4_H

#ifdef cplusplus
 extern "C" {
#endif

#include "gd32f10x.h"
#include "systick.h"
#include "math.h"


//这是在空气下久置后计算获得的MQ4电阻值
#define R0 0xB961	

extern float temp;

void rcu_config(void);
void gpio_config_adc(void);
void adc_config(void);


void ADC_Hardware_Init(void);
uint16_t adc_channel_sample(uint8_t channel);
void get_adc_value(void);
#ifdef cplusplus
}
#endif

#endif
