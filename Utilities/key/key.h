#ifndef __KEY_H
#define __KEY_H

#ifdef __cplusplus
extern "C" {
#endif

#include "gd32f10x.h"
#include "gd32f10x_eval.h"
#include "systick.h"

// 按键引脚定义（根据硬件实际连接修改，示例为GPIOE7~10）
#define KEY1_GPIO_PORT    GPIOD
#define KEY1_GPIO_PIN     GPIO_PIN_12
#define KEY2_GPIO_PORT    GPIOD
#define KEY2_GPIO_PIN     GPIO_PIN_13
#define KEY3_GPIO_PORT    GPIOD
#define KEY3_GPIO_PIN     GPIO_PIN_14
#define KEY4_GPIO_PORT    GPIOD
#define KEY4_GPIO_PIN     GPIO_PIN_15

// 按键读取宏（上拉输入模式：按键按下时引脚为低电平）
#define READ_K1()         (gpio_input_bit_get(KEY1_GPIO_PORT, KEY1_GPIO_PIN) == RESET ? 1 : 0)
#define READ_K2()         (gpio_input_bit_get(KEY2_GPIO_PORT, KEY2_GPIO_PIN) == RESET ? 1 : 0)
#define READ_K3()         (gpio_input_bit_get(KEY3_GPIO_PORT, KEY3_GPIO_PIN) == RESET ? 1 : 0)
#define READ_K4()         (gpio_input_bit_get(KEY4_GPIO_PORT, KEY4_GPIO_PIN) == RESET ? 1 : 0)

// 函数声明
void KEY_Init(void);                  // 按键初始化
uint8_t Key_Scan(uint8_t Mode);       // 按键扫描（Mode:0=按下返回 1=松开返回）

#ifdef __cplusplus
}
#endif

#endif
