#include "millimeter.h"
#include "gd32f10x_eval.h"
#include "gd32f10x_gpio.h"
#include "systick.h"
#include <string.h>
#include <stdio.h>
#include "main.h"

uint8_t 	LD2410B_HM_OUT = 0;

uint8_t LD2410B_Command[12][30] = {
/* 0: 使能配置命令(14) */
{0XFD,0XFC,0XFB,0XFA,0X04,0X00,0XFF,0X00,0X01,0X00,0X04,0X03,0X02,0X01},

/* 1: 结束配置命令(12)*/
{0XFD,0XFC,0XFB,0XFA,0X02,0X00,0XFE,0X00,0X04,0X03,0X02,0X01},

/* 2: 最大距离门与无人持续时间参数配置命令(30) */
{0XFD,0XFC,0XFB,0XFA,0X14,0X00,0X60,0X00,0X00,0X00,0X08,0X00,0X00,0X00,0X01,0X00,0X08,0X00,0X00,0X00,0X02,0X00,0X05,0X00,0X00,0X00,0X04,0X03,0X02,0X01},
	
/* 3: 读取参数命令(12) */
{0xfd,0xfc,0xfb,0xfa,0x02,0x00,0x61,0x00,0x04,0x03,0x02,0x01},

/* 4: 使能工程模式命令(12) */
{0xfd,0xfc,0xfb,0xfa,0x02,0x00,0x62,0x00,0x04,0x03,0x02,0x01},

/* 5: 关闭工程模式命令(12) */
{0xfd,0xfc,0xfb,0xfa,0x02,0x00,0x63,0x00,0x04,0x03,0x02,0x01},

/* 6: 距离门灵敏度配置命令(30) */
{0XFD,0XFC,0XFB,0XFA,0X14,0X00,0X64,0X00,0X00,0X00,0X03,0X00,0X00,0X00,0X01,0X00,0X28,0X00,0X00,0X00,0X02,0X00,0X28,0X00,0X00,0X00,0X04,0X03,0X02,0X01},

/* 7: 读取固件版本命令(12) */
{0xfd,0xfc,0xfb,0xfa,0x02,0x00,0xa0,0x00,0x04,0x03,0x02,0x01},

/* 8: 设置距离分辨率命令(14) */
{0xfd,0xfc,0xfb,0xfa,0x04,0x00,0xaa,0x00,0x00,0x00,0x04,0x03,0x02,0x01},

/* 9: 读取距离分辨率命令(12) */
{0xfd,0xfc,0xfb,0xfa,0x02,0x00,0xab,0x00,0x04,0x03,0x02,0x01},

/* 10: 重启雷达命令(12) */
{0xfd,0xfc,0xfb,0xfa,0x02,0x00,0xa3,0x00,0x04,0x03,0x02,0x01},

/* 11: 恢复出厂设置命令(12) */
{0xfd,0xfc,0xfb,0xfa,0x02,0x00,0xa2,0x00,0x04,0x03,0x02,0x01}
};

/*!
    \brief      进入LD2410B配置模式
    \details    发送使能配置命令，无需等待应答
    \param[in]  无
    \param[out] 无
    \retval     无
*/
void LD2410B_StartConfigMode(void)
{
    // 发送使能配置命令(14字节)，无需等待应答
    USART_SendData(LD2410B_COM2, LD2410B_Command[0], 14);
    delay_1ms(10); 

	USART_SendData(RK3588_COM0, LD2410B_Command[0], 14);
    delay_1ms(10); 
}

/*!
    \brief      退出LD2410B配置模式
    \details    发送结束配置命令，无需等待应答
    \param[in]  无
    \param[out] 无
    \retval     无
*/
void LD2410B_ExitConfigMode(void)
{
    // 发送结束配置命令(12字节)，无需等待应答
    USART_SendData(LD2410B_COM2, LD2410B_Command[1], 12);
    delay_1ms(10); 
	
	USART_SendData(RK3588_COM0, LD2410B_Command[1], 12);
    delay_1ms(10); 
}

/*!
    \brief      设置最大距离门和无人持续时间
    \details    配置最远检测距离门和无人状态持续时间，无需等待应答
    \param[in]  max_distance_gate: 最大距离门(1-8)
    \param[in]  no_target_time: 无人持续时间(秒)
    \param[out] 无
    \retval     无
*/
void LD2410B_SetMaxDistanceAndTime(uint8_t max_distance_gate, uint32_t no_target_time)
{
    // 复制基础命令
    uint8_t cmd[30];
    memcpy(cmd, LD2410B_Command[2], 30);
    
    // 修改距离门参数(第11个字节，索引10)
    cmd[10] = max_distance_gate;
    cmd[16] = max_distance_gate;
    
    // 修改无人持续时间(小端序，索引22-25)
    cmd[22] = (no_target_time >> 0) & 0xFF;
    cmd[23] = (no_target_time >> 8) & 0xFF;
    cmd[24] = (no_target_time >> 16) & 0xFF;
    cmd[25] = (no_target_time >> 24) & 0xFF;
    
    // 发送配置命令，无需等待应答
    USART_SendData(LD2410B_COM2, cmd, 30);
    delay_1ms(10);
}

/*!
    \brief      读取LD2410B当前配置参数
    \details    发送读取参数命令，无需等待应答
    \param[in]  无
    \param[out] 无
    \retval     无
*/
void LD2410B_ReadParameters(void)
{
    // 发送读取参数命令(12字节)，无需等待应答
    USART_SendData(LD2410B_COM2, LD2410B_Command[3], 12);
    delay_1ms(10);
}

/*!
    \brief      使能LD2410B工程模式
    \details    发送使能工程模式命令，无需等待应答
    \param[in]  无
    \param[out] 无
    \retval     无
*/
void LD2410B_EnableEngineeringMode(void)
{
    // 发送使能工程模式命令(12字节)，无需等待应答
    USART_SendData(LD2410B_COM2, LD2410B_Command[4], 12);
    delay_1ms(10);
}

/*!
    \brief      关闭LD2410B工程模式
    \details    发送关闭工程模式命令，无需等待应答
    \param[in]  无
    \param[out] 无
    \retval     无
*/
void LD2410B_DisableEngineeringMode(void)
{
    // 发送关闭工程模式命令(12字节)，无需等待应答
    USART_SendData(LD2410B_COM2, LD2410B_Command[5], 12);
    delay_1ms(10);
}

/*!
    \brief      配置指定距离门的灵敏度
    \details    设置指定距离门的运动和静止目标检测灵敏度，无需等待应答
    \param[in]  gate_num: 距离门编号(1-8)
    \param[in]  move_sensitivity: 运动灵敏度(1-100)
    \param[in]  static_sensitivity: 静止灵敏度(1-100)
    \param[out] 无
    \retval     无
*/
void LD2410B_SetGateSensitivity(uint8_t gate_num, uint32_t move_sensitivity, uint32_t static_sensitivity)
{
    // 复制基础命令
    uint8_t cmd[30];
    memcpy(cmd, LD2410B_Command[6], 30);
    
    // 修改距离门编号(索引10)
    cmd[10] = gate_num;
    
    // 修改运动灵敏度参数(小端序，索引16-19)
    cmd[16] = (move_sensitivity >> 0) & 0xFF;
    cmd[17] = (move_sensitivity >> 8) & 0xFF;
    cmd[18] = (move_sensitivity >> 16) & 0xFF;
    cmd[19] = (move_sensitivity >> 24) & 0xFF;
    
    // 修改静止灵敏度参数(小端序，索引22-25)
    cmd[22] = (static_sensitivity >> 0) & 0xFF;
    cmd[23] = (static_sensitivity >> 8) & 0xFF;
    cmd[24] = (static_sensitivity >> 16) & 0xFF;
    cmd[25] = (static_sensitivity >> 24) & 0xFF;
    
    // 发送配置命令，无需等待应答
    USART_SendData(LD2410B_COM2, cmd, 30);
    delay_1ms(10);
}

/*!
    \brief      读取LD2410B固件版本
    \details    发送版本查询命令，无需等待应答（模块会返回版本帧）
    \param[in]  无
    \param[out] 无
    \retval     无
*/
void LD2410B_GetVersion(void)
{
    // 发送读取版本命令(12字节)，无需等待应答
    USART_SendData(LD2410B_COM2, LD2410B_Command[7], 12);
    delay_1ms(10); 
	
	USART_SendData(RK3588_COM0, LD2410B_Command[7], 12);
    delay_1ms(10); 
}

/*!
    \brief      设置LD2410B距离分辨率
    \details    配置距离分辨率（0=0.75m/门，1=0.2m/门），需重启后生效，无需等待应答
    \param[in]  resolution: 分辨率（0或1）
    \param[out] 无
    \retval     无
*/
void LD2410B_SetResolution(uint8_t resolution)
{
    // 复制基础命令（14字节）
    uint8_t cmd[14];
    memcpy(cmd, LD2410B_Command[8], 14);
    
    // 修改分辨率参数（索引8）
    cmd[8] = resolution;
    
    // 发送设置分辨率命令，无需等待应答
    USART_SendData(LD2410B_COM2, cmd, 14);
    delay_1ms(10); 
}

/*!
    \brief      读取LD2410B当前距离分辨率
    \details    发送分辨率查询命令，无需等待应答（模块会返回分辨率帧）
    \param[in]  无
    \param[out] 无
    \retval     无
*/
void LD2410B_ReadResolution(void)
{
    // 发送读取分辨率命令(12字节)，无需等待应答
    USART_SendData(LD2410B_COM2, LD2410B_Command[9], 12);
    delay_1ms(10); 
}

/*!
    \brief      重启LD2410B雷达模块
    \details    发送重启命令，无需等待应答（重启后配置生效）
    \param[in]  无
    \param[out] 无
    \retval     无
*/
void LD2410B_Reboot(void)
{
    // 发送重启命令(12字节)，无需等待应答
    USART_SendData(LD2410B_COM2, LD2410B_Command[10], 12);
    delay_1ms(10); 
}

/*!
    \brief      恢复LD2410B出厂设置
    \details    发送恢复出厂命令，无需等待应答（恢复后自动重启，配置重置为默认）
    \param[in]  无
    \param[out] 无
    \retval     无
*/
void LD2410B_RestoreFactory(void)
{
    // 发送恢复出厂命令(12字节)，无需等待应答
    USART_SendData(LD2410B_COM2, LD2410B_Command[11], 12);
    delay_1ms(10); 
}

/*!
    \brief      初始化LD2410B毫米波雷达模块
    \retval     无
*/
void LD2410B_Init(void)
{
    /* OUT脚输出状态：0无人，1有人 */
	gd_eval_key_init(HM_OUT, KEY_MODE_GPIO);
	
//	/* USART中断配置 */
//    nvic_irq_enable(LD2410B_COM2_IRQn, 0, 1);
//	
///***************************************************************************************/		
//    /* 配置串口，波特率256000（LD2410B默认配置波特率） */

////	gpio_pin_remap_config(USART2, ENABLE);
////	gd_eval_com_init(LD2410B_COM2, 256000);
///***************************************************************************************/	
//	/* 配置串口，波特率256000（LD2410B默认配置波特率） */
//	
//	rcu_periph_clock_enable(RCU_GPIOD);
//	rcu_periph_clock_enable(RCU_USART2);
//	rcu_periph_clock_enable(RCU_AF);
//	
//	/* USART接口重映射 */
//	gpio_pin_remap_config(GPIO_USART2_FULL_REMAP, ENABLE);
//	
//	/* connect port to USARTx_Tx */
//	gpio_init(GPIOD, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_8);
//	
//	/* connect port to USARTx_Rx */
//	gpio_init(GPIOD, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, GPIO_PIN_9);

//	/* USART configure */
//	usart_deinit(USART2);
//	usart_baudrate_set(USART2, 256000);
//	usart_receive_config(USART2, USART_RECEIVE_ENABLE);
//	usart_transmit_config(USART2, USART_TRANSMIT_ENABLE);
//	usart_enable(USART2);
///***************************************************************************************/

//    /* 使能USART接收缓冲区非空中断（用于接收模块应答/状态帧） */  
//	usart_interrupt_enable(LD2410B_COM2, USART_INT_RBNE);
//	 
//    /* 初始化发送/接收缓冲区 */
//    memset(ld2410b_rx_buffer, 0, sizeof(ld2410b_rx_buffer));
//    memset(ld2410b_tx_buffer, 0, sizeof(ld2410b_tx_buffer));
//    ld2410b_rx_index = 0;

//    /* 等待模块上电稳定（必要延时，避免指令发送失败） */
//    delay_1ms(100);

//    /* 1. 进入配置模式 */
//    LD2410B_StartConfigMode();
//    delay_1ms(20); // 等待模式切换完成

//    /* 2. 最大距离门，无人持续时间配置 */
//    LD2410B_SetMaxDistanceAndTime(1, 1);
//    delay_1ms(10);
//	
//    // 默认使能工程模式
//    LD2410B_EnableEngineeringMode();
//    delay_1ms(10);
//	
//    // 1-8号距离门灵敏度设为50（平衡检测精度与抗干扰）
//    for(uint8_t gate = 1; gate <= 8; gate++)
//    {
//        LD2410B_SetGateSensitivity(gate, 80, 80);
//        delay_1ms(5);
//    }

//    /* 3. 退出配置模式，切换到正常工作模式 */
//    LD2410B_ExitConfigMode();
//    delay_1ms(20);

}

//void LD2410B_COM2_IRQHandler(void)
//{
//    if(RESET != usart_interrupt_flag_get(LD2410B_COM2, USART_INT_FLAG_RBNE)) {
//        

//    }
//}
