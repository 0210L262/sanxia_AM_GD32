/*!
    \file    gd32f10x_eval.h
*/


#ifndef GD32F10X_EVAL_H
#define GD32F10X_EVAL_H

#ifdef cplusplus
 extern "C" {
#endif

#include "gd32f10x.h"
     
/* exported types */
typedef enum 
{
    LED2 = 0,
    LED3 = 1,
    LED4 = 2,
    LED5 = 3
} led_typedef_enum;

typedef enum 
{
	SW1 	= 0,
	SW2 	= 1,
	SW3		= 2,
	SW4 	= 3,
	HM_OUT	= 4
} key_typedef_enum;

typedef enum 
{
    KEY_MODE_GPIO = 0,
    KEY_MODE_EXTI = 1
} keymode_typedef_enum;

/* eval board low layer led */
#define LEDn                     	4U

#define LED2_PIN                 	GPIO_PIN_0
#define LED2_GPIO_PORT           	GPIOC
#define LED2_GPIO_CLK            	RCU_GPIOC
  
#define LED3_PIN                 	GPIO_PIN_2
#define LED3_GPIO_PORT           	GPIOC
#define LED3_GPIO_CLK              	RCU_GPIOC
  
#define LED4_PIN                  	GPIO_PIN_0
#define LED4_GPIO_PORT           	GPIOE
#define LED4_GPIO_CLK            	RCU_GPIOE
  
#define LED5_PIN                  	GPIO_PIN_1
#define LED5_GPIO_PORT           	GPIOE
#define LED5_GPIO_CLK             	RCU_GPIOE

/* ´®¿Ú */
#define COMn                     	5U

//Alternate
#define UART_M7_COM1              	USART1
#define UART_M7_COM1_CLK          	RCU_USART1
#define UART_M7_COM1_TX_PIN       	GPIO_PIN_2
#define UART_M7_COM1_RX_PIN       	GPIO_PIN_3
#define UART_M7_COM1_GPIO_PORT 		GPIOA
#define UART_M7_COM1_GPIO_CLK   	RCU_GPIOA
#define UART_M7_COM1_IRQn         	USART1_IRQn
#define UART_M7_COM1_IRQHandler 	USART1_IRQHandler

//Alternate
#define RK3588_COM0              	USART0
#define RK3588_COM0_CLK          	RCU_USART0
#define RK3588_COM0_TX_PIN       	GPIO_PIN_9
#define RK3588_COM0_RX_PIN       	GPIO_PIN_10
#define RK3588_COM0_GPIO_PORT 		GPIOA
#define RK3588_COM0_GPIO_CLK   		RCU_GPIOA
#define RK3588_COM0_IRQn         	USART0_IRQn
#define RK3588_COM0_IRQHandler 		USART0_IRQHandler

//Remap
#define RS485_COM2					USART2
#define RS485_COM2_CLK				RCU_USART2
#define RS485_COM2_TX_PIN			GPIO_PIN_8
#define RS485_COM2_RX_PIN			GPIO_PIN_9
#define RS485_COM2_GPIO_PORT		GPIOD
#define RS485_COM2_GPIO_CLK   		RCU_GPIOD
#define RS485_COM2_IRQn				USART2_IRQn
#define RS485_COM2_IRQHandler 		USART2_IRQHandler

//Alternate
#define UART_LCD_COM3             	UART3
#define UART_LCD_COM3_CLK          	RCU_UART3
#define UART_LCD_COM3_TX_PIN      	GPIO_PIN_10
#define UART_LCD_COM3_RX_PIN       	GPIO_PIN_11
#define UART_LCD_COM3_GPIO_PORT    	GPIOC
#define UART_LCD_COM3_GPIO_CLK   	RCU_GPIOC

//Alternate
#define ZIGBEE_COM4             	UART4
#define ZIGBEE_COM4_CLK          	RCU_UART4
#define ZIGBEE_COM4_TX_PIN      	GPIO_PIN_12
#define ZIGBEE_COM4_RX_PIN       	GPIO_PIN_2
#define ZIGBEE_COM4_GPIO_TX_PORT	GPIOC
#define ZIGBEE_COM4_GPIO_RX_PORT	GPIOD
#define ZIGBEE_COM4_GPIO_TX_CLK		RCU_GPIOC
#define ZIGBEE_COM4_GPIO_RX_CLK		RCU_GPIOD

/* °´¼ü */
#define KEYn                    	5U

#define SW1_KEY_PIN               	GPIO_PIN_12
#define SW1_KEY_GPIO_PORT         	GPIOD
#define SW1_KEY_GPIO_CLK         	RCU_GPIOD
#define SW1_KEY_EXTI_LINE          	EXTI_12
#define SW1_KEY_EXTI_PORT_SOURCE  	GPIO_PORT_SOURCE_GPIOD
#define SW1_KEY_EXTI_PIN_SOURCE   	GPIO_PIN_SOURCE_12
#define SW1_KEY_EXTI_IRQn         	EXTI10_15_IRQn  

#define SW2_KEY_PIN                	GPIO_PIN_13
#define SW2_KEY_GPIO_PORT        	GPIOD
#define SW2_KEY_GPIO_CLK         	RCU_GPIOD
#define SW2_KEY_EXTI_LINE          	EXTI_13
#define SW2_KEY_EXTI_PORT_SOURCE	GPIO_PORT_SOURCE_GPIOD
#define SW2_KEY_EXTI_PIN_SOURCE   	GPIO_PIN_SOURCE_13
#define SW2_KEY_EXTI_IRQn     		EXTI10_15_IRQn

#define SW3_KEY_PIN                	GPIO_PIN_14
#define SW3_KEY_GPIO_PORT          	GPIOD
#define SW3_KEY_GPIO_CLK          	RCU_GPIOD
#define SW3_KEY_EXTI_LINE        	EXTI_14
#define SW3_KEY_EXTI_PORT_SOURCE	GPIO_PORT_SOURCE_GPIOD
#define SW3_KEY_EXTI_PIN_SOURCE  	GPIO_PIN_SOURCE_14
#define SW3_KEY_EXTI_IRQn        	EXTI10_15_IRQn

#define SW4_KEY_PIN                	GPIO_PIN_15
#define SW4_KEY_GPIO_PORT          	GPIOD
#define SW4_KEY_GPIO_CLK          	RCU_GPIOD
#define SW4_KEY_EXTI_LINE        	EXTI_15
#define SW4_KEY_EXTI_PORT_SOURCE	GPIO_PORT_SOURCE_GPIOD
#define SW4_KEY_EXTI_PIN_SOURCE  	GPIO_PIN_SOURCE_15
#define SW4_KEY_EXTI_IRQn        	EXTI10_15_IRQn

#define HM_OUT_KEY_PIN            	GPIO_PIN_15
#define HM_OUT_KEY_GPIO_PORT      	GPIOB
#define HM_OUT_KEY_GPIO_CLK       	RCU_GPIOB
#define HM_OUT_KEY_EXTI_LINE     	EXTI_15
#define HM_OUT_KEY_EXTI_PORT_SOURCE	GPIO_PORT_SOURCE_GPIOB
#define HM_OUT_KEY_EXTI_PIN_SOURCE 	GPIO_PIN_SOURCE_15
#define HM_OUT_KEY_EXTI_IRQn      	EXTI10_15_IRQn

/* function declarations */
/* configure led GPIO */
void gd_eval_led_init(led_typedef_enum lednum);
/* turn on selected led */
void gd_eval_led_on(led_typedef_enum lednum);
/* turn off selected led */
void gd_eval_led_off(led_typedef_enum lednum);
/* toggle the selected led */
void gd_eval_led_toggle(led_typedef_enum lednum);
/* configure key */
void gd_eval_key_init(key_typedef_enum key_num, keymode_typedef_enum key_mode);
/* return the selected key state */
uint8_t gd_eval_key_state_get(key_typedef_enum key);
/* configure COM port */
void gd_eval_com_init(uint32_t com,uint32_t baudval);

#ifdef cplusplus
}
#endif

#endif /* GD32F10X_EVAL_H */
