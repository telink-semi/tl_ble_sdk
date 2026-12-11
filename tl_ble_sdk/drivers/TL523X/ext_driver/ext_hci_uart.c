/********************************************************************************************************
 * @file    ext_hci_uart.c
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
#include "ext_hci_uart.h"
#include "lib/include/plic.h"
#include "clock.h"


#ifndef HCI_UART_EXT_DRIVER_EN
#define HCI_UART_EXT_DRIVER_EN  0
#endif

#ifndef HCI_TR_EN
#define HCI_TR_EN               0
#endif


#if (HCI_UART_EXT_DRIVER_EN||HCI_TR_EN)
/**
 * @brief  UART Select interface
 */
#ifndef  EXT_HCI_UART_CHANNEL
#define  EXT_HCI_UART_CHANNEL               UART0
#endif

#ifndef  EXT_HCI_UART_IRQ
#define  EXT_HCI_UART_IRQ                   IRQ_UART0
#endif

#ifndef  EXT_HCI_UART_DMA_CHN_RX
#define  EXT_HCI_UART_DMA_CHN_RX            DMA2   //uart dma
#endif

#ifndef  EXT_HCI_UART_DMA_CHN_TX
#define  EXT_HCI_UART_DMA_CHN_TX            DMA3
#endif

/*** RTS ***/
#define RTS_INVERT    1 /*!< 0: RTS PIN will change from low to high. !! use for RTS auto mode(default auto mode)*/
#define RTS_THRESH    5 /*!< RTS trigger threshold. range: 1-16. */
/*** CTS ***/
#define STOP_VOLT     1         //0 :Low level stops TX.  1 :High level stops TX.

/**
 * @brief  Maximum payload length that can be sent in one DMA transfer.
 * @note   TL523X uart_send_dma() requires the first 4 bytes of the DMA buffer to
 *         store the send length, while the caller only provides the payload,
 *         so a bounce buffer is used to prepend the length field.
 */
#define EXT_HCI_UART_TX_BUF_SIZE    300

_attribute_data_retention_sec_ static volatile unsigned char  uart_dma_send_flag = 1;
_attribute_data_retention_sec_ static volatile CpltCallback   RxCpltCallback;
_attribute_data_retention_sec_ static volatile CpltCallback   TxCpltCallback;
_attribute_data_retention_sec_ static volatile unsigned char  *ReceAddr;

_attribute_data_retention_sec_
static unsigned char ext_hci_uartTxBuf[4 + EXT_HCI_UART_TX_BUF_SIZE] __attribute__((aligned(4)));

/**
 * @brief   hci uart initialization
 * @param   none
 * @return  none
 */
ext_hci_StatusTypeDef_e ext_hci_uartInit(ext_hci_InitTypeDef * uart)
{
    /* Check the UART handle allocation */
    if (uart == NULL)
    {
        return EXT_UART_OK;
    }

    uart_gpio_set(EXT_HCI_UART_CHANNEL, (gpio_func_pin_e)uart->tx_Pin, (gpio_func_pin_e)uart->rx_Pin);
    uart_reset(EXT_HCI_UART_CHANNEL);

    uart_init_baudrate(EXT_HCI_UART_CHANNEL, uart->baudrate, (unsigned int)sys_clk.cclk * 1000000, PARITY_NONE, STOP_BIT_ONE);

    uart_set_tx_dma_config(EXT_HCI_UART_CHANNEL, EXT_HCI_UART_DMA_CHN_TX);
    uart_set_rx_dma_config(EXT_HCI_UART_CHANNEL, EXT_HCI_UART_DMA_CHN_RX);
    uart_dma_enable(EXT_HCI_UART_CHANNEL, 1, 1);

    uart_mask_tx_done_irq_enable(EXT_HCI_UART_CHANNEL);
    uart_mask_error_irq_enable(EXT_HCI_UART_CHANNEL);
    plic_interrupt_enable(EXT_HCI_UART_IRQ);

    dma_chn_irq_enable(EXT_HCI_UART_DMA_CHN_RX, 1);
    plic_interrupt_enable(IRQ_DMA);

    core_interrupt_enable();

     //cts function
     if ((uart->HwFlowCtl != 0) && (uart->cts_Pin != 0))
     {
        uart_set_cts(EXT_HCI_UART_CHANNEL, 1, STOP_VOLT, (gpio_func_pin_e)uart->cts_Pin);
     }
     //rts function
     if ((uart->HwFlowCtl != 0) && (uart->rts_Pin != 0))
     {
        uart_set_rts(EXT_HCI_UART_CHANNEL, 1, UART_RTS_MODE_AUTO, RTS_THRESH, RTS_INVERT, (gpio_func_pin_e)uart->rts_Pin);
     }
     uart_dma_send_flag = 1;
     TxCpltCallback = uart->TxCpltCallback;
     RxCpltCallback = uart->RxCpltCallback;
     return EXT_UART_OK;
}

/**
 * @brief  Transmit interrupt function
 */
_attribute_ram_code_sec_ void ext_hci_irq_handler(void){
     if(reg_uart_status1(EXT_HCI_UART_CHANNEL) & FLD_UART_TX_DONE)
     {
         uart_clr_tx_done(EXT_HCI_UART_CHANNEL);
         uart_dma_send_flag = 1;
     }
     if(uart_is_parity_error(EXT_HCI_UART_CHANNEL))
     {
         uart_clear_parity_error(EXT_HCI_UART_CHANNEL);
     }
     if(TxCpltCallback != NULL)
     {
         TxCpltCallback(NULL);
     }
}
PLIC_ISR_REGISTER(ext_hci_irq_handler, EXT_HCI_UART_IRQ )

/**
 * @brief  Receive interrupt function
 */
_attribute_ram_code_sec_noinline_
void ext_hci_dma_irq_handler(void)
{
    if(dma_chn_irq_status_get(EXT_HCI_UART_DMA_CHN_RX)){
         if(uart_is_parity_error(EXT_HCI_UART_CHANNEL))
         {
            uart_clear_parity_error(EXT_HCI_UART_CHANNEL);
         }
         dma_chn_irq_status_clr(EXT_HCI_UART_DMA_CHN_RX);
         if(RxCpltCallback != NULL)
         {
             RxCpltCallback(NULL);
         }
    } // if(dma_chn_irq_status_get(EXT_HCI_UART_DMA_CHN_RX)){
}

PLIC_ISR_REGISTER(ext_hci_dma_irq_handler, IRQ_DMA)


/**
 * @brief  Check whether the transmission is complete
 * @param  none
 * @retval 0: busy  1:idle
 */
unsigned char ext_hci_getTxCompleteDone(void)
{
    return uart_dma_send_flag;
}

/**
 * @brief       This function serves to send data by DMA, this function tell the DMA to get data from the RAM and start.
 * @param[in]   addr     - pointer to the buffer containing data need to send.
 * @param[in]   len      - DMA transmission length.
 * @return      1  dma start send.
 *              0  the length is error.
 * @note        addr: must be aligned by word (4 bytes), otherwise the program will enter an exception.
 */
_attribute_ram_code_sec_
unsigned char ext_hci_uartSendData(unsigned char *addr, unsigned int len)
{
    unsigned int i;

    if ((addr == NULL) || (len == 0) || (len > EXT_HCI_UART_TX_BUF_SIZE))
    {
        return 0;
    }

    /* TL523X: the first 4 bytes of the DMA buffer store the send length */
    ext_hci_uartTxBuf[0] = (unsigned char)(len);
    ext_hci_uartTxBuf[1] = (unsigned char)(len >> 8);
    ext_hci_uartTxBuf[2] = (unsigned char)(len >> 16);
    ext_hci_uartTxBuf[3] = (unsigned char)(len >> 24);
    for (i = 0; i < len; i++)
    {
        ext_hci_uartTxBuf[4 + i] = addr[i];
    }

    uart_dma_send_flag = 0;
    uart_send_dma(EXT_HCI_UART_CHANNEL, ext_hci_uartTxBuf);
    return 1;
}

_attribute_ram_code_sec_
void ext_hci_uartReceData(unsigned char *addr, unsigned int len)
{
    if (addr == NULL)
    {
        return;
    }

    /* TL523X: uart_recbuff_init() takes the whole DMA buffer including the
     * leading 4 bytes in which the hardware reports the received length,
     * while the caller passes the data area (buffer + 4) and its usable size */
    uart_recbuff_init(EXT_HCI_UART_CHANNEL, addr - 4, (unsigned short)(len + 4));
    ReceAddr = addr;
}

void ext_hci_uartDisRxIrq(void)
{
   //todo
}
#endif
