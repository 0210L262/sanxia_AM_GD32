#ifndef __IIC_H
#define __IIC_H

#include "gd32f10x.h"
#include "systick.h"              


#define I2C0_SCL_RTC  	RCU_GPIOB
#define I2C0_SCL_PORT	GPIOB
#define I2C0_SCL_PIN 	GPIO_PIN_6

#define I2C0_SDA_RTC  	RCU_GPIOB
#define I2C0_SDA_PORT	GPIOB
#define I2C0_SDA_PIN	GPIO_PIN_7

#define I2C_SCL_LOW1  	(GPIO_BC(I2C0_SCL_PORT)  	|= 	I2C0_SCL_PIN)									
#define I2C_SCL_HIGH1 	(GPIO_BOP(I2C0_SCL_PORT) 	|= 	I2C0_SCL_PIN)
#define I2C_SDA_LOW1  	(GPIO_BC(I2C0_SDA_PORT)  	|= 	I2C0_SDA_PIN)
#define I2C_SDA_HIGH1	(GPIO_BOP(I2C0_SDA_PORT)	|=	I2C0_SDA_PIN)
#define I2C_SDA_READ1	(GPIO_ISTAT(I2C0_SDA_PORT)	& 	I2C0_SDA_PIN)




//#define I2C_SDA_READ	gpio_input_bit_get(I2C1_SDA_PORT,I2C1_SDA_PIN)

//IIC所有操作函数
void SDA_IN0(void);
void SDA_OUT0(void);
void IIC_Delay0(void);				        //MPU IIC延时函数
void IIC_Init0(void);                        //初始化IIC的IO口	
void IIC_Start0(void);				        //发送IIC开始信号
void IIC_Stop0(void);	  			        //发送IIC停止信号
void IIC_Send_Byte0(uint8_t txd);			//IIC发送一个字节
uint8_t IIC_Read_Byte0(unsigned char ack);   //IIC读取一个字节
uint8_t IIC_Wait_Ack0(void); 				//IIC等待ACK信号
void IIC_Ack0(void);					        //IIC发送ACK信号
void IIC_NAck0(void);				        //IIC不发送ACK信号
void IIC_Master_Transmit0(uint16_t DevAddress, uint8_t *pData, uint16_t Size);
uint8_t IIC_Master_Receive0(uint16_t DevAddress, uint8_t *pData, uint16_t Size);	  


#endif 
