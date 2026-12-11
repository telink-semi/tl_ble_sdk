/********************************************************************************************************
 * @file    dma_reg.h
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
#ifndef DMA_REG_H
#define DMA_REG_H
#include "soc.h"

/*******************************      dma registers: 0xc00      ******************************/
#define reg_dma_addr(i) REG_ADDR16(((i) == 6 ? 0xc58 : ((i) == 7 ? 0xc18 : (0xc00 + (i) * 4))))
#define reg_dma_size(i) REG_ADDR8(((i) == 6 ? 0xc5a : ((i) == 7 ? 0xc1a : (0xc02 + (i) * 4))))
#define reg_dma_mode(i) REG_ADDR8((i) == 6 ? 0xc5b : ((i) == 7 ? 0xc1b : (0xc03 + (i) * 4)))

enum
{
    FLD_DMA_WR_MEM      = BIT(0),
    FLD_DMA_PINGPONG_EN = BIT(1),
    FLD_DMA_AUTO_MODE   = BIT(3),
    FLD_DMA_ADR_ACK     = BIT_RNG(6, 7),
};

#define reg_dma_t_addr  REG_ADDR16(0xc1c)
#define reg_dma_t_size  REG_ADDR8(0xc1e)

#define reg_dma_chn_en       REG_ADDR8(0xc20)
#define reg_dma_chn_irq_msk  REG_ADDR8(0xc21)
#define reg_dma_tx_en        REG_ADDR8(0xc22)

enum
{
    FLD_DMA_TX_EN_COMMIT = BIT(0),
    FLD_DMA_TX_EN_MULTI  = BIT(1),
    FLD_DMA_TX_EN_BUFF   = BIT_RNG(2,3),
    FLD_DMA_RX_EN_COMMIT = BIT(4),
};

#define reg_dma_ctrl       REG_ADDR8(0xc23)
#define reg_dma_tx_rdy0    REG_ADDR8(0xc24)
#define reg_dma_tx_rdy1    REG_ADDR8(0xc25)
#define reg_dma_rx_rdy0    REG_ADDR8(0xc26)
#define reg_dma_rx_rdy1    REG_ADDR8(0xc27)

#define reg_dma_irq_status reg_dma_rx_rdy0

#define reg_dma_rx_rptr    REG_ADDR8(0xc28)
#define reg_dma_rx_wptr    REG_ADDR8(0xc29)
#define reg_dma_tx_rptr    REG_ADDR8(0xc2a)
#define reg_dma_tx_wptr    REG_ADDR8(0xc2b)
#define reg_dma_tx_fifo    REG_ADDR16(0xc2c)

enum
{
    FLD_DMA_RPTR_CLR  = BIT(4),
    FLD_DMA_RPTR_NEXT = BIT(5),
    FLD_DMA_RPTR_SET  = BIT(6),
};

#define reg_rf_multi_dma_tx_wptr(i) REG_ADDR8(0xc30 + i)
#define reg_rf_multi_dma_tx_rptr(i) REG_ADDR8(0xc38 + i) //This definition is used for the multiceiver function of RF.
                                                         //The "i" is represent different pipe id.

#define reg_dma_addrHi(i) REG_ADDR8((i) == 6 ? 0xc49 : ((i) == 7 ? 0xc48 : (0xc40 + (i))))
#define reg_dma_ta_addrHi REG_ADDR8(0xc46)
#define reg_dma_a3_addrHi REG_ADDR8(0xc47)
#define reg_dma_ch_sel(i) REG_ADDR8(0xc50 + (i))

#endif
