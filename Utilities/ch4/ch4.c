#include "ch4.h"
uint16_t adc_value = 0;

float temp = 0;
float vref_value;

void rcu_config(void)
{
    /* enable GPIOA clock */
    rcu_periph_clock_enable(RCU_GPIOA);
    /* enable ADC clock */
    rcu_periph_clock_enable(RCU_ADC0);
    /* enable DMA0 clock */
    rcu_periph_clock_enable(RCU_DMA0);
    /* config ADC clock */
    rcu_adc_clock_config(RCU_CKADC_CKAPB2_DIV8);
}

void gpio_config_adc(void)
{
    /* config the GPIO as analog mode */
    gpio_init(GPIOA, GPIO_MODE_AIN, GPIO_OSPEED_50MHZ, GPIO_PIN_6);
}



void ADC_Hardware_Init(void)
{
	rcu_config();
	 /* GPIO configuration */
    gpio_config_adc();
    /* ADC configuration */
    adc_config();

}

void adc_config(void)
{
    /* ADC mode config */
    adc_mode_config(ADC_MODE_FREE);
    /* ADC data alignment config */
    adc_data_alignment_config(ADC0, ADC_DATAALIGN_RIGHT);
    /* ADC channel length config */
    adc_channel_length_config(ADC0, ADC_REGULAR_CHANNEL, 1U);
    
    /* ADC trigger config */
    adc_external_trigger_source_config(ADC0, ADC_REGULAR_CHANNEL, ADC0_1_2_EXTTRIG_REGULAR_NONE); 
    /* ADC external trigger config */
    adc_external_trigger_config(ADC0, ADC_REGULAR_CHANNEL, ENABLE);

    /* enable ADC interface */
    adc_enable(ADC0);
    delay_1ms(1U);
    /* ADC calibration and reset calibration */
    adc_calibration_enable(ADC0);
}

uint16_t adc_channel_sample(uint8_t channel)
{
    /* ADC regular channel config */
    adc_regular_channel_config(ADC0, 0U, channel, ADC_SAMPLETIME_7POINT5);
    /* ADC software trigger enable */
    adc_software_trigger_enable(ADC0, ADC_REGULAR_CHANNEL);

    /* wait the end of conversion flag */
    while(!adc_flag_get(ADC0, ADC_FLAG_EOC));
    /* clear the end of conversion flag */
    adc_flag_clear(ADC0, ADC_FLAG_EOC);
    /* return regular channel sample value */
    return (adc_regular_data_read(ADC0));
}

void get_adc_value(void)
{
	uint16_t i = 0,Rs = 0;
	float vol = 0;
	adc_value = 0;
	for(i=0;i<20;i++)
	{
		adc_value += adc_channel_sample(ADC_CHANNEL_6);
		delay_1ms(5);
	}
	//均值计算
	adc_value /= i;
	//计算电压
	vol = adc_value * 3.3f / 4096;	
	//电压计算电阻值
	Rs = (uint16_t)(50000/vol-20000);
	//计算rs/r0比值				
	temp = (float)Rs / R0;	
	//比值与浓度转换				
	temp =	976.32f * pow(temp, -2.952f);				
	if(temp>0xffff)
	{
		temp = 0xffff;
	}	
	
}
