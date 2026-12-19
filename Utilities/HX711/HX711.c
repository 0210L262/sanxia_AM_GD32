#include "HX711.h"
#include "gd32f10x.h"
#include "stdio.h"
unsigned long HX711_Buffer = 0;
unsigned long Weight_Maopi = 0; 
long  Weight_object = 0;
char temp1[30];
long weight_integer = 0; 
int GapValue = 250;	 

//传感器曲率   当发现测试出来的重量偏大时，增加该数值。
//如果测试出来的重量偏小时，减小改数值。该值可以为小数，例如 429.5 等。

/****************************************************************
功  能：HX711端口初始化
参  数：无
返回值：无
****************************************************************/
//void HX711_Init(void)
//{
//	//定义结构体变量
//	GPIO_InitTypeDef GPIO_InitStructure;
//	
//	// 开启GPIOA时钟
//	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
//	// 选择端口PA0
//	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;
//	// 选择工作模式  通用推完输出
//	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
//	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
//	// 选择输出最大速度  100MHz
//	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
//	// 初始化GPIOA
//	GPIO_Init(GPIOA, &GPIO_InitStructure);
//	
//	// 选择端口PA1
//	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;
//	// 选择工作模式 浮空输入模式
//	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
//	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
//	// 初始化GPIOA
//	GPIO_Init(GPIOA, &GPIO_InitStructure);

//}

void HX711_Init(void)
{
    // 1. 开启GPIOD时钟
    rcu_periph_clock_enable(RCU_GPIOD);

    // 2. 使用 gpio_init 函数配置引脚
    // 配置 PD0 (SCK) 为推挽输出，50MHz
    gpio_init(GPIOD, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_1);

    // 配置 PD1 (DOUT) 为浮空输入
    gpio_init(GPIOD, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, GPIO_PIN_0);
}
/****************************************************************
功  能：读取HX711的值
参  数：无
返回值：
****************************************************************/
unsigned long HX711_Read(void)	//增益128
{
	unsigned long count; 
	uint8_t i; 
	
  	HX711_SCK(0); 
  	count = 0; 
  	while(HX711_DOUT); 
	
  	for(i=0; i<24; i++)
	{ 
	  	HX711_SCK(1); 
	  	count = count << 1; 
		HX711_SCK(0); 
	  	if(HX711_DOUT)
			count++; 
	} 
 	HX711_SCK(1); 
    count = count ^ 0x800000;  //第25个脉冲下降沿来时，转换数据
	HX711_SCK(0);  
	return(count);
}

/****************************************************************
功  能：获取毛皮重量
参  数：无
返回值：无
****************************************************************/
void Get_Maopi(void)
{
	Weight_Maopi = HX711_Read();	
} 

/****************************************************************
功  能：称重
参  数：无
返回值：无
****************************************************************/
void Get_Weight(void)
{




	HX711_Buffer = HX711_Read();

	Weight_object = HX711_Buffer;
	Weight_object = Weight_object - Weight_Maopi;	   		// 获取实物的AD采样数值。

	if(Weight_object> 0)
	{
//		Weight_object= ((float)Weight_object / GapValue); 	// 计算
		Weight_object = ((float)Weight_object / GapValue);

	}
	else
	{
		Weight_object = 0;
	}
	
}




