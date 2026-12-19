#include "timer.h"
#include "gd32f10x_timer.h"

// 全局时间片变量（每 1ms +1）
volatile uint32_t time_slice = 0;

void TIME1_Init(uint16_t arr,uint16_t psc)
{
    timer_parameter_struct timer_initpara;

    // 时钟使能（GD32写法）
    rcu_periph_clock_enable(RCU_TIMER1);

    // 结构体初始化（GD32必须）
    timer_struct_para_init(&timer_initpara);

    // arr=重装载, psc=预分频
    timer_initpara.prescaler         = psc;
    timer_initpara.alignedmode       = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection  = TIMER_COUNTER_UP;
    timer_initpara.period            = arr;
    timer_initpara.clockdivision     = TIMER_CKDIV_DIV1;
    timer_init(TIMER1, &timer_initpara);

    // 中断配置：这个定时器只作为 ms 时基，不做任何串口/外设操作
    timer_interrupt_enable(TIMER1, TIMER_INT_UP);
    timer_interrupt_flag_clear(TIMER1, TIMER_INT_FLAG_UP);

    // 中断优先级
    nvic_irq_enable(TIMER1_IRQn, 1, 1);

    // 开启定时器
    timer_enable(TIMER1);
}

// 中断服务函数：只累加时基，保持尽量短
// 原来在这里发 RS485 问询帧，已挪到主循环按时间片调度
void TIMER1_IRQHandler(void)
{
    if(timer_interrupt_flag_get(TIMER1, TIMER_INT_FLAG_UP) == SET)
    {
		time_slice++;
		 // 清除标志
        timer_interrupt_flag_clear(TIMER1, TIMER_INT_FLAG_UP);
    }
}


/****************************************************************
功  能：获取全局时间值
参  数：无
返回值：time_slice 当前值（单位 ms，上电起累加）
****************************************************************/
uint32_t gt_get(void)
{
    return time_slice;
}

/****************************************************************
功  能：计算全局时间与指定值的差值，用于主循环时间片调度
参  数：c: 指定的比较值
返回值：还没到点返回剩余 ms，到点（或已过）返回 0
说  明：用有符号差值比较，time_slice 回绕时也不会卡死
****************************************************************/
uint32_t gt_get_sub(uint32_t c)
{
    int32_t diff = (int32_t)(c - time_slice);

    return (diff > 0) ? (uint32_t)diff : 0;
}
