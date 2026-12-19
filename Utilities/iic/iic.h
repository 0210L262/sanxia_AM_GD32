#ifndef __IIC_H
#define __IIC_H

#include "gd32f10x.h"
                  
#define I2C1_SCL_RTC  	RCU_GPIOB
#define I2C1_SCL_PORT	GPIOB
#define I2C1_SCL_PIN 	GPIO_PIN_10

#define I2C1_SDA_RTC  	RCU_GPIOB
#define I2C1_SDA_PORT	GPIOB
#define I2C1_SDA_PIN	GPIO_PIN_11

#define I2C_SCL_LOW  	(GPIO_BC(I2C1_SCL_PORT)  	|= 	I2C1_SCL_PIN)									
#define I2C_SCL_HIGH 	(GPIO_BOP(I2C1_SCL_PORT) 	|= 	I2C1_SCL_PIN)
#define I2C_SDA_LOW  	(GPIO_BC(I2C1_SDA_PORT)  	|= 	I2C1_SDA_PIN)
#define I2C_SDA_HIGH	(GPIO_BOP(I2C1_SDA_PORT)	|=	I2C1_SDA_PIN)
#define I2C_SDA_READ	(GPIO_ISTAT(I2C1_SDA_PORT)	& 	I2C1_SDA_PIN)
//#define I2C_SDA_READ	gpio_input_bit_get(I2C1_SDA_PORT,I2C1_SDA_PIN)

//IIC所有操作函数
void SDA_IN(void);
void SDA_OUT(void);
void IIC_Delay(void);				        //MPU IIC延时函数
void IIC_Init(void);                        //初始化IIC的IO口				 
void IIC_Start(void);				        //发送IIC开始信号
void IIC_Stop(void);	  			        //发送IIC停止信号
void IIC_Send_Byte(uint8_t txd);			//IIC发送一个字节
uint8_t IIC_Read_Byte(unsigned char ack);   //IIC读取一个字节
uint8_t IIC_Wait_Ack(void); 				//IIC等待ACK信号
void IIC_Ack(void);					        //IIC发送ACK信号
void IIC_NAck(void);				        //IIC不发送ACK信号
void IIC_Master_Transmit(uint16_t DevAddress, uint8_t *pData, uint16_t Size);
uint8_t IIC_Master_Receive(uint16_t DevAddress, uint8_t *pData, uint16_t Size);	  


#endif 
