/********************************************************************************************************
 * @file    dma.h
 *
 * @brief   This is the header file for tl523x
 *
 * @author  Driver Group
 * @date    2024
 *
 * @par     Copyright (c) 2024, Telink Semiconductor (Shanghai) Co., Ltd. ("TELINK")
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
#ifndef DMA_H_
#define DMA_H_

#include "compiler.h"
#include "reg_include/register.h"
#include "reg_include/dma_reg.h"

/**
 * @brief Supports up to 8 DMA channels.
 * @attention 
 *              - channel 0, 2, 4, 6 only support rx; 
 *              - channel 1, 3, 5, 7 only support tx.
 */
typedef enum
{
    DMA0 = 0,
    DMA1,
    DMA2, /**< recommended for bb rx. */
    DMA3, /**< recommended for bb tx. */
    DMA4,
    DMA5,
    DMA6,
    DMA7,
} dma_chn_e;

typedef enum
{
    DMA_BURST_1_WORD = 0,
} dma_burst_size_e;

typedef enum
{
    DMA_REQ_UART0_RX = 0,
    DMA_REQ_UART0_TX,

    DMA_REQ_BB_RX,
    DMA_REQ_BB_TX,

    DMA_REQ_SKE_RX,
    DMA_REQ_SKE_TX,

    DMA_REQ_PWM_TX = 7,
    DMA_REQ_HASH_RX,
    DMA_REQ_HASH_TX,
    DMA_REQ_KEYSCAN_RX,

    DMA_REQ_SAR_RX = 12,

    DMA_REQ_UART1_RX = 14,
    DMA_REQ_UART1_TX,
} dma_req_sel_e;

/**
 * @brief     This function resets the DMA module.
 * @param[in] none
 * @return    none
 */
static inline void dma_reset(void)
{
    reg_rst1 &= (~FLD_RST1_DMA);
    reg_rst1 |= FLD_RST1_DMA;
}
/**
 * @brief     This function performs to enable DMA.
 * @param[in] msk - variable to config.
 * @return    none.
 */
static inline void dma_irq_enable(unsigned int msk)
{
    reg_dma_chn_irq_msk |= msk;
}

/**
 * @brief     This function performs to enable DMA.
 * @param[in] msk - variable to config.
 * @return    none.
 */
static inline void dma_irq_disable(unsigned int msk)
{
    reg_dma_chn_irq_msk &= ~msk;
}

/**
 * @brief      This function servers to enable DMA that selected channel.
 * @param[in] chn - dma channel.
 * @return    none
 */
static inline void dma_chn_en(dma_chn_e chn)
{
    BM_SET(reg_dma_chn_en, BIT(chn));
}

/**
 * @brief      This function servers to disable DMA that selected channel.
 * @param[in] chn - dma channel.
 * @return    none
 */
static inline void dma_chn_dis(dma_chn_e chn)
{
    BM_CLR(reg_dma_chn_en, BIT(chn));
}

/**
 * @brief     This function performs to enable DMA interrupt.
 * @param[in] chn - variable to config the DMA interrupt channel.
 * @param[in] en - en: 1 enable. 0 disable.
 * @return    none.
 */

static inline void dma_chn_irq_enable(dma_chn_e chn, unsigned int en)
{
    (void)chn;
    (void)en;

    reg_dma_irq_status = BIT(chn);

    if (en)
    {
        reg_dma_chn_irq_msk |= BIT(chn);
    } else
    {
        reg_dma_chn_irq_msk &= ~(BIT(chn));
    }
}

/**
 * @brief      Clear IRQ status of uart.
 * @param[in]  irq_src - select tx or rx irq.
 * @return     none
 */

static inline void dma_chn_irq_status_clr(dma_chn_e chn)
{
    reg_dma_irq_status = BIT(chn);
}


/**
 * @brief      Get IRQ status of uart.
 * @param[in]  irq_src - select tx or rx irq.
 * @return     none
 */

static inline unsigned char dma_chn_irq_status_get(dma_chn_e chn)
{
    return reg_dma_irq_status & BIT(chn);
}

/**
 * @brief      This function performs to set DMA buffer address.
 * 
 * @param[in]  chn - dma channel.
 * @param[in]  addr - buffer address.
 */
static inline void dma_set_buff_addr(dma_chn_e chn, unsigned int addr)
{
    reg_dma_addr(chn) = (addr & 0xffff);
    reg_dma_addrHi(chn) = ((addr >> 16) & 0x07);
}

/**
 * @brief      This function performs to set DMA rx buffer size.
 * 
 * @param[in]  chn - dma channel.
 * @param[in]  length - rx buffer size, unit: bytes.
 * @attention 
 *              - The rx buffer size must be a multiple of 16 bytes.
 */
static inline void dma_set_rx_buff_size(dma_chn_e chn, unsigned int length)
{
    if (length > 4080)
    {
        BM_SET(reg_dma_ctrl, BIT(chn));
    }
    else
    {
        BM_CLR(reg_dma_ctrl, BIT(chn));
    }

    BM_SET(reg_dma_mode(chn), FLD_DMA_WR_MEM); /* 1 write to sram. */
    reg_dma_size(chn) = length >> 4;
}

/**
 * @brief      This function performs to set DMA tx buffer size.
 * 
 * @param[in]  chn - dma channel.
 * @param[in]  length - tx buffer size, unit: bytes.
 */
static inline void dma_set_tx_buff_size(dma_chn_e chn, unsigned int length)
{
    (void) length;
    BM_CLR(reg_dma_mode(chn), FLD_DMA_WR_MEM); /* 0, read from sram. */

    /* The value set in the size register must be greater than the actual length to be sent, so it is set to 0x1ff. */
    BM_SET(reg_dma_ctrl, BIT(chn));
    reg_dma_size(chn) = 0xff;
}

/**
 * @brief      This function performs to select DMA request source.
 * 
 * @param[in]  chn - dma channel.
 * @param[in]  req - request source.
 */
static inline void dma_sel_req_func(dma_chn_e chn, dma_req_sel_e req)
{
    reg_dma_ch_sel(chn) = req;
}

#endif /* DMA_H_ */
