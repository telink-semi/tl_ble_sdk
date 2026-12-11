/********************************************************************************************************
 * @file    rf_reg.h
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
#ifndef RF_REG_H
#define RF_REG_H
#include "soc.h"

///*******************************      RF      ******************************/
/*******************************      Baseband Registers: 0x400       ******************************/
#define REG_BASEBAND_BASE_ADDR 0x0400

#define reg_rf_tx_mode1        REG_ADDR8(REG_BASEBAND_BASE_ADDR)

enum
{
    FLD_RF_DMA_EN       = BIT(0),
    FLD_RF_CRC_EN       = BIT(1),
    FLD_RF_TX_FMT       = BIT_RNG(2, 3),
    FLD_RF_TX_XOR_MODE  = BIT(4),
    FLD_RF_TX_TEST_DATA = BIT(5),
    FLD_RF_TX_TEST_EN   = BIT(6),
    FLD_RF_BB_DEC       = BIT(7),
};

#define reg_rf_tx_mode2        REG_ADDR8(REG_BASEBAND_BASE_ADDR + 0x01)

enum
{
    FLD_RF_ZB_PN_EN_0 = BIT(0),
    FLD_RF_ZB_PN_EN_3 = BIT(3),
    FLD_RF_TX_OUT_PLR = BIT(6),
};

#define reg_rf_preamble_trail        REG_ADDR8(REG_BASEBAND_BASE_ADDR + 0x02)

enum
{
    FLD_RF_PREAMBLE_LEN = BIT_RNG(0, 4),
    FLD_RF_TRAILER_LEN  = BIT_RNG(5, 7),
};

#define reg_rf_acclen        REG_ADDR8(REG_BASEBAND_BASE_ADDR + 0x05)

enum
{
    FLD_RF_ACC_LEN     = BIT_RNG(0, 2),
    FLD_RF_LR_MAN_EN   = BIT(3),  //long range manual enable
    FLD_RF_LR_TX_SEL   = BIT(4),
    FLD_RF_BLE_LR      = BIT(5),
    FLD_RF_LR_ACC_TRIG = BIT(7),
};

#define reg_rf_sblen        REG_ADDR8(REG_BASEBAND_BASE_ADDR + 0x06)

#define reg_rf_rxchn        REG_ADDR8(REG_BASEBAND_BASE_ADDR + 0x07)

enum
{
    FLD_RF_R_RXCHN_EN   = BIT_RNG(0, 5),
    FLD_RF_TEST_TXON    = BIT(6),
    FLD_RF_TEST_TXON_EN = BIT(7),
};

#define reg_rf_access_code_base_pipe0        0x800408
#define reg_rf_access_code_base_pipe2        0x800418

#define reg_rf_rxgth0        REG_ADDR8(REG_BASEBAND_BASE_ADDR + 0x20)

#define reg_rf_dec_err        REG_ADDR8(REG_BASEBAND_BASE_ADDR + 0x48)

enum
{
    FLD_RF_PKT_GAIN = BIT_RNG(0, 2),
    FLD_RF_SS       = BIT_RNG(4, 5),
};

#define reg_rf_pkt_rssi        REG_ADDR8(REG_BASEBAND_BASE_ADDR + 0x49)

#define reg_rf_pkt_dec_err        REG_ADDR8(REG_BASEBAND_BASE_ADDR + 0x4f)

enum
{
    FLD_RF_PKT_DEC_ERR = BIT_RNG(0, 3),
};

#define reg_rf_timestamp        REG_ADDR32(REG_BASEBAND_BASE_ADDR + 0x50)


/*******************************      RF DMA Registers: 0xc00       ******************************/
#define REG_DMA_BASE_ADDR 0x0c00

#define reg_rf_dma2_addr        REG_ADDR16(REG_DMA_BASE_ADDR + 0x08)
#define reg_rf_dma2_size        REG_ADDR8(REG_DMA_BASE_ADDR + 0x0a)
#define reg_rf_dma2_mode        REG_ADDR8(REG_DMA_BASE_ADDR + 0x0b)
#define reg_dma_rf_rx_addr      reg_rf_dma2_addr
#define reg_dma_rf_rx_size      reg_rf_dma2_size
#define reg_dma_rf_rx_mode      reg_rf_dma2_mode

enum
{
    FLD_RF_DMA2_MODE_EXT     = BIT(0),
    FLD_RF_DMA2_MODE_PP      = BIT(1),
    FLD_RF_DMA2_MODE_AUTO    = BIT(3),
    FLD_RF_DMA2_RX_FIFO_MODE = BIT_RNG(6, 7),
};

#define reg_rf_dma3_addr        REG_ADDR16(REG_DMA_BASE_ADDR + 0x0c)
#define reg_rf_dma3_size        REG_ADDR8(REG_DMA_BASE_ADDR + 0x0e)
#define reg_rf_dma3_mode        REG_ADDR8(REG_DMA_BASE_ADDR + 0x0f)
#define reg_dma_rf_tx_addr      reg_rf_dma3_addr
#define reg_dma_rf_tx_size      reg_rf_dma3_size
#define reg_dma_rf_tx_mode      reg_rf_dma3_mode

enum
{
    FLD_RF_DMA3_MODE_EXT  = BIT(0),
    FLD_RF_DMA3_MODE_PP   = BIT(1),
    FLD_RF_DMA3_MODE_AUTO = BIT(3),
    FLD_RF_DMA3_ADR_ACK   = BIT_RNG(6, 7),
};

#define reg_rf_dma_tx_rptr(i)        REG_ADDR8(REG_DMA_BASE_ADDR + 0x38 + i) //This definition is used for the multiceiver function of RF.
                                                   //The "i" is represent different pipe id.
enum
{
    FLD_RF_DMA_RPTR_MASK = BIT_RNG(0, 3),
    FLD_RF_DMA_RPTR_CLR  = BIT(4),
    FLD_RF_DMA_RPTR_NEXT = BIT(5),
    FLD_RF_DMA_RPTR_SET  = BIT(6),
};

#define reg_rf_dma_tx_wptr(i)        REG_ADDR8(REG_DMA_BASE_ADDR + 0x30 + i)

enum
{
    FLD_RF_DMA_WPTR_MASK = BIT_RNG(0, 3),
};


/*******************************      LL Registers: 0xf00       ******************************/
#define REG_LL_BASE_ADDR 0x0f00

#define reg_rf_ll_cmd        REG_ADDR8(REG_LL_BASE_ADDR)

enum
{
    FLD_RF_R_CMD      = BIT_RNG(0, 3),
    FLD_RF_R_STOP     = 0,
    FLD_RF_R_BTX      = 1,
    FLD_RF_R_BRX      = 2,
    FLD_RF_R_PTX      = 3,
    FLD_RF_R_PRX      = 4,
    FLD_RF_R_STX      = 5,
    FLD_RF_R_SRX      = 6,
    FLD_RF_R_STR      = 7,
    FLD_RF_R_SRT      = 8,
    FLD_RF_R_CMD_TRIG = BIT(7),
};

#define reg_rf_ll_rest_pid        REG_ADDR8(REG_LL_BASE_ADDR + 0x01)

enum
{
    FLD_RF_R_RESET_PID_0 = BIT(0),
    FLD_RF_R_RESET_PID_1 = BIT(1),
    FLD_RF_R_RESET_PID_2 = BIT(2),
    FLD_RF_R_RESET_PID_3 = BIT(3),
    FLD_RF_R_RESET_PID_4 = BIT(4),
    FLD_RF_R_RESET_PID_5 = BIT(5),
};

#define reg_rf_ll_ctrl0        REG_ADDR8(REG_LL_BASE_ADDR + 0x02)

enum
{
    FLD_RF_R_MD_EN           = BIT(0),
    FLD_RF_R_ID_EN           = BIT(1),
    FLD_RF_R_RX_NOACK_MAN    = BIT(2),
    FLD_RF_R_RX_NOACK_MAN_EN = BIT(3),
    FLD_RF_R_TX_EN_MAN       = BIT(4),
    FLD_RF_R_RX_EN_MAN       = BIT(5),
    FLD_RF_R_TX_TRIQ_AUTO_EN = BIT(6),
    FLD_RF_R_S_TX_TIMEOUT_EN = BIT(7),
};

#define reg_rf_ll_ctrl_1        REG_ADDR8(REG_LL_BASE_ADDR + 0x03)

enum
{
    FLD_RF_FSM_TIMEOUT_EN      = BIT(0),
    FLD_RF_RX_FIRST_TIMEOUT_EN = BIT(1),
    FLD_RF_RX_TIMEOUT_EN       = BIT(2),
    FLD_RF_CRC_2_EN            = BIT(3),

    //BLE mode
    FLD_RF_INIT_PRX_PID = BIT_RNG(4, 5),
    FLD_RF_INIT_PTX_PID = BIT_RNG(6, 7),
};

#define FSM_TIMEOUT_ENABLE  (reg_rf_ll_ctrl_1 |= FLD_RF_FSM_TIMEOUT_EN)
#define FSM_TIMEOUT_DISABLE (reg_rf_ll_ctrl_1 &= (~FLD_RF_FSM_TIMEOUT_EN))

#define reg_rf_ll_tx_stl        REG_ADDR16(REG_LL_BASE_ADDR + 0x04)

#define reg_rf_ll_tx_stl_l        REG_ADDR8(REG_LL_BASE_ADDR + 0x04)

#define reg_rf_ll_tx_stl_h        REG_ADDR8(REG_LL_BASE_ADDR + 0x05)

enum
{
    FLD_RF_R_T_TXSTL_H = BIT_RNG(0, 3),
};

#define reg_rf_rx_timeout        REG_ADDR16(REG_LL_BASE_ADDR + 0x0a)

#define reg_rf_ll_ctrl_2        REG_ADDR8(REG_LL_BASE_ADDR + 0x15)

enum{
    FLD_RF_R_TXCHN_MAN       = BIT_RNG(0,2),
    FLD_RF_R_NOACK_RECENT_EN = BIT(3),
    FLD_RF_R_TXCHN_MAN_EN    = BIT(4),
    FLD_RF_R_NOACK_REV_EN    = BIT(5),
    FLD_RF_R_RXIRQ_REPORT_AL = BIT(6),
    FLD_RF_R_REP_SN_PID_EN   = BIT(7),
};

#define reg_rf_ll_ctrl_3        REG_ADDR8(REG_LL_BASE_ADDR + 0x16)

enum{
    FLD_RF_TX_EN_DLY_EN    = BIT(0),
    FLD_RF_PLL_RST_EN      = BIT(1),
    FLD_RF_CMD_SCHEDULE_EN = BIT(2),
    FLD_RF_R_TX_EN_DLY     = BIT_RNG(4,7),
};

#define reg_rf_irq_mask        REG_ADDR16(REG_LL_BASE_ADDR + 0x1c)

#define reg_rf_irq_status        REG_ADDR16(REG_LL_BASE_ADDR + 0x20)

#define CLEAR_ALL_RFIRQ_STATUS   ( reg_rf_irq_status = 0xffff )

typedef enum {
    FLD_RF_IRQ_RX            = BIT(0),
    FLD_RF_IRQ_TX            = BIT(1),
    FLD_RF_IRQ_RX_TIMEOUT    = BIT(2),
    FLD_RF_IRQ_RX_FIFO_FULL  = BIT(3),
    FLD_RF_IRQ_RX_CRC_2      = BIT(4),
    FLD_RF_IRQ_CMD_DONE      = BIT(5),
    FLD_RF_IRQ_FSM_TIMEOUT   = BIT(6),
    FLD_RF_IRQ_TX_RETRYCNT   = BIT(7),
    FLD_RF_IRQ_TX_DS         = BIT(8),
    FLD_RF_IRQ_RX_DR         = BIT(9),
    FLD_RF_IRQ_FIRST_TIMEOUT = BIT(10),
    FLD_RF_IRQ_INVALID_PID   = BIT(11),
    FLD_RF_IRQ_STX_TIMEOUT   = BIT(12),
    FLD_RF_IRQ_WIFI_DENY     = BIT(13),
    FLD_RF_IRQ_HIT_SYNC      = BIT(14),
    FLD_RF_IRQ_HEADER_DONE   = BIT(15),
    FLD_RF_IRQ_ALL           = 0XFFFF,
} rf_irq_e;

#define reg_rf_ll_pid_l        REG_ADDR8(REG_LL_BASE_ADDR + 0x22)

enum
{
    FLD_RF_PID0 = BIT_RNG(0, 1),
    FLD_RF_PID1 = BIT_RNG(2, 3),
    FLD_RF_PID2 = BIT_RNG(4, 5),
    FLD_RF_PID3 = BIT_RNG(6, 7),
};

#define reg_rf_ll_pid_h        REG_ADDR8(REG_LL_BASE_ADDR + 0x23)

enum
{
    FLD_RF_PID4 = BIT_RNG(0, 1),
    FLD_RF_PID5 = BIT_RNG(2, 3),
    FLD_RF_NESN = BIT(4),
};

#define reg_rf_ll_2d_sclk        REG_ADDR8(REG_LL_BASE_ADDR + 0x24)

typedef enum
{
    FLD_RF_STATE_MACHINE_IDLE = 0,  /**< idle */
    FLD_RF_STATE_MACHINE_ACTIVE,    /**< active */
    FLD_RF_STATE_MACHINE_TX_SETTLE, /**< tx settle*/
    FLD_RF_STATE_MACHINE_TX,        /**< tx */
    FLD_RF_STATE_MACHINE_RX_WAIT,   /**< rx wait */
    FLD_RF_STATE_MACHINE_RX,        /**< rx */
    FLD_RF_STATE_MACHINE_TX_WAIT,   /**< tx wait */
} state_machine_status_e;

#define reg_rf_ll_rx_fst_timeout        REG_ADDR32(REG_LL_BASE_ADDR + 0x28)
#define reg_rf_ll_rx_fst_l              REG_ADDR8(REG_LL_BASE_ADDR + 0x28)
#define reg_rf_ll_rx_fst_m              REG_ADDR8(REG_LL_BASE_ADDR + 0x29)
#define reg_rf_ll_rx_fst_h              REG_ADDR8(REG_LL_BASE_ADDR + 0x2a)

#define reg_rf_ll_fsm_timeout           REG_ADDR32(REG_LL_BASE_ADDR + 0x2c)
#define reg_rf_ll_fsm_timeout_l         REG_ADDR8(REG_LL_BASE_ADDR + 0x2c)
#define reg_rf_ll_fsm_timeout_m         REG_ADDR8(REG_LL_BASE_ADDR + 0x2d)
#define reg_rf_ll_fsm_timeout_h         REG_ADDR8(REG_LL_BASE_ADDR + 0x2e)

#define reg_rf_ll_wifi_coex        REG_ADDR8(REG_LL_BASE_ADDR + 0x30)

enum{
    FLD_RF_COEX_EN          =   BIT(0),
    FLD_RF_COEX_WF_DN_POL   =   BIT(1),
    FLD_RF_COEX_STATUS      =   BIT(2),
    FLD_RF_COEX_TRX_POL     =   BIT(3),
    FLD_RF_TRX_PRIO         =   BIT(4),
    FLD_RF_TX_PRIO          =   BIT(5),
    FLD_RF_RX_PRIO          =   BIT(6),
};


/*******************************      RADIO Registers: 0x1200       ******************************/
#define REG_RADIO_BASE_ADDR 0x1200

#define reg_rf_tx_flex_mi_0        REG_ADDR8(REG_RADIO_BASE_ADDR + 0x1c)

enum
{
    FLD_RF_TX_MI_FRACTION  = BIT_RNG(0,5),
    FLD_RF_TX_MI_INTEGER_1 = BIT_RNG(6,7),
};

#define reg_rf_tx_flex_mi_1        REG_ADDR8(REG_RADIO_BASE_ADDR + 0x1d)

enum
{
    FLD_RF_TX_MI_INTEGER_2 = BIT(0),
};

#define reg_rf_rx_flex_mi_0        REG_ADDR8(REG_RADIO_BASE_ADDR + 0x1e)

enum
{
    FLD_RF_RX_MI_FRACTION  = BIT_RNG(0,5),
    FLD_RF_RX_MI_INTEGER_1 = BIT_RNG(6,7),
};

#define reg_rf_rx_flex_mi_1        REG_ADDR8(REG_RADIO_BASE_ADDR + 0x1f)

enum
{
    FLD_RF_RX_MI_INTEGER_2 = BIT(0),
};

#define reg_rf_mode_cfg_rx1_0        REG_ADDR8(REG_RADIO_BASE_ADDR + 0x20)

enum
{
    FLD_RF_BW_CODE = BIT_RNG(1, 3),
    FLD_RF_SC_CODE = BIT(4),
};

#define reg_rf_mode_cfg_rx1_1        REG_ADDR8(REG_RADIO_BASE_ADDR + 0x21)

enum
{
    FLD_RF_MODE_VANT_RX = BIT(1),
    FLD_RF_FE_RTRIM_RX  = BIT_RNG(2, 4),
    FLD_RF_IF_FREQ      = BIT_RNG(5, 6),
};

#define reg_rf_mode_cfg_tx1_0        REG_ADDR8(REG_RADIO_BASE_ADDR + 0x22)

enum
{
    FLD_RF_BLE_MODE_TX                = BIT(0),
    FLD_RF_VCO_TRIM_KVM               = BIT_RNG(1,3),
    FLD_RF_HPMC_EXP_DIFF_COUNT_L      = BIT_RNG(4,7),
};

#define reg_rf_mode_cfg_tx1_1        REG_ADDR8(REG_RADIO_BASE_ADDR + 0x23)

enum
{
    FLD_RF_HPMC_EXP_DIFF_COUNT_H = BIT_RNG(0, 4),
    FLD_RF_DAC_TRIM_CFBK         = BIT_RNG(5, 6),
};

#define reg_rf_mode_cfg_txrx_0 REG_ADDR8(REG_RADIO_BASE_ADDR + 0x26)

enum
{
    FLD_RF_DIS_CLK_DIG_O    = BIT(0),
    FLD_RF_VANT_PULLDN      = BIT(1),
    FLD_RF_GF_BT            = BIT(2),
    FLD_RF_LDO_ANT_TRIM     = BIT_RNG(3, 5),
    FLD_RF_CBPF_TYPE        = BIT(6),
    FLD_RF_TX_PA_PWR_L      = BIT(7),
};

#define reg_rf_mode_cfg_txrx_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0x27)

enum
{
    FLD_RF_TX_PA_PWR_H = BIT_RNG(0, 4),
};

#define reg_rf_burst_cfg_txrx_0 REG_ADDR8(REG_RADIO_BASE_ADDR + 0x28)

enum
{
    FLD_RF_CHNL_NUM = BIT_RNG(0, 5),
    FLD_RF_TX_EN    = BIT(6),
    FLD_RF_RX_EN    = BIT(7),
};

#define reg_rf_burst_cfg_txrx_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0x29)

enum
{
    FLD_RF_RX_TIM_SRQ_SEL_TESQ = BIT(0),
    FLD_RF_TX_TIM_SRQ_SEL_TESQ = BIT(1),
    FLD_RF_FE_CTRIM            = BIT_RNG(2, 5),
};

#define reg_rf_txrx_dbg3_0 REG_ADDR8(REG_RADIO_BASE_ADDR + 0x44)

enum
{
    FLD_RF_CHNL_FREQ_DIRECT = BIT(0),
    FLD_RF_CHNL_FREQ_L      = BIT_RNG(1, 7),
};

#define reg_rf_txrx_dbg3_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0x45)

enum
{
    FLD_RF_CHNL_FREQ_H        = BIT_RNG(0, 5),
    FLD_RF_DSN_DITHER_DISABLE = BIT(6),
    FLD_RF_DSM_INT_MODE       = BIT(7),
};

#define reg_rf_cal_ow_ctrl_0 REG_ADDR8(REG_RADIO_BASE_ADDR + 0x80)

enum
{
    FLD_RF_DSM_RUN_OW          = BIT(0),
    FLD_RF_LDOT_TX_RUN_OW      = BIT(1),
    FLD_RF_RCCAL_RUN_OW        = BIT(2),
    FLD_RF_FCAL_TX_RUN_OW      = BIT(3),
    FLD_RF_RXDCOC_RUN_OW       = BIT(4),
    FLD_RF_HPMC_RUN_OW         = BIT(5),
    FLD_RF_LOCD_RUN_OW         = BIT(6),
    FLD_RF_DCOC_GAIN_CFG_OW    = BIT(6),
};

#define reg_rf_txrx_cb_cal_ctrl REG_ADDR8(REG_RADIO_BASE_ADDR + 0x84)

enum
{
    FLD_RF_LDOT_TX_RUN_CB         = BIT(0),
    FLD_RF_FCAL_TX_RUN_CB         = BIT(1),
    FLD_RF_HPMC_RUN_CB            = BIT(2),
    FLD_RF_LDOT_RX_RUN_CB         = BIT(3),
    FLD_RF_FCAL_RX_RUN_CB         = BIT(4),
    FLD_RF_RCCAL_RUN_CB           = BIT(5),
    FLD_RF_RXDCOC_RUN_CB          = BIT(6),
    FLD_RF_EN_RXDCOC_ADC_DATA_CB  = BIT(6),
};

#define reg_rf_idle_txfsk_ss1_ss2_strt_cb_0 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xa4)

#define reg_rf_idle_txfsk_ss1_ss2_strt_cb_0_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xa5)

#define reg_rf_idle_txfsk_ss1_ss2_strt_cb_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xa6)

#define reg_rf_idle_txfsk_ss1_ss2_strt_cb_1_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xa7)

#define reg_rf_idle_txfsk_ss3_ss4_strt_cb0  REG_ADDR8(REG_RADIO_BASE_ADDR + 0xa8)

#define reg_rf_idle_txfsk_ss3_ss4_strt_cb0_1  REG_ADDR8(REG_RADIO_BASE_ADDR + 0xa9)

#define reg_rf_idle_txfsk_ss3_ss4_strt_cb1  REG_ADDR8(REG_RADIO_BASE_ADDR + 0xaa)

#define reg_rf_idle_txfsk_ss3_ss4_strt_cb1_1  REG_ADDR8(REG_RADIO_BASE_ADDR + 0xab)

#define reg_rf_idle_txfsk_ss5_ss6_strt_cb_0 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xac)

#define reg_rf_idle_txfsk_ss5_ss6_strt_cb_0_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xad)

#define reg_rf_idle_txfsk_ss5_ss6_strt_cb_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xae)

#define reg_rf_idle_txfsk_ss5_ss6_strt_cb_1_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xaf)

#define reg_rf_idle_rx_ss1_ss2_strt_cb_0    REG_ADDR8(REG_RADIO_BASE_ADDR + 0xb0)

#define reg_rf_idle_rx_ss1_ss2_strt_cb_0_1    REG_ADDR8(REG_RADIO_BASE_ADDR + 0xb1)

#define reg_rf_idle_rx_ss1_ss2_strt_cb_1    REG_ADDR8(REG_RADIO_BASE_ADDR + 0xb2)

#define reg_rf_idle_rx_ss1_ss2_strt_cb_1_1    REG_ADDR8(REG_RADIO_BASE_ADDR + 0xb3)

#define reg_rf_idle_rx_ss3_ss4_strt_cb_0    REG_ADDR8(REG_RADIO_BASE_ADDR + 0xb4)

#define reg_rf_idle_rx_ss3_ss4_strt_cb_0_1    REG_ADDR8(REG_RADIO_BASE_ADDR + 0xb5)

#define reg_rf_idle_rx_ss3_ss4_strt_cb_1    REG_ADDR8(REG_RADIO_BASE_ADDR + 0xb6)

#define reg_rf_idle_rx_ss3_ss4_strt_cb_1_1    REG_ADDR8(REG_RADIO_BASE_ADDR + 0xb7)

#define reg_rf_idle_rx_ss5_ss6_strt_cb_0    REG_ADDR8(REG_RADIO_BASE_ADDR + 0xb8)

#define reg_rf_idle_rx_ss5_ss6_strt_cb_0_1    REG_ADDR8(REG_RADIO_BASE_ADDR + 0xb9)

#define reg_rf_idle_rx_ss5_ss6_strt_cb_1    REG_ADDR8(REG_RADIO_BASE_ADDR + 0xba)

#define reg_rf_idle_rx_ss5_ss6_strt_cb_1_1    REG_ADDR8(REG_RADIO_BASE_ADDR + 0xbb)

#define reg_rf_idle_txfsk_ss7_strt_cb_0    REG_ADDR8(REG_RADIO_BASE_ADDR + 0xbc)

#define reg_rf_idle_txfsk_ss7_strt_cb_0_1    REG_ADDR8(REG_RADIO_BASE_ADDR + 0xbd)

#define reg_rf_fcal_rdbk   REG_ADDR16(REG_RADIO_BASE_ADDR + 0xc0)
#define reg_rf_fcal_rdbk_0 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xc0)

enum
{
    FLD_RF_FCAL_DCAP_FINE     = BIT_RNG(5, 6),
    FLD_RF_FCAL_DCAP_COARSE_L = BIT(7),
};

#define reg_rf_fcal_rdbk_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xc1)

enum
{
    FLD_RF_FCAL_DCAP_COARSE_H = BIT_RNG(0, 4),
};

#define reg_rf_tx_frac_ctr2_0 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xc2)

enum
{
    FLD_RF_FCAL_STL_DCAP_EN      = BIT(0),
    FLD_RF_DCAP_COARSE_OVERWRITE = BIT_RNG(1, 6),
    FLD_RF_DCAP_FINE_OVERWRITE_L = BIT(7),
};
#define reg_rf_tx_frac_ctr2_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xc3)

enum
{
    FLD_RF_DCAP_FINE_OVERWRITE_H = BIT(0),
    FLD_RF_FCAL_DEBUG_CNT_SEL = BIT_RNG(2, 5),
};

#define reg_rf_rccal_dbg1_0 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xc6)

enum
{
    FLD_RF_BYPASS_RCCAL           = BIT(0),
    FLD_RF_RCCAL_OVERWRITE        = BIT_RNG(1, 5),
    FLD_RF_CBPF_CCODE_BYPASS      = BIT(6),
    FLD_RF_CBPF_CCODE_OVERWRITE_L = BIT(7),
};

#define reg_rf_rccal_dbg1_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xc7)

enum
{
    FLD_RF_CBPF_CCODE_OVERWRITE_H = BIT_RNG(0, 5),
    FLD_RF_COMP_POL               = BIT(6),
};

#define reg_rf_rccal_dbg2 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xc8)

enum
{
    FLD_RF_RCCAL_CBPF_OFFSET = BIT_RNG(0, 2),
};

#define reg_rf_rccal_rdbk_0 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xca)

enum
{
    FLD_RF_RCCAL_CODE   = BIT_RNG(0, 4),
    FLD_RF_CBPF_CCODE_L = BIT_RNG(5, 7),
};

#define reg_rf_rccal_rdbk_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xcb)

enum
{
    FLD_RF_CBPF_CCODE_H = BIT_RNG(0, 3),
};

#define reg_rf_dcoc_bypass_adc_0 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xce)

enum
{
    FLD_RF_DCOC_BYPASS_ADC            = BIT(0),
    FLD_RF_DCOC_IADC_OFFSET_OVERWRITE = BIT_RNG(1, 7),
};

#define reg_rf_dcoc_bypass_adc_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xcf)

enum
{
    FLD_RF_DCOC_QADC_OFFSET_OVERWRITE = BIT_RNG(0, 6),
};

#define reg_rf_dcoc_bypass_dac_0 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xd0)

enum
{
    FLD_RF_DCOC_BYPASS_DAC          = BIT(0),
    FLD_RF_DCOC_IDAC_CODE_OVERWRITE = BIT_RNG(1, 7),
};

#define reg_rf_dcoc_bypass_dac_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xd1)

enum
{
    FLD_RF_DCOC_QDAC_CODE_OVERWRITE = BIT_RNG(0, 6),
};

#define reg_rf_dcoc_dbg0 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xd2)

enum
{
    FLD_RF_DCOC_SFIQ         = BIT(0),
    FLD_RF_DCOC_SFQI         = BIT(1),
    FLD_RF_DCOC_IDAC_SRC_POL = BIT(2),
    FLD_RF_DCOC_QDAC_SRC_POL = BIT(3),
    FLD_RF_DCOC_SFIIP        = BIT(4),
    FLD_RF_DCOC_SFQQP        = BIT(5),
    FLD_RF_DCOC_SFII_L       = BIT_RNG(6, 7),
};

#define reg_rf_dcoc_dbg1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xd3)

enum
{
    FLD_RF_DCOC_SFII_H    = BIT_RNG(0, 1),
    FLD_RF_DCOC_SFQQ      = BIT_RNG(2, 5),
    FLD_RF_DCOC_DAC_ORDER = BIT(6),
};

#define reg_rf_dcoc_rdbk1_0 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xd8)

enum
{
    FLD_RF_DCOC_IDAC_CODE = BIT_RNG(0, 6),
    FLD_RF_SPARE_3        = BIT(7),
};

#define reg_rf_dcoc_rdbk1_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xd9)

enum
{
    FLD_RF_SPARE_4 = BIT_RNG(0, 3),
};

#define reg_rf_dcoc_rdbk2 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xda)

enum
{
    FLD_RF_DCOC_QDAC_CODE = BIT_RNG(0, 6),
};

#define reg_rf_dcoc_rdbk3_0 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xdc)

enum
{
    FLD_RF_DCOC_IADC_OFFSET   = BIT_RNG(0, 6),
    FLD_RF_DCOC_QADC_OFFSET_L = BIT(7),
};

#define reg_rf_dcoc_rdbk3_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xdd)

enum
{
    FLD_RF_DCOC_QADC_OFFSET_H = BIT_RNG(0, 5),
};

#define reg_rf_ldot_dbg1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xe2)

#define reg_rf_ldot_dbg2_0 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xe4)

enum
{
    FLD_RF_LDOT_LDO_RXTXHF_TRIM_OVERWRITE = BIT_RNG(2, 6),
};

#define reg_rf_ldot_dbg2_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xe5)

enum
{
    FLD_RF_LDOT_LDO_RXTXLF_TRIM_OVERWRITE = BIT_RNG(0, 4),
};

#define reg_rf_ldot_dbg3_0 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xe6)

enum
{
    FLD_RF_LDOT_LDO_PLL_TRIM_OVERWRITE = BIT_RNG(2, 6),
};

#define reg_rf_ldot_dbg3_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xe7)

enum
{
    FLD_RF_LDOT_LDO_VCO_TRIM_OVERWRITE = BIT_RNG(0, 4),
};

#define reg_rf_ldot_dbg4_0 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xe8)

enum
{
    FLD_RF_LDOT_INCCAL_DIS        = BIT(0),
    FLD_RF_LDOT_LDO_RXTXHF_OFFSET = BIT_RNG(1, 2),
    FLD_RF_LDOT_LDO_RXTXLF_OFFSET = BIT_RNG(3, 4),
    FLD_RF_LDOT_LDO_PLL_OFFSET    = BIT_RNG(5, 6),
    FLD_RF_LDOT_LDO_VCO_OFFSET_L  = BIT(7),
};

#define reg_rf_ldot_dbg4_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xe9)

enum
{
    FLD_RF_LDOT_LDO_VCO_OFFSET_H = BIT(0),
};

#define reg_rf_ldot_rdbk1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xea)

enum
{
    FLD_RF_LDOT_LDO_CAL_TRIM = BIT_RNG(0, 5),
};

#define reg_rf_ldot_rdbk2_0 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xec)

enum
{
    FLD_RF_LDOT_LDO_RXTXHF_TRIM   = BIT_RNG(0, 5),
    FLD_RF_LDOT_LDO_RXTXLF_TRIM_L = BIT_RNG(6, 7),
};

#define reg_rf_ldot_rdbk2_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xed)

enum
{
    FLD_RF_LDOT_LDO_RXTXLF_TRIM_H = BIT_RNG(0, 3),
};

#define reg_rf_ldot_rdbk3_0 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xee)

enum
{
    FLD_RF_LDOT_LDO_PLL_TRIM   = BIT_RNG(0, 5),
    FLD_RF_LDOT_LDO_VCO_TRIM_L = BIT_RNG(6, 7),
};

#define reg_rf_ldot_rdbk3_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xef)

enum
{
    FLD_RF_LDOT_LDO_VCO_TRIM_H = BIT_RNG(0, 3),
};

#define reg_rf_hpmc_cfg REG_ADDR8(REG_RADIO_BASE_ADDR + 0xf4)

enum
{
    FLD_RF_HPMC_DAC_SWING = BIT(0),
    FLD_RF_HPMC_SLOW_MODE = BIT(1),
    FLD_RF_HPMC_COUNT_POL = BIT(2),
};

#define reg_rf_hpmc_debug_0 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xf6)

enum
{
    FLD_RF_HPMC_BYPASS           = BIT(0),
    FLD_RF_HPMC_GAIN_OVERWRITE_L = BIT_RNG(1, 7),
};

#define reg_rf_hpmc_debug_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xf7)

enum
{
    FLD_RF_HPMC_GAIN_OVERWRITE_H = BIT_RNG(0, 3),
};

#define reg_rf_hpmc_rdbk1_0 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xf8)


#define reg_rf_hpmc_rdbk1_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xf9)


#define reg_rf_hpmc_rdbk2_0 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xfa)


#define reg_rf_hpmc_rdbk2_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xfb)


#define reg_rf_hpmc_rdbk3_0 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xfc)

enum
{
    FLD_RF_HPMC_COUNT1_LSW        = BIT_RNG(0, 2),
    FLD_RF_HPMC_COUNT2_LSW        = BIT_RNG(3, 5),
    FLD_RF_HPMC_MEAS_DIFF_COUNT_L = BIT_RNG(6, 7),
};

#define reg_rf_hpmc_rdbk3_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xfd)

enum
{
    FLD_RF_HPMC_MEAS_DIFF_COUNT_H = BIT_RNG(0, 6),
    FLD_RF_HPMC_PASS              = BIT(7),
};

#define reg_rf_hpmc_rdbk4_0 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xfe)


#define reg_rf_hpmc_rdbk4_1 REG_ADDR8(REG_RADIO_BASE_ADDR + 0xff)

enum
{
    FLD_RF_HPMC_GAIN_H = BIT_RNG(0, 2),
};

#define reg_rf_ldo1_1       REG_ADDR8(REG_RADIO_BASE_ADDR + 0x141)

enum
{
    FLD_RF_LDO_PLL_BOOST  = BIT(0),
    FLD_RF_LDO_VCO_BYPASS = BIT(1),
    FLD_RF_LDO_VCO_BOOST  = BIT(2),
    FLD_RF_LDO_CAL_BYPASS = BIT(3),
    FLD_RF_LDO_CAL_BOOST  = BIT(4),
    FLD_RF_LDO_ANT_BYPASS = BIT(5),
};

#define reg_rf_lnm_pa_0       REG_ADDR8(REG_RADIO_BASE_ADDR+0x14c)

enum
{
    FLD_RF_LNA_ITRIM       = BIT_RNG(0,1),
    FLD_RF_MIX_VBIAS       = BIT_RNG(2,3),
    FLD_RF_PA_VBIAS        = BIT_RNG(4,5),
    FLD_RF_RTFE_PTAT_FORCE = BIT(6),
    FLD_RF_FE_RTRIM_TX_L   = BIT(7),
};

#define reg_rf_radio_extral_1       REG_ADDR8(REG_RADIO_BASE_ADDR+0x199)

enum
{
    FLD_RF_PA_CAS_BIAS_DIG = BIT_RNG(0,1),
    FLD_RF_CBPF_TRIM_DIG   = BIT_RNG(2,4),
};

#define reg_rf_hshp_ctrl_0        REG_ADDR8(REG_RADIO_BASE_ADDR + 0x19a)

enum
{
    FLD_RF_RX_HS_48M_EN       = BIT(0),
    FLD_RF_TX_HS_48M_EN       = BIT(1),
    FLD_RF_REG_CLK_DIG_48_DIG = BIT(2),
    FLD_RF_TX_LS_24M_EN       = BIT(3),
};

#define reg_rf_hshp_ctrl_1        REG_ADDR8(REG_RADIO_BASE_ADDR + 0x19c)

enum
{
    FLD_RF_RXC_SWRST_HS_OW     = BIT(0),
    FLD_RF_RXC_SWRST_HS_VAL    = BIT(1),
    FLD_RF_RX_AMP_SETL_TIME_HS = BIT_RNG(2, 3),
    FLD_RF_SLOW_RSSI_TIME_HS   = BIT_RNG(4, 5),
    FLD_RF_BYPASS_AAF2         = BIT(6),
};

#define reg_rf_hshp_ctrl_2        REG_ADDR8(REG_RADIO_BASE_ADDR + 0x19e)

enum
{
    FLD_RF_TXC_HPM_DLY_EN   = BIT(0),
    FLD_RF_TXC_HPM_DLY      = BIT_RNG(1, 3),
    FLD_RF_TXC_LPM_DLY_EN   = BIT(4),
    FLD_RF_TXC_LPM_DLY      = BIT_RNG(5, 6),
    FLD_RF_TXC_LPM_FD_HS_EN = BIT(7),
};

#endif
