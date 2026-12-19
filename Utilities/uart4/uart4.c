#include "gd32f10x.h"
#include "uart4.h"
#include "main.h"

//储存串口接收数据的数组
uint8_t uart4_buffer[UART4_RX_SIZE] = { 0 };
//储存串口接收数据数组的长度
uint16_t uart4_length = 0;

/*******************************************************
功　能：串口4配置在PC12和PD2上并设置波特率
参　数：baudrate -> 波特率 一般为115200
返回值：无
说　明：不使能接收中断，接收由 UART4_Poll() 在主循环轮询
********************************************************/
void UART4_Hardware_Init(uint32_t baudrate)
{
	/* 配置串口 */
	rcu_periph_clock_enable(RCU_GPIOC);
	rcu_periph_clock_enable(RCU_GPIOD);

	/* enable USART clock */
	rcu_periph_clock_enable(RCU_UART4);

	/* connect port to USARTx_Tx */
	gpio_init(GPIOC, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_12);

	/* connect port to USARTx_Rx */
	gpio_init(GPIOD, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, GPIO_PIN_2);

	/* USART configure */
	usart_deinit(UART4);
	usart_baudrate_set(UART4, baudrate);
	usart_receive_config(UART4, USART_RECEIVE_ENABLE);
	usart_transmit_config(UART4, USART_TRANSMIT_ENABLE);
	usart_enable(UART4);
}

// 水位超声波数据变量定义
uint16_t ultrasonic_water_level = 0; // 最终解析出的水位值
uint8_t  ultrasonic_rx_frame[4]  = {0}; // 缓存完整的4字节帧
uint8_t  ultrasonic_rx_index    = 0;   // 帧接收索引

/*******************************************************
功　能：串口4轮询接收水位超声波数据（主循环调用）
说　明：以 0xFF 帧头锚定，收满 4 字节做校验和，校验通过才更新水位值；
		中途丢字节会自动重新找帧头
********************************************************/
void UART4_Poll(void)
{
	uint8_t ch;

	while(UART_Rx_Poll(UART4, &ch))
	{
		// 1. 帧同步：只接收以 0xFF 开头的帧
		if (ultrasonic_rx_index == 0)
		{
			if (ch == 0xFF)
			{
				ultrasonic_rx_frame[ultrasonic_rx_index++] = ch;
			}
			// 不是 0xFF，直接丢弃，等待下一个帧头
		}
		else
		{
			// 2. 接收后续数据（共4字节）
			if (ultrasonic_rx_index < 4)
			{
				ultrasonic_rx_frame[ultrasonic_rx_index++] = ch;
			}

			// 3. 接收完一帧（4字节），进行校验和解析
			if (ultrasonic_rx_index == 4)
			{
				// 计算校验和：SUM = (帧头 + Data_H + Data_L) & 0xFF
				uint8_t calc_sum = (ultrasonic_rx_frame[0] + ultrasonic_rx_frame[1] + ultrasonic_rx_frame[2]) & 0xFF;

				// 校验通过
				if (calc_sum == ultrasonic_rx_frame[3])
				{
					// 解析距离值：Data_H*256 + Data_L
					ultrasonic_water_level = (uint16_t)(ultrasonic_rx_frame[1] << 8) | ultrasonic_rx_frame[2];
				}

				// 清空索引，准备接收下一帧
				ultrasonic_rx_index = 0;
			}
		}

		// 原有的通用接收缓存逻辑（保留不变）
		uart4_buffer[uart4_length++] = ch;
		if(uart4_length >= UART4_RX_SIZE) {
			uart4_length = 0;
		}
	}
}

/*******************************************************
功　能：清空接收的数据
参　数：无
返回值：无
********************************************************/
void UART4_Clear_Buffer(void)
{
	while(uart4_length)      //清空接收到的数据
	{
		uart4_length--;
		//数据清零
		uart4_buffer[uart4_length] = 0;
	}
}
/*******************************************************
功　能：通过串口发送一个字节，如0x12、0xff等
参　数：hex -> 字节
返回值：无
********************************************************/
void UART4_Send_Byte(uint8_t byte)
{
	usart_data_transmit(UART4, byte);
	while (usart_flag_get(UART4, USART_FLAG_TBE) == RESET);
}

/*******************************************************
功　能：通过串口发送一个数组
参　数：*buf -> 指针指向一个数组
		 length -> 数组的长度
返回值：无
********************************************************/
void UART4_Send_Length(uint8_t *buf,uint16_t length)
{
	uint16_t Tx_cut = 0;
	uint16_t Tx_length = 0;
	Tx_length = length;
	//循环发送指定长度的数据
	while(Tx_cut != Tx_length)
	{
		//发送一个字节信息
		UART4_Send_Byte(*(buf+Tx_cut));
		//指针自增
		Tx_cut++;
	}
}

/*******************************************************
功　能：通过串口发送一串字符
参　数：*str -> 指针指向一串字符,若发送数组时,请保证数组
数据中没有0x00,否则将会把0x00后的数据全部丢掉,发送数组推荐
使用UART4_Send_Length(*buf,length);函数
返回值：无
********************************************************/
void UART4_Send_String(char *str)
{
	uint16_t Tx_cut = 0;
	//检测到下一个发送字节为'\0'时停止发送
	while(*(str+Tx_cut) != '\0')
	{
		//发送一个字节信息
		UART4_Send_Byte(*(str+Tx_cut));
		//指针自增
		Tx_cut++;
	}
}
