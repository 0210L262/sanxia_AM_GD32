#include "slave.h"
#include "gd32f10x_eval.h"

uint8_t RK3588_RXData[30];
uint8_t RK3588_flag=0;

/* USART0_RX 在 GD32F10x（与 STM32F1 一致）上固定映射到 DMA0 通道5。
   用 DMA 环形缓冲接收，主循环只读 DMA 剩余计数，全程不使用接收中断。
   32 字节缓冲在 115200 下只能装 2.8ms，这里取 64 字节留足余量 */
#define RK3588_DMA           DMA0
#define RK3588_DMA_CH        DMA_CH5
#define RK3588_DMA_BUF_SIZE  64

static uint8_t  RK3588_dma_buf[RK3588_DMA_BUF_SIZE];
static uint16_t RK3588_dma_last = 0;        /* 主循环已经取到环形缓冲的哪个位置 */

void RK3588_SlaveInit(void)
{
	dma_parameter_struct dma_init_struct;

	/* 配置串口，波特率115200（不使用接收中断） */
	gd_eval_com_init(RK3588_COM0, 115200);

	/* 开 DMA0 时钟 */
	rcu_periph_clock_enable(RCU_DMA0);

	/* USART0_RX -> DMA0 CH5：外设地址固定、内存地址递增、循环模式 */
	dma_deinit(RK3588_DMA, RK3588_DMA_CH);
	dma_struct_para_init(&dma_init_struct);
	dma_init_struct.periph_addr  = (uint32_t)&USART_DATA(RK3588_COM0);
	dma_init_struct.periph_width = DMA_PERIPHERAL_WIDTH_8BIT;
	dma_init_struct.periph_inc   = DMA_PERIPH_INCREASE_DISABLE;
	dma_init_struct.memory_addr  = (uint32_t)RK3588_dma_buf;
	dma_init_struct.memory_width = DMA_MEMORY_WIDTH_8BIT;
	dma_init_struct.memory_inc   = DMA_MEMORY_INCREASE_ENABLE;
	dma_init_struct.number       = RK3588_DMA_BUF_SIZE;
	dma_init_struct.priority     = DMA_PRIORITY_HIGH;
	dma_init_struct.direction    = DMA_PERIPHERAL_TO_MEMORY;
	dma_init(RK3588_DMA, RK3588_DMA_CH, &dma_init_struct);

	dma_circulation_enable(RK3588_DMA, RK3588_DMA_CH);
	dma_memory_to_memory_disable(RK3588_DMA, RK3588_DMA_CH);
	dma_channel_enable(RK3588_DMA, RK3588_DMA_CH);

	/* 使能串口接收的 DMA 请求 */
	usart_dma_receive_config(RK3588_COM0, USART_RECEIVE_DMA_ENABLE);

	RK3588_flag     = 0;
	RK3588_dma_last = 0;
}

/****************************************************************
功  能：RK3588 下行数据轮询接收（主循环调用）
说  明：以 0x55 0xAA 帧头锚定，收满 RK3588_FRAME_LEN 字节后停止，
		交给 RK3588_Check() 解析；下一帧要等本帧被取走之后才继续收。
		丢字节时能自动重新找帧头。
****************************************************************/
void RK3588_Poll(void)
{
	uint16_t pos;
	uint8_t  ch;

	if(RK3588_flag >= RK3588_FRAME_LEN) {
		return;                             /* 上一帧还没被 RK3588_Check() 取走 */
	}

	/* DMA 是循环模式：剩余计数 = 缓冲区大小 - 已写入字节数。
	   缓冲区刚好写满时剩余计数为 0，算出来是 64，要折回 0，
	   否则下面的 while 会一直绕圈退不出来 */
	pos = (uint16_t)(RK3588_DMA_BUF_SIZE - (uint16_t)dma_transfer_number_get(RK3588_DMA, RK3588_DMA_CH));
	if(pos >= RK3588_DMA_BUF_SIZE) {
		pos = 0;
	}

	while(RK3588_dma_last != pos)
	{
		ch = RK3588_dma_buf[RK3588_dma_last];       /* 取一个字节 */
		RK3588_dma_last++;
		if(RK3588_dma_last >= RK3588_DMA_BUF_SIZE) {
			RK3588_dma_last = 0;
		}

		/* 帧头锚定 + 重同步 */
		if(RK3588_flag == 0) {
			if(ch == 0x55) {
				RK3588_RXData[RK3588_flag++] = ch;
			}
		} else if(RK3588_flag == 1) {
			if(ch == 0xAA) {
				RK3588_RXData[RK3588_flag++] = ch;
			} else if(ch == 0x55) {
				RK3588_RXData[0] = ch;              /* 还是帧头1，不重新开始 */
			} else {
				RK3588_flag = 0;                    /* 重新找帧头 */
			}
		} else {
			RK3588_RXData[RK3588_flag++] = ch;
		}

		if(RK3588_flag >= RK3588_FRAME_LEN) {
			break;                                  /* 收满一帧，剩下的字节留给下次 */
		}
	}
}
