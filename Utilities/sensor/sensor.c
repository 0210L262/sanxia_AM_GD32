#include "sensor.h"
#include "gd32f10x_eval.h"
#include "slave.h"
#include "main.h"

float Sensor_Data[8];  			// 索引1-7用于存储传感器数据
uint8_t 	rxbuffer[32];     			// 接收缓冲区
uint8_t 	rx_size 			= 32;	// 接收缓冲区大小
uint16_t 	rxcount 	= 0; 	// 接收计数器
uint8_t 	data_ready	= 0;	// 数据就绪标志位
#define 	FRAME_LENGTH   		17  	// 协议帧长度
#define 	FRAME_HEADER1  		0x3C 	// 帧头1
#define 	FRAME_HEADER2		0x02 	// 帧头2
#define 	ARRAYNUM(arr_name)	(uint32_t)(sizeof(arr_name) / sizeof(*(arr_name)))

void sensor_Init(void)
{
    /* 配置串口，波特率9600（不使用接收中断，接收由 sensor_Poll() 轮询） */
    gd_eval_com_init(UART_M7_COM1, 9600);
}

/*
 *  @brief  解析传感器数据帧
 *  @param  frame: 指向完整数据帧的指针
 *  @retval 0: 解析成功, -1: 帧头错误, -2: 校验和错误
 */
int8_t parse_sensor_frame(uint8_t *frame)
{
    uint8_t checksum = 0;
    uint8_t i;

    // 检查帧头
    if(frame[0] != FRAME_HEADER1 || frame[1] != FRAME_HEADER2) {
        return -1; // 帧头错误
    }

    // 计算校验和
    for(i = 0; i < FRAME_LENGTH - 1; i++) {
        checksum += frame[i];
    }

    // 验证校验和
    if(checksum != frame[FRAME_LENGTH - 1]) {
        return -2; // 校验和错误
    }

/* 			 CO2	   CH2O      TVOC      PM2.5     PM10      温度 湿度 光照
   0x55 0xAA 0x01 0x90 0x00 0x12 0x00 0x34 0x00 0x56 0x00 0x78 0x1A 0x3E 0x01 0xEE 0xBB 0xFF
*/
    // 解析数据并存储到数组(1-7索引)
    // 1. CO2数据 (B3高字节 + B4低字节)
    Sensor_Data[1] = (uint16_t)((uint16_t)frame[2] << 8) | frame[3];

    // 2. CH2O数据 (B5高字节 + B6低字节)
    Sensor_Data[2] = (uint16_t)((uint16_t)frame[4] << 8) | frame[5];

    // 3. TVOC数据 (B7高字节 + B8低字节)
    Sensor_Data[3] = (uint16_t)((uint16_t)frame[6] << 8) | frame[7];

    // 4. PM2.5数据 (B9高字节 + B10低字节)
    Sensor_Data[4] = (uint16_t)((uint16_t)frame[8] << 8) | frame[9];

    // 5. PM10数据 (B11高字节 + B12低字节)
    Sensor_Data[5] = (uint16_t)((uint16_t)frame[10] << 8) | frame[11];

	// 6. 温度 (B13整数 + B14小数，假设分辨率 0.01℃)
	Sensor_Data[6] = (float)frame[12] + (float)frame[13] / 100.0f;

	// 7. 湿度
	Sensor_Data[7] = (uint16_t)frame[14] ;

    return 0; // 解析成功
}

/*
 *  @brief  处理接收到的数据
 *  @note   应在主循环中调用
 */
void sensor_process_received_data(void)
{
    if(data_ready) {
        // 解析数据帧
        int8_t result = parse_sensor_frame(rxbuffer);

        // 解析结果处理（可根据需要添加错误处理）
        if(result == -1) {
            // 帧头错误处理
        } else if(result == -2) {
            // 校验和错误处理
        }

        // 重置接收状态，准备下一次接收
        rxcount = 0;
        data_ready = 0;

    }
}

/*
 *  @brief  串口轮询接收（主循环调用）
 *  @note   以 0x3C 0x02 帧头锚定，中途丢字节也能重新同步
 */
void sensor_Poll(void)
{
    uint8_t ch;

    if(data_ready) {
        return;                             // 上一帧还没被处理
    }

    while(UART_Rx_Poll(UART_M7_COM1, &ch))
    {
        if(rxcount == 0)
        {
            if(ch == FRAME_HEADER1) {
                rxbuffer[rxcount++] = ch;
            }
            // 不是帧头1，直接丢弃，等待下一个帧头
        }
        else if(rxcount == 1)
        {
            if(ch == FRAME_HEADER2) {
                rxbuffer[rxcount++] = ch;
            } else if(ch == FRAME_HEADER1) {
                rxbuffer[0] = ch;           // 还是帧头1，不重新开始
            } else {
                rxcount = 0;                // 重新找帧头
            }
        }
        else
        {
            rxbuffer[rxcount++] = ch;

            // 接收完一帧数据(17字节)
            if(rxcount >= FRAME_LENGTH) {
                data_ready = 1;             // 设置数据就绪标志
                break;
            }
        }
    }
}
