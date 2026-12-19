#include "iic1.h"

 
//MPU IIC 延时函数
void IIC_Delay0(void)
{
	delay_1us(1);
}

//初始化IIC
void IIC_Init0(void)
{					     
	rcu_periph_clock_enable(I2C0_SCL_RTC);
	rcu_periph_clock_enable(I2C0_SDA_RTC);
	
	gpio_init(I2C0_SCL_PORT, GPIO_MODE_OUT_OD, GPIO_OSPEED_50MHZ, I2C0_SCL_PIN);
	gpio_init(I2C0_SDA_PORT, GPIO_MODE_OUT_OD, GPIO_OSPEED_50MHZ, I2C0_SDA_PIN);
	
	//初始上拉，I2C默认空闲状态
	I2C_SCL_HIGH1;
	I2C_SDA_HIGH1;
}





//IO方向设置
void SDA_IN0(void)  
{	
	rcu_periph_clock_enable(I2C0_SDA_RTC);
	
	gpio_init(I2C0_SDA_PORT, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, I2C0_SDA_PIN);
}

void SDA_OUT0(void) 
{	
	rcu_periph_clock_enable(I2C0_SDA_RTC);
	
	gpio_init(I2C0_SDA_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, I2C0_SDA_PIN);	
	
	I2C_SDA_HIGH1;
}


//产生IIC起始信号
void IIC_Start0(void)
{
	SDA_OUT0();		//sda线输出
	I2C_SDA_HIGH1;	  	  
	I2C_SCL_HIGH1;
	IIC_Delay0();
 	I2C_SDA_LOW1;	//START:when CLK is high,DATA change form high to low 
	IIC_Delay0();
	I2C_SCL_LOW1;	//钳住I2C总线，准备发送或接收数据 
}	  
//产生IIC停止信号
void IIC_Stop0(void)
{
	SDA_OUT0();		//sda线输出
	I2C_SCL_LOW1;
	I2C_SDA_LOW1;	//STOP:when CLK is high DATA change form low to high
 	IIC_Delay0();
	I2C_SCL_HIGH1; 
	I2C_SDA_HIGH1;	//发送I2C总线结束信号
	IIC_Delay0();							   	
}
//等待应答信号到来
//返回值：1，接收应答失败
//        0，接收应答成功
uint8_t IIC_Wait_Ack0(void)
{
	uint8_t ucErrTime=0;
	SDA_IN0();		//SDA设置为输入  
	I2C_SDA_HIGH1;IIC_Delay0();	   
	I2C_SCL_HIGH1;IIC_Delay0();	 
	while(I2C_SDA_READ1)
	{
		ucErrTime++;
		if(ucErrTime>250)
		{
			IIC_Stop0();
			return 1;
		}
	}
	I2C_SCL_LOW1;		//时钟输出0 	   
	return 0;  
} 
//产生ACK应答
void IIC_Ack0(void)
{
	I2C_SCL_LOW1;
	SDA_OUT0();
	I2C_SDA_LOW1;
	IIC_Delay0();
	I2C_SCL_HIGH1;
	IIC_Delay0();
	I2C_SCL_LOW1;
}
//不产生ACK应答		    
void IIC_NAck0(void)
{
	I2C_SCL_LOW1;
	SDA_OUT0();
	I2C_SDA_HIGH1;
	IIC_Delay0();
	I2C_SCL_HIGH1;
	IIC_Delay0();
	I2C_SCL_LOW1;
}					 				     
//IIC发送一个字节
//返回从机有无应答
//1，有应答
//0，无应答			  
void IIC_Send_Byte0(uint8_t txd)
{                        
    uint8_t t;   
	SDA_OUT0(); 	    
    I2C_SCL_LOW1;//拉低时钟开始数据传输
    for(t=0;t<8;t++)
    {              	
		if((txd&0x80)>>7){
			I2C_SDA_HIGH1;
		}else{
			I2C_SDA_LOW1;
		}
		
        txd<<=1; 	
		
		I2C_SCL_HIGH1;
		IIC_Delay0(); 
		I2C_SCL_LOW1;	
		IIC_Delay0();
    }	 
} 	    
//读1个字节，ack=1时，发送ACK，ack=0，发送nACK   
uint8_t IIC_Read_Byte0(unsigned char ack)
{
	unsigned char i,receive=0;
	SDA_IN0();//SDA设置为输入
    for(i=0;i<8;i++ )
	{
        I2C_SCL_LOW1; 
        IIC_Delay0();
		I2C_SCL_HIGH1;
        receive<<=1;
        if(I2C_SDA_READ1)receive++;   
		IIC_Delay0(); 
    }					 
    if (!ack)
        IIC_NAck0();//发送nACK
    else
        IIC_Ack0(); //发送ACK   
    return receive;
}
void IIC_Master_Transmit0(uint16_t DevAddress, uint8_t *pData, uint16_t Size)
{
    IIC_Start0(); // 发送开始信号
    IIC_Send_Byte0((uint8_t)(DevAddress << 1) | 0); // 发送设备地址加写操作位
    IIC_Wait_Ack0(); // 等待应答
    while (Size--) // 发送数据
    {
        IIC_Send_Byte0(*pData++); // 发送一个字节
        IIC_Wait_Ack0(); // 等待应答
    }
    IIC_Stop0(); // 发送停止信号
}

uint8_t IIC_Master_Receive0(uint16_t DevAddress, uint8_t *pData, uint16_t Size)
{
    IIC_Start0(); // 发送开始信号
    IIC_Send_Byte0((uint8_t)(DevAddress << 1) | 1); // 发送设备地址加读操作位
    if (IIC_Wait_Ack0()) // 等待应答
    {
        IIC_Stop0(); // 如果没有应答，则发送停止信号并退出
        return 1; // 表示失败
    }
    while (Size)
    {
        if (Size == 1)
        {
            *pData = IIC_Read_Byte0(0); // 读取最后一个字节，发送非应答信号
        }
        else
        {
            *pData = IIC_Read_Byte0(1); // 读取字节，发送应答信号
        }
        pData++;
        Size--;
    }
    IIC_Stop0(); // 发送停止信号
	
    return 0; // 表示成功
}

