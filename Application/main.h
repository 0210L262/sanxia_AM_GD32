/*!
    \file    main.h
    \brief   the header file of main

    \version 2024-12-20, V2.5.0, firmware for GD32F10x
*/

/*
    Copyright (c) 2024, GigaDevice Semiconductor Inc.

    Redistribution and use in source and binary forms, with or without modification,
are permitted provided that the following conditions are met:

    1. Redistributions of source code must retain the above copyright notice, this
       list of conditions and the following disclaimer.
    2. Redistributions in binary form must reproduce the above copyright notice,
       this list of conditions and the following disclaimer in the documentation
       and/or other materials provided with the distribution.
    3. Neither the name of the copyright holder nor the names of its contributors
       may be used to endorse or promote products derived from this software without
       specific prior written permission.

    THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY
OF SUCH DAMAGE.
*/

#ifndef MAIN_H
#define MAIN_H

#include "gd32f10x.h"

/* ===================== 主循环时间片周期（单位 ms） =====================
   基于 TIMER1 的 1ms 时基，main() 里用 gt_get_sub() 判断是否到点 */
#define RK3588_SEND_PERIOD_MS    1500   /* 上报数据到 RK3588 */
#define RS485_QUERY_PERIOD_MS    1600   /* 问询土壤温湿度/PH/NPK 传感器 */
#define BH1750_READ_PERIOD_MS     500   /* 读一次光照 */

/* ===================== 通用串口收发（全部轮询，不使用接收中断） ===================== */
/* 非阻塞读一个字节：有数据返回 1 并写入 *ch，无数据返回 0 */
uint8_t UART_Rx_Poll(uint32_t usart_periph, uint8_t *ch);
/* 阻塞发送一段数据 */
void USART_SendData(uint32_t usart_periph, const uint8_t *data_addr, uint16_t data_len);


#endif /* MAIN_H */
