/********************************************************************************************************
 * @file    ext_uart.c
 *
 * @brief   This is the source file for BLE SDK
 *
 * @author  BLE GROUP
 * @date    06,2022
 *
 * @par     Copyright (c) 2022, Telink Semiconductor (Shanghai) Co., Ltd. ("TELINK")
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
#include "ext_uart.h"

#include "../driver.h"

#include "common/config/user_config.h"
#include "vendor/common/tlkapi_debug.h"



#if (TLKAPI_DEBUG_ENABLE && (TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_UART))

int lp_uart_init = 0;  //attention: can not be retention data !!!
void uart_debug_init(void)
{
    uart_gpio_set(DEBUG_UART_CHANNEL, TLKAPI_DEBUG_UART_TX_PIN, TLKAPI_DEBUG_UART_RX_PIN);
    uart_reset(DEBUG_UART_CHANNEL);   //will reset uart digital registers, so uart setting must be set after this reset

    uart_init_baudrate(DEBUG_UART_CHANNEL, TLKAPI_DEBUG_UART_BAUDRATE,
                       (unsigned int)sys_clk.cclk * 1000000, PARITY_NONE, STOP_BIT_ONE);

    /* TX only, the debug channel never receives data.
     * Non-DMA mode: bytes are written to the UART data registers directly,
     * so no RAM buffer is needed. uart_reset() clears the hardware index. */
    uart_ndma_clear_tx_index(DEBUG_UART_CHANNEL);

    uart_clr_tx_done(DEBUG_UART_CHANNEL);

    lp_uart_init = 1;
}


void uart_debug_putchar(unsigned char byte)
{
    /* blocks while the TX FIFO is full, then writes the data register */
    uart_ndma_send_byte(DEBUG_UART_CHANNEL, byte);
}


void uart_debug_flush(void)
{
    /* wait for the TX FIFO to drain ... */
    while (reg_uart_buf_cnt(DEBUG_UART_CHANNEL) & FLD_UART_TX_BUF_CNT) {
        ;
    }
    /* ... then one character time (start + 8 data + stop) for the last byte
     * that is still in the shift register */
    delay_us((10 * 1000000 + TLKAPI_DEBUG_UART_BAUDRATE - 1) / TLKAPI_DEBUG_UART_BAUDRATE);
}

#endif

