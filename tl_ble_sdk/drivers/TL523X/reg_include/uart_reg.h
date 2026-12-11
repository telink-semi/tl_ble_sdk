/********************************************************************************************************
 * @file    uart_reg.h
 *
 * @brief   This is the header file for tl523x
 *
 * @author  Driver Group
 * @date    2026
 *
 * @par     Copyright (c) 2026, Telink Semiconductor (Shanghai) Co., Ltd. ("TELINK")
 *
 *          Licensed under the Apache License, Version 2.0 (the "License");
 *          you may not use this file except in compliance with the License.
 *          You may obtain a copy of the License at
 *
 *              http://www.apache.org/licenses/LICENSE-2.0
 *
 *          Unless required by applicable law or agreed to in writing, software
 *          distributed under the License is distributed on an "AS IS" BASIS,
 *          WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *          See the License for the specific language governing permissions and
 *          limitations under the License.
 *
 *******************************************************************************************************/
#ifndef UART_REG_H
#define UART_REG_H
#include "soc.h"

/*******************************      uart0 registers: 0x90      ******************************/
/*******************************      uart1 registers: 0xc0      ******************************/
#define uart_base_addr(i) (0x90 + ((i) * 0x30)) /* uart[0-1] */

#define reg_uart_data_buf0(i)       REG_ADDR8(uart_base_addr(i) + 0x00)
#define reg_uart_data_buf1(i)       REG_ADDR8(uart_base_addr(i) + 0x01)
#define reg_uart_data_buf2(i)       REG_ADDR8(uart_base_addr(i) + 0x02)
#define reg_uart_data_buf3(i)       REG_ADDR8(uart_base_addr(i) + 0x03)
#define reg_uart_data_buf(i, j)     REG_ADDR8(uart_base_addr(i) + (j)) /* uart[0-1] buf[0-3] */

#define reg_uart_clk_div(i)         REG_ADDR16(uart_base_addr(i) + 0x04)

enum
{
    FLD_UART_CLK_DIV = BIT_RNG(0, 14),
    FLD_UART_CLK_DIV_EN = BIT(15)
};

#define reg_uart_ctrl0(i)           REG_ADDR8(uart_base_addr(i) + 0x06)

enum
{
    FLD_UART_BPWC = BIT_RNG(0, 3),
    FLD_UART_RX_DMA_EN = BIT(4),
    FLD_UART_TX_DMA_EN = BIT(5),
    FLD_UART_RX_IRQ_EN = BIT(6),
    FLD_UART_TX_IRQ_EN = BIT(7),
};

#define reg_uart_ctrl1(i)           REG_ADDR8(uart_base_addr(i) + 0x07)

enum
{
    FLD_UART_CTRL1_CTS_SELECT = BIT(0),
    FLD_UART_CTRL1_CTS_EN = BIT(1),
    FLD_UART_CTRL1_PARITY_EN = BIT(2),
    FLD_UART_CTRL1_PARITY_POLARITY = BIT(3), // 1:odd parity   0:even parity
    FLD_UART_CTRL1_STOP_BIT = BIT_RNG(4, 5),
    FLD_UART_CTRL1_TTL = BIT(6),
    FLD_UART_CTRL1_LOOPBACK = BIT(7),
};

#define reg_uart_ctrl2(i)           REG_ADDR8(uart_base_addr(i) + 0x08)

enum
{
    FLD_UART_CTRL2_RTS_TRIG_LVL = BIT_RNG(0, 3),
    FLD_UART_CTRL2_RTS_PARITY = BIT(4),
    FLD_UART_CTRL2_RTS_MANUAL_VAL = BIT(5),
    FLD_UART_CTRL2_RTS_MANUAL_EN = BIT(6),
    FLD_UART_CTRL2_RTS_EN = BIT(7),
};

#define reg_uart_ctrl3(i)           REG_ADDR8(uart_base_addr(i) + 0x09)

enum
{
    FLD_UART_RX_IRQ_TRIG_LEV = BIT_RNG(0, 3),
    FLD_UART_TX_IRQ_TRIG_LEV = BIT_RNG(4, 7),
};

#define reg_uart_rx_timeout0(i)     REG_ADDR8(uart_base_addr(i) + 0x0A)

enum
{
    FLD_UART_TIMEOUT_BW = BIT_RNG(0, 7),
};

#define reg_uart_rx_timeout1(i)     REG_ADDR8(uart_base_addr(i) + 0x0B)

enum
{
    FLD_UART_TIMEOUT_MUL = BIT_RNG(0, 1),
    FLD_URAT_RXDONE_RTS_EN = BIT(2),
    FLD_URAT_RXTIMEOUT_RTS_EN = BIT(3),
    FLD_UART_MASK_RXDONE_IRQ = BIT(4),
    FLD_UART_P7816_EN = BIT(5),
    FLD_UART_MASK_TXDONE_IRQ = BIT(6),
    FLD_UART_MASK_ERR_IRQ = BIT(7),
};

#define reg_uart_buf_cnt(i)         REG_ADDR8(uart_base_addr(i) + 0x0C)

enum
{
    FLD_UART_RX_BUF_CNT = BIT_RNG(0, 3),
    FLD_UART_TX_BUF_CNT = BIT_RNG(4, 7),
};

#define reg_uart_status0(i)         REG_ADDR8(uart_base_addr(i) + 0x0D)

enum
{
    FLD_UART_RBCNT = BIT_RNG(0, 2),
    FLD_UART_IRQ_FLAG = BIT(3),
    FLD_UART_WBCNT = BIT_RNG(4, 6),
    FLD_URAT_CLEAR_RXDONE_FLAG = BIT(4),
    FLD_UART_CLEAR_RX_FLAG = BIT(6),
    FLD_UART_RX_ERR_FLAG = BIT(7),
};

#define reg_uart_status1(i)         REG_ADDR8(uart_base_addr(i) + 0x0E)

enum
{
    FLD_UART_TX_DONE = BIT(0),
    FLD_UART_TX_BUF_IRQ = BIT(1),
    FLD_UART_RX_BUF_IRQ = BIT(2),
    FLD_UART_RX_DONE = BIT(3),
    FLD_UART_AUTO_TXCLR_EN = BIT(4),
    FLD_UART_TIMEOUT_EN = BIT(5),
    FLD_UART_AUTO_RXCLR_EN = BIT(6),
    FLD_UART_NDMA_RXDONE_EN = BIT(7),
};

#define reg_uart_state(i)           REG_ADDR8(uart_base_addr(i) + 0x0F)

enum{
    FLD_UART_TSTATE_I        =  BIT_RNG(0,2),
    FLD_UART_RX_FULL         =  BIT(3),
    FLD_UART_RSTATE_I        =  BIT_RNG(4,7),
};
#endif
