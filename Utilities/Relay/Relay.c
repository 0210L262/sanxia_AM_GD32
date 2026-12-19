#include "Relay.h"
#include "Senddata.h"
#include "timer.h"

/* ===================== 继电器脉冲状态机 =====================
   继电器是脉冲型：给一串高低电平脉冲来切换状态。
   原来用 Delay_ms(100) 死等，主循环会被卡住几十到几百 ms，
   串口轮询就收不到数据了。这里改成每次主循环推进一小步。
   电平序列与原实现完全一致，最终都停在高电平结束后的低电平。 */
typedef struct {
    uint32_t port;          // GPIO 端口
    uint32_t pin;           // GPIO 引脚
    uint8_t  busy;          // 0=空闲
    uint8_t  level;         // 当前输出电平
    uint8_t  pulses;        // 还需要输出几个高电平脉冲
    uint32_t next_ms;       // 下次翻转的时刻
} relay_pulse_t;

static relay_pulse_t relay1 = { GPIOD, GPIO_PIN_3,  0, 0, 0, 0 };
static relay_pulse_t relay2 = { GPIOE, GPIO_PIN_15, 0, 0, 0, 0 };

/***********************************************************
*功  能:初始化引脚
*参  数: 无
*返回值: 无
**************************************************************/
void Relay_Init(void)
{
    rcu_periph_clock_enable(RCU_GPIOD);  // 使能GPIOD时钟
    rcu_periph_clock_enable(RCU_GPIOE);  // 使能GPIOE时钟

    gpio_init(GPIOD, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_3);
    gpio_init(GPIOE, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_15);

    // 初始状态置低（继电器默认断开，根据实际硬件极性调整）
    gpio_bit_reset(GPIOD, GPIO_PIN_3);
    gpio_bit_reset(GPIOE, GPIO_PIN_15);
}

/**************************************************************
*功  能:启动一组脉冲（立即拉高，后续电平由 Relay_Update 推进）
*参  数: r -> 继电器；pulses -> 高电平脉冲个数
*返回值: 无
**************************************************************/
static void Relay_Pulse_Start(relay_pulse_t *r, uint8_t pulses)
{
    gpio_bit_set(r->port, r->pin);

    r->level   = 1;
    r->pulses  = pulses;
    r->busy    = 1;
    r->next_ms = gt_get() + RELAY_PULSE_MS;
}

/**************************************************************
*功  能:脉冲状态机推进（主循环调用，不阻塞）
*参  数: r -> 继电器
*返回值: 无
**************************************************************/
static void Relay_Pulse_Update(relay_pulse_t *r)
{
    if(!r->busy || gt_get_sub(r->next_ms)) {
        return;                                 // 空闲或还没到翻转时刻
    }

    if(r->level)
    {
        // 高电平时间到 -> 拉低
        gpio_bit_reset(r->port, r->pin);
        r->level = 0;
        r->pulses--;
        if(0 == r->pulses) {
            r->busy = 0;                        // 最后一个脉冲结束
            return;
        }
    }
    else
    {
        // 低电平时间到 -> 输出下一个脉冲
        gpio_bit_set(r->port, r->pin);
        r->level = 1;
    }

    r->next_ms = gt_get() + RELAY_PULSE_MS;
}

/**************************************************************
*功  能:继电器1控制逻辑（PD3）
*参  数: tp - 控制类型（1:短按逻辑，1个脉冲；非1:双击逻辑，2个脉冲）
*返回值: 无
**************************************************************/
void Relay_Handle1(uint8_t tp)
{
	SaveData.spray_left  = tp;

	Relay_Pulse_Start(&relay1, (tp == 1) ? 1 : 2);
}

/**************************************************************
*功  能:继电器2控制逻辑（PE15）
*参  数: tp - 控制类型（1:短按逻辑，1个脉冲；非1:双击逻辑，2个脉冲）
*返回值: 无
**************************************************************/
void Relay_Handle2(uint8_t tp)
{
	SaveData.spray_right = tp;

	Relay_Pulse_Start(&relay2, (tp == 1) ? 1 : 2);
}

/**************************************************************
*功  能:继电器时间片推进（主循环调用）
*参  数: 无
*返回值: 无
**************************************************************/
void Relay_Update(void)
{
    Relay_Pulse_Update(&relay1);
    Relay_Pulse_Update(&relay2);
}
