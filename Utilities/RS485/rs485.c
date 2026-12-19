#include "rs485.h"
#include "systick.h"
#include <string.h>
#include "gd32f10x_eval.h"
#include "main.h"
#include "timer.h"

uint8_t RS485_RX_BUF[RS485_RX_SIZE] = {0};
uint8_t RS485_RX_CNT = 0;

/* 应答等待状态机 */
#define RS485_ST_IDLE   0
#define RS485_ST_WAIT   1

static uint8_t  RS485_state       = RS485_ST_IDLE;
static uint8_t  RS485_frame_ready = 0;			// 已经收好一帧完整应答
static uint32_t RS485_tx_ms       = 0;			// 发出问询帧的时刻
static uint32_t RS485_last_rx_ms  = 0;			// 最近一次收到字节的时刻

// 获取土壤水分电导率PH值氮磷钾传感器数据问询帧，设备地址：01
static uint8_t RS485_QUERY_01[8] = { 0x01,0x03,0x00,0x00,0x00,0x07,0x04,0x08 };

//=============================================================================
// 功能：RS485 初始化 串口2  PD8(TX) PD9(RX)  使能脚 PB14
// 说明：不使能接收中断，接收由 RS485_Poll() 在主循环轮询
//=============================================================================
void RS485_Init(void)
{
	gpio_pin_remap_config(GPIO_USART2_FULL_REMAP, ENABLE);

    /* 配置串口，波特率9600 */
    gd_eval_com_init(RS485_COM2, 9600);

	/* 使能rs485_re引脚 */
	rcu_periph_clock_enable(RCU_GPIOB);
	gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_14);
	RS485_TX_EN(0);	// 默认接收

	// 清空
	memset(RS485_RX_BUF, 0, sizeof(RS485_RX_BUF));
	RS485_RX_CNT      = 0;
	RS485_state       = RS485_ST_IDLE;
	RS485_frame_ready = 0;
}

//=============================================================================
// 功能：发送问询帧，并进入等待应答状态
// 说明：主循环按时间片调用；应答由 RS485_Poll() 负责收
//=============================================================================
void RS485_Query(void)
{
	RS485_RX_CNT      = 0;
	RS485_frame_ready = 0;

	RS485_Send_Data(RS485_QUERY_01, sizeof(RS485_QUERY_01));

	RS485_tx_ms = gt_get();
	RS485_state = RS485_ST_WAIT;
}

//=============================================================================
// 功能：轮询接收 + 判帧（主循环调用，不阻塞）
// 说明：字节间隔超过 RS485_FRAME_GAP_MS 认为一帧结束；
//       首字节等满 RS485_WAIT_FIRST_MS 还没来就放弃本次问询
//=============================================================================
void RS485_Poll(void)
{
	uint8_t ch;

	while(UART_Rx_Poll(RS485_COM2, &ch))
	{
		if(RS485_RX_CNT < RS485_RX_SIZE) {
			RS485_RX_BUF[RS485_RX_CNT++] = ch;
		}
		RS485_last_rx_ms = gt_get();
	}

	if(RS485_ST_WAIT != RS485_state) {
		return;
	}

	if(RS485_RX_CNT > 0)
	{
		// 收到过数据：字节间空闲超时即认为一帧收完
		if((gt_get() - RS485_last_rx_ms) >= RS485_FRAME_GAP_MS) {
			RS485_state       = RS485_ST_IDLE;
			RS485_frame_ready = 1;
		}
	}
	else if((gt_get() - RS485_tx_ms) >= RS485_WAIT_FIRST_MS)
	{
		// 一直没等到首字节，本次问询作废
		RS485_state = RS485_ST_IDLE;
	}
}

//=============================================================================
// 功能：RS485发送数据
// 说明：发送本身要等 TC 才能松掉使能脚，属正常阻塞（8 字节约 8ms）
//=============================================================================
void RS485_Send_Data(uint8_t *buf, uint16_t len)
{
    uint16_t i;

	RS485_TX_EN(1);
	delay_1ms(1);
	for(i=0; i<len; i++)
	{
		while(usart_flag_get(USART2, USART_FLAG_TBE) == RESET);
		usart_data_transmit(USART2, buf[i]);
	}
	while(usart_flag_get(USART2, USART_FLAG_TC) == RESET);
	delay_1ms(1);
	RS485_TX_EN(0);
}

//=============================================================================
// 功能：Modbus CRC16校验
//=============================================================================
uint16_t CRC16_Modbus(uint8_t *buf, uint16_t len)
{
    uint16_t crc = 0xFFFF;
    uint8_t i, j;

    for(i=0; i<len; i++)
    {
        crc ^= buf[i];
        for(j=0; j<8; j++)
        {
            if(crc & 0x0001)
            {
                crc >>= 1;
                crc ^= 0xA001;
            }
            else
            {
                crc >>= 1;
            }
        }
    }
    return crc;
}

//=============================================================================
// 功能：取出 RS485_Poll() 已经收好的应答帧并做 CRC 校验（不阻塞）
// 参数：buf -> 输出缓冲；crc_flag -> 1 表示校验通过，0 表示本次没有有效帧
//=============================================================================
void RS485_Receive_Data(uint8_t *buf, uint8_t *crc_flag)
{
    uint16_t crc_recv, crc_calc;
    *crc_flag = 0;

	if(!RS485_frame_ready) {
		return;
	}
	RS485_frame_ready = 0;

    if(RS485_RX_CNT > 4)
    {
        crc_recv = ((uint16_t)RS485_RX_BUF[RS485_RX_CNT-1] << 8) | RS485_RX_BUF[RS485_RX_CNT-2];
        crc_calc = CRC16_Modbus(RS485_RX_BUF, RS485_RX_CNT-2);

        if(crc_recv == crc_calc)
        {
            memcpy(buf, RS485_RX_BUF, RS485_RX_CNT);
            *crc_flag = 1;
        }
    }
    RS485_RX_CNT = 0;
}
