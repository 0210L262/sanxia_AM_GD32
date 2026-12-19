#include "SteerGear.h"
#include "gd32f10x_timer.h"
#include "Senddata.h"
#include "timer.h"


/**************************************************************
* 功能: 定时器2 PWM初始化
* PB4 = TIM2_CH1
* PB5 = TIM2_CH2
**************************************************************/
void TIM2_PWM_Init(uint32_t arr, uint32_t psc)
{
	timer_parameter_struct timer_init_struct;
    timer_oc_parameter_struct timer_oc_init_struct;

    // 1. 使能时钟
    rcu_periph_clock_enable(RCU_TIMER0);
    rcu_periph_clock_enable(RCU_GPIOE);
    rcu_periph_clock_enable(RCU_AF);   // 重映射需要AF时钟

    // 2. 配置PE13/PE14为复用推挽输出
    gpio_init(GPIOE, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_13);
    gpio_init(GPIOE, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_14);

    // 3. 开启TIMER0重映射（关键！否则PE13/PE14不能作为TIMER0_CH2/CH3）
    gpio_pin_remap_config(GPIO_TIMER0_FULL_REMAP, ENABLE);

    // 4. 定时器基础配置（和你工程写法完全一致）
    timer_deinit(TIMER0);
    timer_init_struct.prescaler        = psc;
    timer_init_struct.period           = arr;
    timer_init_struct.alignedmode      = TIMER_COUNTER_EDGE;
    timer_init_struct.clockdivision    = TIMER_CKDIV_DIV1;
    timer_init_struct.counterdirection = TIMER_COUNTER_UP;
    timer_init(TIMER0, &timer_init_struct);

    // 5. PWM通道配置（CH2 + CH3）
    timer_oc_init_struct.outputstate = TIMER_CCX_ENABLE;

    // PE13 -> TIMER0_CH2
    timer_channel_output_config(TIMER0, TIMER_CH_2, &timer_oc_init_struct);
    timer_channel_output_mode_config(TIMER0, TIMER_CH_2, TIMER_OC_MODE_PWM0);
    timer_channel_output_shadow_config(TIMER0, TIMER_CH_2, TIMER_OC_SHADOW_DISABLE);
	timer_channel_output_pulse_value_config(TIMER0, TIMER_CH_2, 100);

    // PE14 -> TIMER0_CH3
    timer_channel_output_config(TIMER0, TIMER_CH_3, &timer_oc_init_struct);
    timer_channel_output_mode_config(TIMER0, TIMER_CH_3, TIMER_OC_MODE_PWM0);
    timer_channel_output_shadow_config(TIMER0, TIMER_CH_3, TIMER_OC_SHADOW_DISABLE);
	timer_channel_output_pulse_value_config(TIMER0, TIMER_CH_3, 100);

    // 使能主输出保护（TIMER0是高级定时器，必须加）
    timer_primary_output_config(TIMER0, ENABLE);

    // 使能定时器
    timer_enable(TIMER0);
}

/* ===================== 土壤推杆舵机时间片状态 =====================
   原来推到位后要 for(i=0;i<=50;i++) Delay_ms(100) 死等 5 秒，
   主循环会被彻底卡死。现在只记录一个到期时刻，由 St1_Update() 推进。 */
static uint8_t  st1_busy = 0;
static uint32_t st1_tick = 0;

/*
功  能：	土壤舵机
参  数：	state：状态，0x00：回收；0x01：推出
返回值：	无
说  明：	只负责把舵机推到位，回中位由 St1_Update() 在 5 秒后完成
*/
void St1_Ctrl(uint8_t state)
{
	SaveData.soil_sensor = state;

	//回收
	if(state == 0x00)
	{
		timer_channel_output_pulse_value_config(TIMER0, TIMER_CH_2, 17);
		st1_busy = 1;
		st1_tick = gt_get() + ST1_MOVE_MS;
	}
	//推出
	else if(state == 0x01)
	{
		timer_channel_output_pulse_value_config(TIMER0, TIMER_CH_2, 13);
		st1_busy = 1;
		st1_tick = gt_get() + ST1_MOVE_MS;
	}
}

/*
功  能：	推杆舵机时间片推进（主循环调用）
说  明：	运动时间到后把 PWM 回到中位，避免舵机长时间堵转
*/
void St1_Update(void)
{
	if(st1_busy && gt_get_sub(st1_tick) == 0)
	{
		timer_channel_output_pulse_value_config(TIMER0, TIMER_CH_2, 15);
		st1_busy = 0;
	}
}

/*
功  能：	角度舵机
参  数：	angle 角度 0~180
返回值：	无
*/
void St2_Ctrl(uint8_t angle)
{
    // 限制角度范围 0~180，防止越界
    if(angle > 180) angle = 180;

    // 核心：0-180° → 5-25 线性映射公式
    uint16_t pwm_pulse = 5 + (angle * 20) / 180;

    // 输出到定时器3通道2
    timer_channel_output_pulse_value_config(TIMER0, TIMER_CH_3, pwm_pulse);
}
