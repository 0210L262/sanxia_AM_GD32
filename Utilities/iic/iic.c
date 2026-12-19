#include "iic.h"
 #include "systick.h"
 
//MPU IIC 延时函数
void IIC_Delay(void)
{
	delay_1us(1);
}

//初始化IIC
void IIC_Init(void)
{					     
	rcu_periph_clock_enable(I2C1_SCL_RTC);
	rcu_periph_clock_enable(I2C1_SDA_RTC);
	
	gpio_init(I2C1_SCL_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, I2C1_SCL_PIN);
	gpio_init(I2C1_SDA_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, I2C1_SDA_PIN);
	
	//初始上拉，I2C默认空闲状态
	I2C_SCL_HIGH;
	I2C_SDA_HIGH;
}


//IO方向设置
void SDA_IN(void)  
{	
	rcu_periph_clock_enable(I2C1_SDA_RTC);
	
	gpio_init(I2C1_SDA_PORT, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, I2C1_SDA_PIN);
}

void SDA_OUT(void) 
{	
	rcu_periph_clock_enable(I2C1_SDA_RTC);
	
	gpio_init(I2C1_SDA_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, I2C1_SDA_PIN);	
	
	I2C_SDA_HIGH;
}


//产生IIC起始信号
void IIC_Start(void)
{
	SDA_OUT();		//sda线输出
	I2C_SDA_HIGH;	  	  
	I2C_SCL_HIGH;
	IIC_Delay();
 	I2C_SDA_LOW;	//START:when CLK is high,DATA change form high to low 
	IIC_Delay();
	I2C_SCL_LOW;	//钳住I2C总线，准备发送或接收数据 
}	  
//产生IIC停止信号
void IIC_Stop(void)
{
	SDA_OUT();		//sda线输出
	I2C_SCL_LOW;
	I2C_SDA_LOW;	//STOP:when CLK is high DATA change form low to high
 	IIC_Delay();
	I2C_SCL_HIGH; 
	I2C_SDA_HIGH;	//发送I2C总线结束信号
	IIC_Delay();							   	
}
//等待应答信号到来
//返回值：1，接收应答失败
//        0，接收应答成功
uint8_t IIC_Wait_Ack(void)
{
	uint8_t ucErrTime=0;
	SDA_IN();		//SDA设置为输入  
	I2C_SDA_HIGH;IIC_Delay();	   
	I2C_SCL_HIGH;IIC_Delay();	 
	while(I2C_SDA_READ)
	{
		ucErrTime++;
		if(ucErrTime>250)
		{
			IIC_Stop();
			return 1;
		}
	}
	I2C_SCL_LOW;		//时钟输出0 	   
	return 0;  
} 
//产生ACK应答
void IIC_Ack(void)
{
	I2C_SCL_LOW;
	SDA_OUT();
	I2C_SDA_LOW;
	IIC_Delay();
	I2C_SCL_HIGH;
	IIC_Delay();
	I2C_SCL_LOW;
}
//不产生ACK应答		    
void IIC_NAck(void)
{
	I2C_SCL_LOW;
	SDA_OUT();
	I2C_SDA_HIGH;
	IIC_Delay();
	I2C_SCL_HIGH;
	IIC_Delay();
	I2C_SCL_LOW;
}					 				     
//IIC发送一个字节
//返回从机有无应答
//1，有应答
//0，无应答			  
void IIC_Send_Byte(uint8_t txd)
{                        
    uint8_t t;   
	SDA_OUT(); 	    
    I2C_SCL_LOW;//拉低时钟开始数据传输
    for(t=0;t<8;t++)
    {              	
		if((txd&0x80)>>7){
			I2C_SDA_HIGH;
		}else{
			I2C_SDA_LOW;
		}
		
        txd<<=1; 	
		
		I2C_SCL_HIGH;
		IIC_Delay(); 
		I2C_SCL_LOW;	
		IIC_Delay();
    }	 
} 	    
//读1个字节，ack=1时，发送ACK，ack=0，发送nACK   
uint8_t IIC_Read_Byte(unsigned char ack)
{
	unsigned char i,receive=0;
	SDA_IN();//SDA设置为输入
    for(i=0;i<8;i++ )
	{
        I2C_SCL_LOW; 
        IIC_Delay();
		I2C_SCL_HIGH;
        receive<<=1;
        if(I2C_SDA_READ)receive++;   
		IIC_Delay(); 
    }					 
    if (!ack)
        IIC_NAck();//发送nACK
    else
        IIC_Ack(); //发送ACK   
    return receive;
}
void IIC_Master_Transmit(uint16_t DevAddress, uint8_t *pData, uint16_t Size)
{
    IIC_Start(); // 发送开始信号
    IIC_Send_Byte((uint8_t)(DevAddress << 1) | 0); // 发送设备地址加写操作位
    IIC_Wait_Ack(); // 等待应答
    while (Size--) // 发送数据
    {
        IIC_Send_Byte(*pData++); // 发送一个字节
        IIC_Wait_Ack(); // 等待应答
    }
    IIC_Stop(); // 发送停止信号
}

uint8_t IIC_Master_Receive(uint16_t DevAddress, uint8_t *pData, uint16_t Size)
{
    IIC_Start(); // 发送开始信号
    IIC_Send_Byte((uint8_t)(DevAddress << 1) | 1); // 发送设备地址加读操作位
    if (IIC_Wait_Ack()) // 等待应答
    {
        IIC_Stop(); // 如果没有应答，则发送停止信号并退出
        return 1; // 表示失败
    }
    while (Size)
    {
        if (Size == 1)
        {
            *pData = IIC_Read_Byte(0); // 读取最后一个字节，发送非应答信号
        }
        else
        {
            *pData = IIC_Read_Byte(1); // 读取字节，发送应答信号
        }
        pData++;
        Size--;
    }
    IIC_Stop(); // 发送停止信号
	
    return 0; // 表示成功
}

