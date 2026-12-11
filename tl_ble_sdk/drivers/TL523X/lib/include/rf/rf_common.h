/********************************************************************************************************
 * @file    rf_common.h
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
#ifndef __RF_COMMON_H_
#define __RF_COMMON_H_

#include "lib/include/sys.h"
#include "reg_include/rf_reg.h"
#include "lib/include/rf/rf_ble.h"
#include "lib/include/rf/rf_private.h"
#include "gpio.h"
#include "dma.h"
/**********************************************************************************************************************
 *                                         RF  global macro                                                           *
 *********************************************************************************************************************/

/**
 * @brief       This define for ble debug the effect of rx_dly.
 *              when this function turn on the time of rx_dly will shorten 6.3us,
 */
//#define RF_RX_SHORT_MODE_EN 1 //In order to debug whether the problem is caused by rx_dly.
/**
 *  @brief This define serve to calculate the DMA length of packet.
 */
#define rf_tx_packet_dma_len(rf_data_len) rf_data_len

/**
 *  @brief This macro provides an alternative name for the rf_get_latched_rssi() function to be compatible with older versions of code
 */
//#define rf_get_rssi rf_get_latched_rssi
/**********************************************************************************************************************
 *                                       RF global data type                                                          *
 *********************************************************************************************************************/

/**
 *  @brief  LDO trim calibration value
 */
typedef struct
{
    unsigned char LDO_CAL_TRIM;
    unsigned char LDO_RXTXHF_TRIM;
    unsigned char LDO_RXTXLF_TRIM;
    unsigned char LDO_PLL_TRIM;
    unsigned char LDO_VCO_TRIM;
} rf_ldo_trim_t;

/**
 *  @brief  DCOC calibration value
 */
typedef struct
{
    unsigned char DCOC_IDAC;
    unsigned char DCOC_QDAC;
    unsigned char DCOC_IADC_OFFSET;
    unsigned char DCOC_QADC_OFFSET;
} rf_dcoc_cal_t;

/**
 *  @brief  RCCAL calibration value
 */
typedef struct
{
    unsigned char CBPF_CCODE_L;
    unsigned char CBPF_CCODE_H;
} rf_rccal_cal_t;

/**
 *  @brief  ALL calibration value
 */
typedef struct
{
    unsigned short cal_tbl[81];
    rf_ldo_trim_t  ldo_trim;
    rf_dcoc_cal_t  dcoc_cal;
    rf_rccal_cal_t rccal_cal_1m;
    rf_rccal_cal_t rccal_cal_2m;
    unsigned char  fcal[81];
} rf_fast_settle_t;

/**
 *  @brief  Define RF mode
 */
typedef enum {
    RF_MODE_BLE_2M =            BIT(0),
    RF_MODE_BLE_1M =            BIT(1),
    RF_MODE_BLE_1M_NO_PN   =    BIT(2),
    RF_MODE_PRIVATE_250K   =    BIT(6),
    RF_MODE_PRIVATE_500K   =    BIT(7),
    RF_MODE_PRIVATE_1M     =    BIT(8),
    RF_MODE_PRIVATE_2M     =    BIT(9),
    RF_MODE_ANT            =    BIT(10),
    RF_MODE_BLE_2M_NO_PN   =    BIT(11),
} rf_mode_e;

/**
 *  @brief  Define RF channel.
 */
typedef enum
{
    RF_CHANNEL_0 = BIT(0), /**< RF channel 0 */
    RF_CHANNEL_1 = BIT(1), /**< RF channel 1 */
    RF_CHANNEL_2 = BIT(2), /**< RF channel 2 */
    RF_CHANNEL_3 = BIT(3), /**< RF channel 3 */
    RF_CHANNEL_4 = BIT(4), /**< RF channel 4 */
    RF_CHANNEL_5 = BIT(5), /**< RF channel 5 */
    RF_CHANNEL_NONE = 0x00,   /**< none RF channel*/
    RF_CHANNEL_ALL  = 0x3f,   /**< all RF channel */
} rf_channel_e;

/**
 *  @brief  Define RF Tx/Rx/Auto mode
 */

typedef enum {
    RF_MODE_TX = 0,
    RF_MODE_RX = 1,
    RF_MODE_AUTO=2
} RF_StatusTypeDef;

/**
 *  @brief  Define the pin of PTA-BLE_Priority .
 */
typedef enum {
    PTA_BLE_PRIORITY_PA0 = GPIO_PA0,
    PTA_BLE_PRIORITY_PA1 = GPIO_PA1,
    PTA_BLE_PRIORITY_PA2 = GPIO_PA2,
    PTA_BLE_PRIORITY_PA3 = GPIO_PA3,
    PTA_BLE_PRIORITY_PA4 = GPIO_PA4,
    PTA_BLE_PRIORITY_PA5 = GPIO_PA5,
    PTA_BLE_PRIORITY_PA6 = GPIO_PA6,
    PTA_BLE_PRIORITY_PA7 = GPIO_PA7,

    PTA_BLE_PRIORITY_PB0 = GPIO_PB0,
    PTA_BLE_PRIORITY_PB1 = GPIO_PB1,
    PTA_BLE_PRIORITY_PB2 = GPIO_PB2,
    PTA_BLE_PRIORITY_PB3 = GPIO_PB3,
    PTA_BLE_PRIORITY_PB4 = GPIO_PB4,
    PTA_BLE_PRIORITY_PB5 = GPIO_PB5,
    PTA_BLE_PRIORITY_PB6 = GPIO_PB6,
    PTA_BLE_PRIORITY_PB7 = GPIO_PB7,

    PTA_BLE_PRIORITY_PC0 = GPIO_PC0,
    PTA_BLE_PRIORITY_PC1 = GPIO_PC1,
    PTA_BLE_PRIORITY_PC2 = GPIO_PC2,
    PTA_BLE_PRIORITY_PC3 = GPIO_PC3,
    PTA_BLE_PRIORITY_PC4 = GPIO_PC4,
    PTA_BLE_PRIORITY_PC5 = GPIO_PC5,
    PTA_BLE_PRIORITY_PC6 = GPIO_PC6,
    PTA_BLE_PRIORITY_PC7 = GPIO_PC7,

    PTA_BLE_PRIORITY_PD0 = GPIO_PD0,
    PTA_BLE_PRIORITY_PD1 = GPIO_PD1,
    PTA_BLE_PRIORITY_PD2 = GPIO_PD2,
    PTA_BLE_PRIORITY_PD3 = GPIO_PD3,
    PTA_BLE_PRIORITY_PD4 = GPIO_PD4,
    PTA_BLE_PRIORITY_PD5 = GPIO_PD5,
    PTA_BLE_PRIORITY_PD6 = GPIO_PD6,
    PTA_BLE_PRIORITY_PD7 = GPIO_PD7,

    PTA_BLE_PRIORITY_PE0 = GPIO_PE0,
    PTA_BLE_PRIORITY_PE1 = GPIO_PE1,
} PTA_BlePriorityPinDef;

/**
 *  @brief  Define the pin of PTA-BLE_Active .
 */
typedef enum {
    PTA_BLE_ACTIVE_PA2 = GPIO_PA2,
    PTA_BLE_ACTIVE_PA6 = GPIO_PA6,
    PTA_BLE_ACTIVE_PB2 = GPIO_PB2,
    PTA_BLE_ACTIVE_PB5 = GPIO_PB5,
    PTA_BLE_ACTIVE_PC0 = GPIO_PC0,
    PTA_BLE_ACTIVE_PC3 = GPIO_PC3,
    PTA_BLE_ACTIVE_PC6 = GPIO_PC6,
    PTA_BLE_ACTIVE_PD1 = GPIO_PD1,
    PTA_BLE_ACTIVE_PD5 = GPIO_PD5,
    PTA_BLE_ACTIVE_PE0 = GPIO_PE0,
} PTA_BleActivePinDef;

/**
 *  @brief  Define the pin of PTA-BLE_Status .
 */
typedef enum {
    PTA_BLE_STATUS_PA1 = GPIO_PA1,
    PTA_BLE_STATUS_PA5 = GPIO_PA5,
    PTA_BLE_STATUS_PB0 = GPIO_PB0,
    PTA_BLE_STATUS_PB4 = GPIO_PB4,
    PTA_BLE_STATUS_PB7 = GPIO_PB7,
    PTA_BLE_STATUS_PC2 = GPIO_PC2,
    PTA_BLE_STATUS_PC5 = GPIO_PC5,
    PTA_BLE_STATUS_PD0 = GPIO_PD0,
    PTA_BLE_STATUS_PD3 = GPIO_PD3,
    PTA_BLE_STATUS_PD7 = GPIO_PD7,
    PTA_BLE_STATUS_PE1 = GPIO_PE1,
} PTA_BleStatusPinDef;

/**
 *  @brief  Define the pin of PTA-WIFI_Deny .
 */
typedef enum {
    PTA_WLAN_DENY_PA0 = GPIO_PA0,
    PTA_WLAN_DENY_PA4 = GPIO_PA4,
    PTA_WLAN_DENY_PA7 = GPIO_PA7,
    PTA_WLAN_DENY_PB6 = GPIO_PB6,
    PTA_WLAN_DENY_PC1 = GPIO_PC1,
    PTA_WLAN_DENY_PC4 = GPIO_PC4,
    PTA_WLAN_DENY_PC7 = GPIO_PC7,
    PTA_WLAN_DENY_PD2 = GPIO_PD2,
    PTA_WLAN_DENY_PD6 = GPIO_PD6,
} PTA_WlanDenyPinDef;

/**
 *  @brief  Define the mode of 3-wire PTA.
 */
typedef enum {
    PTA_BLE_STATUS_TX = 0,
    PTA_BLE_STATUS_RX = 1,
} PTA_3WireModeDef;

/**
 *  @brief  Define the mode of 2-wire PTA.
 */
typedef enum {
    PTA_BLE_PRIORITY_TX = 0,
    PTA_BLE_PRIORITY_RX = 1,
    PTA_BLE_PRIORITY_TRX = 2,
} PTA_2WireModeDef;

/**
 *  @brief   Define power list of RF.
 *  @note    (1)The energy meter is averaged over 3 chips at room temperature and 3.3V supply voltage..
 *           (2)Transmit energy in VBAT mode decreases as the supply voltage drops.
 *           (3)There will be some differences in the energy values tested between different chips.
 *           (4)Due to the significant difference in TX power between the 64-pin package and the 48-pin package of this chip, the values for the 48-pin package are used by default.
 *        For the TX power of the 64-pin package corresponding to the same enumeration value, see the comment on the right.
 */
typedef enum
{
    /* slice                   48-pin package    64-pin package */
    /* VBAT */
    RF_POWER_P10p00dBm = 28,  /**< 10.0 dbm */    /**<  8.5 dbm */
    RF_POWER_P9p50dBm  = 26,  /**<  9.5 dbm */    /**<  8.0 dbm */
    RF_POWER_P9p00dBm  = 24,  /**<  9.0 dbm */    /**<  7.5 dbm */
    RF_POWER_P8p50dBm  = 22,  /**<  8.5 dbm */    /**<  7.0 dbm */
    RF_POWER_P8p00dBm  = 21,  /**<  8.0 dbm */    /**<  6.5 dbm */
    RF_POWER_P7p80dBm  = 20,  /**<  7.8 dbm */    /**<  6.0 dbm */
    RF_POWER_P7p50dBm  = 19,  /**<  7.5 dbm */    /**<  5.7 dbm */
    RF_POWER_P7p00dBm  = 18,  /**<  7.0 dbm */    /**<  5.3 dbm */

    /* VANT */
    RF_POWER_P6p50dBm  = BIT(7) | 55,  /**<  6.5 dbm */    /**<  5.0 dbm */
    RF_POWER_P6p00dBm  = BIT(7) | 46,  /**<  6.0 dbm */    /**<  4.5 dbm */
    RF_POWER_P5p50dBm  = BIT(7) | 39,  /**<  5.5 dbm */    /**<  4.0 dbm */
    RF_POWER_P5p00dBm  = BIT(7) | 35,  /**<  5.0 dbm */    /**<  3.5 dbm */
    RF_POWER_P4p50dBm  = BIT(7) | 31,  /**<  4.5 dbm */    /**<  3.0 dbm */
    RF_POWER_P4p00dBm  = BIT(7) | 28,  /**<  4.0 dbm */    /**<  2.5 dbm */
    RF_POWER_P3p50dBm  = BIT(7) | 26,  /**<  3.5 dbm */    /**<  2.0 dbm */
    RF_POWER_P3p00dBm  = BIT(7) | 24,  /**<  3.0 dbm */    /**<  1.5 dbm */
    RF_POWER_P2p50dBm  = BIT(7) | 22,  /**<  2.5 dbm */    /**<  1.0 dbm */
    RF_POWER_P2p00dBm  = BIT(7) | 20,  /**<  2.0 dbm */    /**<  0.5 dbm */
    RF_POWER_P1p50dBm  = BIT(7) | 19,  /**<  1.5 dbm */    /**<  0.3 dbm */
    RF_POWER_P1p00dBm  = BIT(7) | 18,  /**<  1.0 dbm */    /**< -0.0 dbm */
    RF_POWER_P0p50dBm  = BIT(7) | 16,  /**<  0.5 dbm */    /**< -1.0 dbm */
    RF_POWER_P0p00dBm  = BIT(7) | 15,  /**<  0.0 dbm */    /**< -1.5 dbm */
    RF_POWER_N0p50dBm  = BIT(7) | 14,  /**< -0.5 dbm */    /**< -2.0 dbm */
    RF_POWER_N1p00dBm  = BIT(7) | 13,  /**< -1.0 dbm */    /**< -2.5 dbm */
    RF_POWER_N2p00dBm  = BIT(7) | 12,  /**< -2.0 dbm */    /**< -3.0 dbm */
    RF_POWER_N2p50dBm  = BIT(7) | 11,  /**< -2.5 dbm */    /**< -3.5 dbm */
    RF_POWER_N3p50dBm  = BIT(7) | 10,  /**< -3.5 dbm */    /**< -4.5 dbm */
    RF_POWER_N4p00dBm  = BIT(7) | 9,   /**< -4.0 dbm */    /**< -5.5 dbm */
    RF_POWER_N5p00dBm  = BIT(7) | 8,   /**< -5.0 dbm */    /**< -6.5 dbm */
    RF_POWER_N6p00dBm  = BIT(7) | 7,   /**< -6.0 dbm */    /**< -7.5 dbm */
    RF_POWER_N7p50dBm  = BIT(7) | 6,   /**< -7.5 dbm */    /**< -8.5 dbm */
    RF_POWER_N9p00dBm  = BIT(7) | 5,   /**< -9.0 dbm */    /**<-10.0 dbm */
    RF_POWER_N10p50dBm = BIT(7) | 4,   /**<-10.5 dbm */    /**<-12.0 dbm */
    RF_POWER_N13p00dBm = BIT(7) | 3,   /**<-13.0 dbm */    /**<-14.5 dbm */
    RF_POWER_N16p50dBm = BIT(7) | 2,   /**<-16.5 dbm */    /**<-17.5 dbm */
    RF_POWER_N22p00dBm = BIT(7) | 1,   /**<-22.0 dbm */    /**<-23.5 dbm */
    RF_POWER_N44p00dBm = BIT(7) | 0,   /**<-44.0 dbm */    /**<-44.5 dbm */
} rf_power_level_e;

/**
 *  @brief   Define power list of RF.
 *  @note    (1)The energy meter is averaged over 3 chips at room temperature and 3.3V supply voltage..
 *           (2)Transmit energy in VBAT mode decreases as the supply voltage drops.
 *           (3)There will be some differences in the energy values tested between different chips.
 */
typedef enum
{
    /* VBAT */
    RF_POWER_INDEX_P10p00dBm,
    RF_POWER_INDEX_P9p50dBm,
    RF_POWER_INDEX_P9p00dBm,
    RF_POWER_INDEX_P8p50dBm,
    RF_POWER_INDEX_P8p00dBm,
    RF_POWER_INDEX_P7p80dBm,
    RF_POWER_INDEX_P7p50dBm,
    RF_POWER_INDEX_P7p00dBm,

    /* VANT */
    RF_POWER_INDEX_P6p50dBm,
    RF_POWER_INDEX_P6p00dBm,
    RF_POWER_INDEX_P5p50dBm,
    RF_POWER_INDEX_P5p00dBm,
    RF_POWER_INDEX_P4p50dBm,
    RF_POWER_INDEX_P4p00dBm,
    RF_POWER_INDEX_P3p50dBm,
    RF_POWER_INDEX_P3p00dBm,
    RF_POWER_INDEX_P2p50dBm,
    RF_POWER_INDEX_P2p00dBm,
    RF_POWER_INDEX_P1p50dBm,
    RF_POWER_INDEX_P1p00dBm,
    RF_POWER_INDEX_P0p50dBm,
    RF_POWER_INDEX_P0p00dBm,
    RF_POWER_INDEX_N0p50dBm,
    RF_POWER_INDEX_N1p00dBm,
    RF_POWER_INDEX_N2p00dBm,
    RF_POWER_INDEX_N2p50dBm,
    RF_POWER_INDEX_N3p50dBm,
    RF_POWER_INDEX_N4p00dBm,
    RF_POWER_INDEX_N5p00dBm,
    RF_POWER_INDEX_N6p00dBm,
    RF_POWER_INDEX_N7p50dBm,
    RF_POWER_INDEX_N9p00dBm,
    RF_POWER_INDEX_N10p50dBm,
    RF_POWER_INDEX_N13p00dBm,
    RF_POWER_INDEX_N16p50dBm,
    RF_POWER_INDEX_N22p00dBm,
    RF_POWER_INDEX_N44p00dBm,
} rf_power_level_index_e;

typedef enum {
    RF_MI_P0p00 = 0,        /**< MI = 0 */
    RF_MI_P0p076 = 76,      /**< MI = 0.076 This gear is only available in private mode*/
    RF_MI_P0p32 = 320,      /**< MI = 0.32 */
    RF_MI_P0p50 = 500,      /**< MI = 0.5 */
    RF_MI_P0p60 = 600,      /**< MI = 0.6 */
    RF_MI_P0p70 = 700,      /**< MI = 0.7 */
    RF_MI_P0p80 = 800,      /**< MI = 0.8 */
    RF_MI_P0p90 = 900,      /**< MI = 0.9 */
    RF_MI_P1p20 = 1200,     /**< MI = 1.2 */
    RF_MI_P1p30 = 1300,     /**< MI = 1.3 */
    RF_MI_P1p40 = 1400,     /**< MI = 1.4 */
}RF_MIVauleTypeDef;

/**
 * @brief Define RF modem rate, RF_24M_MODEM_RATE and RF_48M_MODEM_RATE
 */
typedef enum
{
    RF_24M_MODEM_RATE = 0,
    RF_48M_MODEM_RATE = 1,
} rf_modem_rate_e;

/**
 * @brief   Get the pointer to the idx-th default configuration for SDK internal use
 *          (compound literal, no global array required).
 *          idx must be a compile-time constant (0/1/2).
 */
#define RF_CRC_CONFIG_DEFAULT_PTR(idx) \
    (NULL)

/**********************************************************************************************************************
 *                                         RF global constants                                                        *
 *********************************************************************************************************************/
extern const rf_power_level_e                       rf_power_Level_list[60];
extern rf_mode_e                                    g_rfmode;

/**********************************************************************************************************************
 *                                         RF function declaration                                                    *
 *********************************************************************************************************************/

/**
 *   @brief     This function serves to reset RF BaseBand
 *   @param[in] none.
 *   @return    none.
 */
static _always_inline void reset_baseband(void)
{
    REG_ADDR8(0x61) &= ~BIT(0);         //reset_baseband
    REG_ADDR8(0x61) |= BIT(0);          //release reset signal
}

/**
 * @brief      This function serves to optimize RF performance
 * @param[in]  none
 * @return     none
 * @note       After calling this function, then call rf_ldot_ldo_rxtxlf_bypass_en Functional enablement.
 *             Usually, this function does not need to be called.
 *             TODO:Current configuration is a temporary solution and has not been adjusted to the optimal state.
 *
 */
void rf_set_rxpara(void);

/**
 * @brief     This function is used to select the RF modulation and demodulation rate.
 * @param[in] modem_rate - RF modulation and demodulation rate.
 * @return    none.
 * @note      There are two rate modes here, 24M is the default rate and 48M is the high rate mode.
 */
void rf_modem_rate_mode(rf_modem_rate_e modem_rate);

/**
 * @brief      This function serves to initiate information of RF.
 * @return     none.
 */
void rf_mode_init(void);

/**
 * @brief     This function serves to set RF tx DMA setting.
 * @param[in] none
 * @return    none.
 */
void rf_set_tx_dma_config(void);

/**
 * @brief     This function serves to set RF tx DMA setting.
 * @param[in] fifo_depth        - tx chn deep,fifo_depth range: 0~5,Number of fifo=2^fifo_depth.
 * @param[in] fifo_byte_size    - The length of one dma fifo,the range is 1~0xffff(the corresponding number of fifo bytes is fifo_byte_size).
 * @return    none.
 */
void rf_set_tx_dma(unsigned char fifo_depth, unsigned short fifo_byte_size);

/**
 * @brief      This function serves to rx dma setting.
 * @param[in]  buff - This parameter is the first address of the received data buffer, which must be 4 bytes aligned, otherwise the program will enter an exception.
 * @attention  The first four bytes in the buffer of the received data are the length of the received data.
 *             The actual buffer size that the user needs to set needs to be noted on two points:
 *             -# you need to leave 4bytes of space for the length information.
 *             -# dma is transmitted in accordance with 4bytes, so the length of the buffer needs to be a multiple of 4. Otherwise, there may be an out-of-bounds problem
 *             For example, the actual received data length is 5bytes, the minimum value of the actual buffer size that the user needs to set is 12bytes, and the calculation of 12bytes is explained as follows::
 *             4bytes (length information) + 5bytes (data) + 3bytes (the number of additional bytes to prevent out-of-bounds)
 * @param[in]  wptr_mask       - This parameter is used to set the mask value for the number of enabled FIFOs. The value of the mask must (0x00,0x01,0x03,0x07,0x0f,0x1f).
 *                               The number of FIFOs enabled is the value of wptr_mask plus 1.(0x01,0x02,0x04,0x08,0x10,0x20)
 * @param[in]  fifo_byte_size  - The length of one dma fifo,the range is 1~0xffff(the corresponding number of fifo bytes is fifo_byte_size).
 * @return     none.
 */
void rf_set_rx_dma(unsigned char *buff, unsigned char wptr_mask, unsigned short fifo_byte_size);

/**
 * @brief       This function serve to rx dma config
 * @param[in]   none
 * @return      none
 */
void rf_set_rx_dma_config(void);

/**
 * @brief       This function serves to set RF power level.
 * @param[in]   level    - The power level to set.
 * @return      none.
 */
void rf_set_power_level(rf_power_level_e level);

/**
 * @brief       This function serves to set RF power level index.
 * @param[in]   rf_power_level_index_e - the RF power types.
 * @return      none.
 */
void rf_set_power_level_index(rf_power_level_index_e idx);

/**
 * @brief   This function serve to change the length of preamble.
 * @param[in]   len     -The value of preamble length.Set the register bit<0>~bit<4>.
 * @return      none
 */
void rf_set_preamble_len(unsigned char len);

/**
*   @brief      this function is to Set byte length for access_code.
*   @param[in]  len     Optional range: 2~5 , The effect for 3-byte access_code is not good.
*   @return     none
*/
void rf_set_access_code_len(unsigned char byte_len);

/**
 * @brief   This function serves to set RF access command.
 * @param[in]  acc - the command.
 * @return  none.
 */
static _always_inline void rf_access_code_comm(unsigned int acc)
{
    write_reg32 (0x800408, acc);
    //notice: This state will be reset after reset baseband
    write_reg8 (0x800405, read_reg8(0x405)|0x80);//setting access code needs to writ 0x405 access code trigger bit 1 to enable in long range mode,and the mode of  BLE1M and BLE2M need not.
}

/**
 * @brief       This function is to enable/disable each access_code channel for
 *              RF Rx terminal.
 * @param[in]   pipe    - Bit0~bit5 correspond to channel 0~5, respectively.
 *                      - #0:Disable.
 *                      - #1:Enable.
 *                        If "enable" is set as 0x3f (i.e. 00111111),
 *                        all access_code channels (0~5) are enabled.
 * @return      none
 */
static _always_inline void rf_rx_acc_code_pipe_en(rf_channel_e pipe)
{
    reg_rf_rxchn = pipe; //rx_access_code_chn_en
}

/**
 * @brief       This function is to select access_code channel for RF tx terminal.
 * @param[in]   pipe    - tx access code channel,The pipe range is from 0 to 5.
 *                        And only 1 channel can be selected every time.
 *                        If "pipe" is set as 0x05,the access_code channel (5) is enabled.
 * @return      none
 */
static _always_inline void rf_tx_acc_code_pipe_en(unsigned char pipe)
{
    write_reg8(0xf15, ((read_reg8(0xf15) & 0xf8) | (pipe&0x07)) | BIT(4)); //Tx_Channel_man[2:0]
}

/**
 * @brief     This function serves to reset RF Tx/Rx mode.
 * @return    none.
 */
static _always_inline void rf_set_tx_rx_off(void)  //this function is used for too many times in RamCode
{
//    write_reg8 (0x800f16, 0x29);
//    write_reg8 (0x800428, RF_TRX_MODE); // rx disable
//    write_reg8 (0x800f02, RF_TRX_OFF);  // reset tx/rx state machine

    write_reg8 (0x800f16, 0x29);
    write_reg8 (0x800428, 0x80);  // rx disable
    write_reg8 (0x800f02, 0x45);  // reset tx/rx state machine
}

/**
 * @brief   This function serves to turn off RF auto mode.
 * @param   none.
 * @return  none.
 * @note    Before calling this function, you need to call is_rf_receiving_pkt
 *          to judge whether the state machine is in the receiving state; otherwise,
 *          it will cause abnormal sending and receiving of packets.
 */
static _always_inline void rf_set_tx_rx_off_auto_mode(void)
{
    write_reg8 (0xf00, 0x80);
}

/**
 * @brief       This function serve to rx dma fifo size.
 * @param[in]   fifo_byte_size - The length of one dma fifo,the range is 1~0xffff(the corresponding number of fifo bytes is fifo_byte_size).
 * @return      none
 */
static _always_inline void rf_set_rx_dma_fifo_size(unsigned short fifo_byte_size)
{
    dma_set_rx_buff_size(DMA2, fifo_byte_size);
}

/**
 * @brief       This function serve to set rx dma wptr.
 * @param[in]   fifo_num    -This parameter is used to set the mask value for the number of enabled FIFOs. The value of the mask must (0x00,0x01,0x03,0x07,0x0f,0x1f).
 *                           The number of FIFOs enabled is the value of wptr_mask plus 1.(0x01,0x02,0x04,0x08,0x10,0x20)
 * @return      none
 */
static _always_inline void rf_set_rx_dma_fifo_num(unsigned char fifo_num)
{
    (void) fifo_num;
}

/**
 * @brief       This function serves to DMA rxFIFO address
 *              The function apply to the configuration of one rxFiFO when receiving packets,
 *              In this case,the rxFiFo address can be changed every time a packet is received
 *              Before setting, call the function "rf_set_rx_dma" to clear DMA fifo mask value(set 0)
 * @param[in]   rx_addr   - The address store receive packet.
 * @return      none
 * @note        rx_addr:must be aligned by word (4 bytes), otherwise the program will enter an exception.
 */
static _always_inline void rf_set_rx_buffer(unsigned char *rx_addr)
{
    dma_set_buff_addr(DMA2, (unsigned int)rx_addr);
}

/**
 * @brief       This function serve to set the number of tx dma fifo.
 * @param[in]   fifo_dep - the number of dma fifo is 2 to the power of fifo_dep.
 * @return      none
 */
static _always_inline void rf_set_tx_dma_fifo_num(unsigned char fifo_num)
{
    (void) fifo_num;
}

/**
 * @brief       This function serve to set the number of tx dma fifo.
 * @param[in]   fifo_byte_size - the size of each dma fifo.
 * @return      none
 */
static _always_inline void rf_set_tx_dma_fifo_size(unsigned short fifo_byte_size)
{
    dma_set_tx_buff_size(DMA3, fifo_byte_size);
}

/**
 * @brief   This function serves to set RF tx settle time.
 * @tx_stl_us  tx settle time,the unit is us.The max value of this param is 0xfff;The default settling time value is 150us.
 *             The typical value is 113us (tx_settle time should not be less than this value).
 * @return  none.
 * @note       Attention:It is not necessary to call this function to adjust the settling time in the normal sending state.
 */
static _always_inline void  rf_set_tx_settle_time(unsigned short tx_stl_us)
{
     tx_stl_us &= 0x0fff;
     write_reg16(0xf04,(tx_stl_us - 1));
}

/**
 * @brief   This function serves to set RF tx settle time and rx settle time.
 * @rx_stl_us  rx settle time,the unit is us.The max value of this param is 0xfff;The default settling time value is 150us.
 *                The typical value is 85us (rx_settle time should not be less than this value).
 * @return  none.
 * @note      Attention:It is not necessary to call this function to adjust the settling time in the normal packet receiving state.
 */
static _always_inline void rf_set_rx_settle_time( unsigned short rx_stl_us )
{
    rx_stl_us &= 0x0fff;
    write_reg16(0xf0c,(rx_stl_us - 1));
}

/**
 * @brief       This function serves to set crc for RF.
 * @param[in]   config - crc config address pointer
 * @return      none.
 */
_attribute_ram_code_sec_ static inline void rf_set_crc_config(const void *config)
{
    (void) config;
}

/**
*   @brief      This function serves to judge RF Tx/Rx state.
*   @param[in]  rf_status - Tx/Rx status.
*   @param[in]  rf_channel - RF channel.
*   @return     failed -1,else success.
*/
extern int rf_trx_state_set(RF_StatusTypeDef rf_status, signed char rf_channel);

/**
*   @brief      This function serves to get RF status.
*   @param[in]  none.
*   @return     RF Rx/Tx status.
*/
extern RF_StatusTypeDef rf_trx_state_get(void);

/**
 * @brief   This function serves to set RF Tx mode.
 * @param   none.
 * @return  none.
 */
static _always_inline void rf_set_txmode(void)
{
//    write_reg8 (0x800f02, RF_TRX_OFF | BIT(4)); //TX enable

    write_reg8 (0x800f02, 0x45 | BIT(4)); //TX enable
}

/**
*   @brief      This function serves to set RF Tx packet.
*   @param[in]  rf_txaddr - the address RF to send packet.
*   @return     none.
*/
extern void rf_tx_pkt(unsigned char * addr);

/**
 * @brief   This function serves to send packet for RF.
 * @param   addr - the address need to be send.
 * @return  none.
 */
extern void rf_tx_pkt_auto (void* addr);

/**
*   @brief      This function is to set rx buffer
*
*   @param[out] RF_RxAddr   Pointer for Rx buffer in RAM(Generally it's starting
*                           address of an array.Should be 4-byte aligned)
*   @param[in]  size        Rx buffer size (It's an integral multiple of 16)
*   @param[in]  PingpongEn  Enable/Disable Ping-Pong buffer 1:Enable 0:Disable
*                           Note:
*                           When "PingpongEn" is set as 0, received RF data will
*                           be stored in RAM pointed by " RF_RxAddr".
*                           When "PingpongEn" is set as 1, received RF data will
*                           be stored in buffer0 and buffer1 successively.
*                           The RAM size reserved for received RF data should be
*                           double of "Size".
*
*   @return     none
*/
extern void rf_rx_buffer_set(unsigned char *RF_RxAddr, int size, unsigned char PingpongEn);

/**
 * @brief       This function serves to get the real time rssi.
 * @return      rssi value.
 */
signed char rf_get_real_time_rssi(void);

/**
 * @brief       This function serves to set RF Rx manual on.
 * @return      none.
 */
_attribute_ram_code_sec_noinline_ void rf_set_rxmode(void);

/**
*   @brief      This function serves to start Tx.
*   @param[in]  addr   Tx packet address in RAM. Should be 4-byte aligned.
*   @param[in]  tick  Tick value of system timer.
*   @return     none
*/
_attribute_ram_code_sec_noinline_ void rf_start_stx(void* addr, unsigned int tick);

/**
 * @brief     This function serves to trigger srx on.
 * @param[in] tick  - Trigger rx receive packet after tick delay.
 * @return    none.
 */
void rf_start_srx(unsigned int tick);

/**
*   @brief      This function serves to start stx2rx mode of auto_mode.
*               In this mode, a packet is sent first,RF module waits for 10us,
*               stays in Rx status until data is received or timeout expires,
*               then exits this mode.Timeout duration is set by the parameter
*               "timeout_us".The address to store received data is set by the
*               function "RF_RxBufferSet".
*
*   @param[in]  addr  Tx packet address in RAM. Should be 4-byte aligned.
*   @param[in]  tick    Tick value of system timer. It determines when
*                               to start StxToRx mode and send packet.
*   @param[in]  timeout_us  Unit is us. It indicates timeout duration in
*                               Rx status.Max value: 0xfff (4095)
*
*   @return     none
*/
_attribute_ram_code_sec_noinline_ void rf_start_stx2rx(void* addr, unsigned int tick);

/**
*   @brief      This function serves to start srx2tx mode of auto_mode.
*               In this mode,RF module stays in Rx status until a packet is
*               received or it fails to receive packetwhen timeout expires.
*               If a packet is received within the timeout duration, RF module
*               will wait for 10us,send a packet, and then exit this mode.
*               If it fails to receive packet when timeout expires, RF module
*               will directly exit this mode.Timeout duration is set by the
*               parameter "timeout_us". The address to store received data is set
*               by the function "RF_RxBufferSet".
*
*   @param[in]  addr    Tx packet address in RAM. Should be 4-byte aligned.
*   @param[in]  tick   Tick value of system timer. It determines when to
*                               start SrxToTx mode.
*   @param[in]  timeout_us  Unit is us. It indicates timeout duration in Rx status.
*                               Max value: 0xffffff (16777215)
*
*   @return     none
*/
_attribute_ram_code_sec_noinline_ void rf_start_srx2tx(void* addr, unsigned int tick);

/**
 * @brief       This function is used to judge whether there is a CRC error in the received packet through hardware.
 *              For the same packet, the value of this bit is consistent with the CRC flag bit in the packet.
 * @param[in]   none.
 * @return      none.
 */
unsigned char rf_get_crc_err(void);

/**
 * @brief      This function serves to set the max length of rx packet.Use byte_len to limit what DMA
 *             moves out will not exceed the buffer size we define.And old chip do this through dma size.
 * @param[in]  byte_len  - The longest of rx packet.
 * @return     none.
 */
static _always_inline void rf_set_rx_maxlen(unsigned int byte_len)
{
    write_reg8(0x800431, (unsigned char)byte_len);
}

/**
 * @brief      This function is to disable PN
 * @return     none
 */
void rf_pn_disable(void);

/**
 * @brief      This function serves to configure the AGC table of a specified RF mode.
 * @param[in]  mode    - RF mode whose AGC table is to be configured.
 * @return     none.
 */
void rf_config_agc_table(rf_mode_e mode);

/**
 *  @brief      This function serve to enable the tx/rx timing sequence adjusted.
 *  @param[in]  none
 *  @return     none
*/
void rf_fast_settle_en(void);

/**
 *  @brief      This function serve to disable the tx/rx timing sequence adjusted.
 *  @param[in]  none
 *  @return     none
*/
void rf_fast_settle_dis(void);

/**
 *  @brief      This function is mainly used to get rccal Calibration-related values.
 *  @param[in]  rccal_cal  - rccal calibration value address pointer
 *  @return     none
 */
void rf_get_rccal_cal_val(rf_rccal_cal_t *rccal_cal);

/**
 *  @brief      This function is mainly used to set rccal Calibration-related values.
 *  @param[in]  rccal_cal    - rccal Calibration-related values.
 *  @return     none
 */
void rf_set_rccal_cal_val(rf_rccal_cal_t *rccal_cal);

/**
 *  @brief      This function is mainly used to set LDO Calibration-related values.
 *  @param[in]  ldo_trim   - ldo trim Calibration-related values.
 *  @return     none
*/
void rf_set_ldo_trim_val(rf_ldo_trim_t *ldo_trim);

/**
 *  @brief      This function is mainly used to set fcal Calibration-related values, [7:2]=DCAP_COARSE, [1:0]=DCAP_FINE.
 *  @param[in]  fcal_cal    fcal dcap value
 *  @return     none
*/
void rf_set_fcal_cal_val(unsigned char fcal_cal);

/**
 *  @brief      This function is used to get the fast_settle calibration value.
 *  @param[in]  none
 *  @return     none
*/
void rf_fast_settle_get_cal_val(void);

/**
 * @brief          This function is mainly used to set the energy when sending a single carrier.
 * @param[in]    level        - The slice corresponding to the energy value.
 * @return         none.
 */
void rf_set_power_level_singletone(rf_power_level_e level);

/*******************************            Private APIs            **************************/

/**
 * @brief       This function serves to set rf channel for all mode.The actual channel set by this function is 2400+chn.
 * @param[in]   chn   - That you want to set the channel as 2400+chn.
 * @return      none.
 */
_attribute_ram_code_sec_noinline_ void rf_set_chn(signed char chn);

/**
 * @brief       This function serves to get the right fifo packet.
 * @param[in]   fifo_num   - The number of fifo set in dma.
 * @param[in]   fifo_dep   - deepth of each fifo set in dma.
 * @param[in]   addr       - address of rx packet.
 * @return      the next rx_packet address.
 * @note        addr:must be aligned by word (4 bytes), otherwise the program will enter an exception.
 */
unsigned char *rf_get_rx_packet_addr(int fifo_num, int fifo_dep, void *addr);

/**
 * @brief     This function performs to enable RF Tx.
 * @param[in] none.
 * @return    none.
 */
static _always_inline void rf_ble_tx_on(void)
{
    write_reg8(0x800f02, 0x45 | BIT(4));  // TX enable
}

/**
 * @brief     This function performs to done RF Tx.
 * @param[in] none.
 * @return    none.
 */
static _always_inline void rf_ble_tx_done(void)
{
    write_reg8(0x800f02, 0x45);
}

/**
 * @brief   This function serves to reset function for RF.
 * @param   none
 * @return  none
 */
static _always_inline void reset_sn_nesn(void)
{
    write_reg8(0x800f01,0x01);
}

/**
 * @brief   This function serves to reset the RF sn.
 * @param   none.
 * @return  none.
 */
static _always_inline void rf_reset_sn(void)
{
    write_reg8(0x800f01, 0x3f);
    write_reg8(0x800f01, 0x00);
}

/**
 * @brief   This function serves to set pipe for RF Tx.
 * @param   p - RF Optional range .
 * @return  none
 */
static _always_inline void rf_set_ble_crc(unsigned char *p)
{
    write_reg32(0x800424, p[0] | (p[1]<<8) | (p[2]<<16));
}

/**
 * @brief   This function serves to set CRC value for RF.
 * @param[in]  crc - CRC value.
 * @return  none.
 */
static _always_inline void rf_set_ble_crc_value(unsigned int crc)
{
    write_reg32(0x800424, crc);
}

/**
 * @brief   This function serves to set RF access code.
 * @param[in]   p - the address to access.
 * @return  none
 */
static _always_inline void rf_set_ble_access_code(unsigned char *p)
{
    write_reg32(0x800408, p[3] | (p[2]<<8) | (p[1]<<16) | (p[0]<<24));
}

/**
 * @brief   This function serves to set RF access code value.
 * @param[in]   ac - the address value.
 * @return  none
 */
static _always_inline void rf_set_ble_access_code_value(unsigned int ac)
{
    write_reg32(0x800408, ac);
}

/**
 * @brief   This function serves to set RF access code advantage.
 * @param   none.
 * @return  none.
 */
static _always_inline void rf_set_ble_access_code_adv(void)
{
    write_reg32 (0x800408, 0xd6be898e);
}

/**
 * @brief   This function serves to set RF access code 16bit to 32bit.
 * @param[in]  code - the access code.
 * @return  the value of the access code.
 */
static _always_inline unsigned int rf_access_code_16to32(unsigned short code)
{
    unsigned int r = 0;
    for (int i=0; i<16; i++) {
        r = r << 2;
        r |= code & BIT(i) ? 1 : 2;
    }
    return r;
}

/**
 * @brief   This function serves to set RF access code 32bit to 16bit.
 * @param[in]   code - the access code.
 * @return  the value of access code.
 */
static _always_inline unsigned short rf_access_code_32to16(unsigned int code)
{
    unsigned short r = 0;
    for (int i=0; i<16; i++) {
        r = r << 1;

        r |= (code & BIT(i*2)) ? 1 : 0;

    }
    return r;
}

/**
 * @brief   This function serves to judge the statue of  RF receive.
 * @param   none.
 * @return  none.
 * @note    Before calling the rf_set_tx_rx_off_auto_mode function to stop the state machine,
 *          you need to call this function to judge whether the state machine is in the state
 *          of receiving packets; if it is in the process of receiving packets, it will cause
 *          the abnormality of receiving packets.
 */
static _always_inline unsigned char is_rf_receiving_pkt(void)
{
    //if the value of [5:4] of the reg_0x448 is 0b10 or 0b11, it means that the RF is in the receiving packet phase.(confirmed by junwen)
    return (((read_reg8(0x448)>>5)& 1) == 1);
}

/**
 * @brief      This function
 * @param[in]  size - the expected size of dma2
 * @param[in]  PingpongEn - the flag of g_RFRxPingpongEn
 * @return     none
 */
extern void rf_rx_cfg(int size, unsigned char  PingpongEn);

/**
*   @brief      This function serves to get CRC
*   @param[in]  *input          - the content of payload
*   @param[in]  len             - the length of payload
*   @param[in]  init_val        - the initial value of CRC
*   @return     init_val        - CRC
*/
extern unsigned short crc16_ccitt_cal(unsigned char *input, unsigned int len, unsigned short init_val);

/**
*   @brief      This function serves to simulate 100k Tx by 500k Tx
*   @param[in]  *preamble       - the content of preamble
*   @param[in]  preamble_len    - the length of preamble
*   @param[in]  *acc_code       - the content of access code
*   @param[in]  acc_len         - the length of access code
*   @param[in]  *payload        - the content of payload
*   @param[in]  pld_len         - the length of payload
*   @param[in]  *tx_buf         - the data need to be sent
*   @param[in]  crc_init        - the initial value of CRC
*   @return     none
*/
extern void rf_tx_500k_simulate_100k(unsigned char *preamble, unsigned char preamble_len,
                              unsigned char *acc_code, unsigned char acc_len,
                              unsigned char *payload, unsigned char pld_len,
                              unsigned char *tx_buf, unsigned short crc_init);

/**
*   @brief      This function serves to set pin for RFFE of RF
*   @param[in]     tx_pin - select pin to send
*   @param[in]      rx_pin - select pin to receive
*   @return     none
*
*/
extern void rf_rffe_set_pin(gpio_pin_e tx_pin, gpio_pin_e rx_pin);

/**
 * @brief      This function process the received packet in 1mbps private mode only for hanshow for the
 *             compatibility with third-party chips. The process includes data-whitening
               transformation and crc check.
 * @param[in]  rx_buf - the rf rx buffer containing the received packet(dma length+payload+3 byte crc)
 * @param[in]  len - the expected rx length of private mode, containing payload and 3byte crc
 * @return     the status of the processing procedure. 1: the received packet is correct, 0: the received packet is incorrect
 */
unsigned char rx_packet_process_1mbps(unsigned char *rx_buf, unsigned int len);

/**
 * @brief      This function process the tx packet in 1mbps private mode only for hanshow for the
 *             compatibility with third-party chips. The process includes data-whitening
               transformation and crc padding.
 * @param[in]  tx_buf - the rf tx buffer containing the tx packet(dma length+payload+3 byte crc)
 * @param[in]  len - the expected tx length of private mode, containing payload and 3byte crc
 * @return     none
 */
void tx_packet_process_1mbps(unsigned char *tx_buf, unsigned char *payload, unsigned int len);

/**
 * @brief      This function serves to init the 2-wire-PTA.
 * @param[in]  ble_priority_pin - the pin of ble_priority.
 * @param[in]  wlan_active_pin  - the pin of wlan_active.
 * @param[in]  ble_priority_mode- the mode of ble_priority pin.
 *             when the mode is PTA_BLE_PRIORITY_TX,the pin of ble_priority will be high if tx.
 *             when the mode is PTA_BLE_PRIORITY_RX,the pin of ble_priority will be high if rx.
 *             when the mode is PTA_BLE_PRIORITY_TRX,the pin of ble_priority will be high if tx and rx.
 * @return     none
 */
extern void rf_2wire_pta_init(PTA_BlePriorityPinDef ble_priority_pin,PTA_BleActivePinDef wlan_active_pin,PTA_2WireModeDef ble_priority_mode);

/**
 * @brief      This function serves to init the 3-wire-PTA.
 * @param[in]  ble_active_pin - the pin of ble_active.
 * @param[in]  ble_status_pin - the pin of ble_status.
 * @param[in]  wlan_deny_pin  - the pin of wlan_deny.
 * @param[in]  ble_status_mode  - the mode of ble_statu.
               when the mode is PTA_BLE_STATUS_TX,the ble_status pin will be high if stx.
               when the mode is PTA_BLE_STATUS_RX,the ble_status pin will be high if srx.
 * @return     none
 * @note       Attention:In the three-wire PTA mode, there will be a period of time t1 to
 *             detect wlan_active and a time t2 to switch the ble_status state before the
 *             action is triggered.The actual start time of the corresponding RF action will
 *             shift backward by the larger of the two.These two periods of time can be set
 *             by function rf_set_pta_t1_time and function rf_set_pta_t2_time respectively.
 */
extern void rf_3wire_pta_init(PTA_BleActivePinDef ble_active_pin,PTA_BleStatusPinDef ble_status_pin,PTA_WlanDenyPinDef wlan_deny_pin,PTA_3WireModeDef ble_status_mode);

void rx_dly_dis(void);

/**
 * @brief       This function serves to close internal cap;
 * @return      none.
 */
void rf_turn_off_internal_cap(void);

/**
 * @brief       This function serves to update the value of internal cap.
 * @param[in]   value   - The value of internal cap which you want to set.the value range from 0 to 0x3f.
 * @return      none.
 */
void rf_update_internal_cap(unsigned char value);

/**
 * @brief   This function serves to set RF rx timeout.
 * @param[in]   timeout_us  -   rx_timeout after timeout_us us; the valid range for this parameter is 0x1 to 0xfff.
 * @return  none.
 */
static _always_inline void rf_set_rx_timeout(unsigned short timeout_us)
{
    reg_rf_rx_timeout = timeout_us - 1;
}

/**
 * @brief      Specifies the time after assertion of BLE_ACTIVITY signal at which the WLAN_DENY should be stable and is sampled by BLE device to determine whether to launch transaction.
 * @param[in]  time_us - Set the time value of the conversion,the unit is "us".The default value is 0x31, and the maximum value is 0xff. No special requirements do not need to call
 *                 this function to make changes.
 * @return     none.
 */
static _always_inline void rf_set_pta_t1_time(unsigned char time_us)
{
    write_reg8(0xf12,(time_us - 1));
}

/**
 * @brief      The state switch of ble_status from the last trigger event to the next trigger event should be completed within this period of time.
 * @param[in]  time_us - Set the time value of the conversion,the unit is "us".The default value is 0x13, and the maximum value is 0xff. No special requirements do not need to call
 *                 this function to make changes.
 * @return     none.
 */
static _always_inline void rf_set_pta_t2_time(unsigned char time_us)
{
    write_reg8(0xf13,(time_us - 1));
}

/**
 * @brief       This function is used to set the modulation index of the receiver.
 *              This function is common to all modes,the order of use requirement:configure mode first,then set the the modulation index,default is 0.5 in drive,
 *              both sides need to be consistent otherwise performance will suffer,if don't specifically request,don't need to call this function.
 * @param[in]   mi_value- the value of modulation_index*100.
 * @return      none.
 */
void rf_set_rx_modulation_index(RF_MIVauleTypeDef mi_value);

/**
 * @brief       This function is used to set the modulation index of the sender.
 *              This function is common to all modes,the order of use requirement:configure mode first,then set the the modulation index,default is 0.5 in drive,
 *              both sides need to be consistent otherwise performance will suffer,if don't specifically request,don't need to call this function.
 * @param[in]   mi_value- the value of modulation_index*100.
 * @return      none.
 */
void rf_set_tx_modulation_index(RF_MIVauleTypeDef mi_value);

/**
 * @brief      This function is used to enable the ldo rxtxlf bypass function, and the calibration value
 *                 written by the software will take effect after enabling.
 * @param[in]  none.
 * @return     none.
 */
void rf_ldot_ldo_rxtxlf_bypass_en(void);

/**
 * @brief      This function is used to close the ldo rxtxlf bypass function, and the hardware will
 *                 automatically perform the calibration function after closing.
 * @param[in]  none.
 * @return     none.
 */
void rf_ldot_ldo_rxtxlf_bypass_dis(void);

/**
 * @brief          This function serves to set the which irq enable.
 * @param[in]      mask     - Options that need to be enabled.
 * @return         Yes: 1, NO: 0.
 */
static _always_inline void rf_set_irq_mask(rf_irq_e mask)
{
    BM_SET(reg_rf_irq_mask,mask);
}

/**
 * @brief          This function is used to clear the irq mask that needs to be cleared.
 * @param[in]      mask     - Options that need irq value.
 * @return         none.
 */
static _always_inline void rf_clr_irq_mask(rf_irq_e mask)
{
    BM_CLR(reg_rf_irq_mask ,mask);
}

/**
 * @brief          This function serves to judge whether it is in a certain state.
 * @param[in]      mask     - Options that need irq status.
 * @return         Yes: 1, NO: 0.
 */
static _always_inline unsigned short rf_get_irq_status(rf_irq_e status)
{
    return ((unsigned short )BM_IS_SET(reg_rf_irq_status,status));
}

/**
 * @brief        This function serves to clear the irq finish flag bit that needs to be cleared.
 *              When the status flag bit is 1, this flag bit needs to be cleared manually to avoid the next misjudgment.
 * @param[in]    status     - Options that need irq status.
 * @return       none.
 */
static _always_inline void rf_clr_irq_status(rf_irq_e status)
{
    reg_rf_irq_status = status;
}

/**
 * @brief   This function serves to set RF wait time between RX to TX switching.
 * @param[in] tx_wait_us  Wait time between RX to TX switching,the unit is us.
 *               The max value of this param is 0xfff;
 * @return  none.
 * @note   Attention:It is not necessary to call this function to adjust the waiting time in the normal sending state.
 */
static _always_inline void rf_set_tx_wait_time(unsigned short tx_wait_us)
{
    write_reg16(0xf0e, (read_reg8(0xf0e) & 0xf000) | ((tx_wait_us - 1) & 0x0fff));
}

/**
 * @brief   This function serves to set RF wait time between RX to TX switching.
 * @param[in]  rx_wait_us  Wait time between TX to RX switching,the unit is us.
 *                The max value of this param is 0xfff;
 * @return  none.
 * @note   Attention:It is not necessary to call this function to adjust the waiting time in the normal packet receiving state.
 */
static _always_inline void rf_set_rx_wait_time( unsigned short rx_wait_us)
{
    write_reg16(0xf06, (read_reg8(0xf06)& 0xf000) | ((rx_wait_us - 1) & 0x0fff));
}

/**
 * @brief  This function serve to set the ptx pid init value.
 * @param[in]  tx_pid -Initial value of pid for PTX. (PID range:0~3)
 * @return none
 */
static _always_inline void rf_set_ptx_init_pid(unsigned char tx_pid)
{
    reg_rf_ll_ctrl_1 |= (tx_pid << 6);
}

/**
 * @brief  This function serve to set the prx pid init value.
 * @param[in] rx_pid -Initial value of pid for PRX. (PID range:0~3)
 * @return none
 */
static _always_inline void rf_set_prx_init_pid(unsigned char rx_pid)
{
    reg_rf_ll_ctrl_1 |= (rx_pid << 4);
}

/**
 * @brief   This function serve to enable the ack in ptx and prx modes.
 * @param[in]   none
 * @return      none
 */
void rf_set_ptx_prx_ack_en(void);

/**
 * @brief   This function serve to disable the ack in ptx and prx modes.
 * @param[in]   none
 * @return      none
 */
void rf_set_ptx_prx_ack_dis(void);

/**
 * @brief   This function serve to initial the ptx/prx setting.
 * @param   none.
 * @return  none.
 */
void rf_ptx_prx_config(void);

/**
 * @brief   This function serves to set RF ptx trigger.
 * @param[in]   addr    -   The address of tx_packet.
 * @param[in]   tick    -   Trigger ptx after (tick-current tick),If the difference is less than 0, trigger immediately.
 * @return  none.
 */
void rf_start_ptx(unsigned char* addr ,unsigned int tick);

/**
 * @brief   This function serves to set RF prx trigger.
 * @param[in]   tick    -   Trigger prx after (tick-current tick),If the difference is less than 0, trigger immediately.
 * @return  none.
 */
void rf_start_prx(unsigned char* addr ,unsigned int tick);

/**
 * @brief   This function serves to set retransmit and retransmit delay.
 * @param[in]   retry_count - Number of retransmit, 0: retransmit OFF
 * @param[in]   retry_delay - Retransmit delay time.
 * @return      none.
 */
void rf_set_ptx_retry(unsigned char retry_count, unsigned short retry_delay);

/**
 * @brief    This function serves to get the write pointer of tx terminal.
 * @param[in]    pipe_id -   The number of tx pipe.0<= pipe_id <=5.
 * @return       The write pointer of the tx.
 */
static _always_inline unsigned char rf_get_tx_wptr(unsigned char pipe_id)
{
    return reg_rf_dma_tx_wptr(pipe_id);
}

/**
 * @brief    This function serves to update the wptr of tx terminal.
 * @param[in]    pipe_id -   The number of pipe which need to update wptr.
 * @param[in]    wptr    -   The pointer of write in tx terminal.
 * @return       none
 */
static _always_inline void rf_set_tx_wptr(unsigned char pipe_id,unsigned char wptr)
{
    reg_rf_dma_tx_wptr(pipe_id) = wptr;
}

/**
 * @brief  This function serves to clear the writer pointer of tx terminal.
 * @param[in]  pipe_id -   The number of tx pipe.0<= pipe_id <=5.
 * @return none.
 * @note   Pipe0 corresponds to write pointer dma address 0x30, pipe1 corresponds to 0x31, and so on.
 */
static _always_inline void rf_clr_tx_wptr(unsigned char pipe_id)
{
    reg_rf_dma_tx_wptr(pipe_id) = 0;
}

/**
 * @brief    This function serves to get the read pointer of tx terminal.
 * @param[in]    pipe_id -   The number of tx pipe.0<= pipe_id <=5.
 * @return   none.
 */
static _always_inline unsigned char rf_get_tx_rptr(unsigned char pipe_id)
{
    return reg_rf_dma_tx_rptr(pipe_id);
}

/**
 * @brief  This function serves to clear read pointer of tx terminal.
 * @param[in]  pipe_id -   The number of tx pipe.0<= pipe_id <=5.
 * @return none.
 * @note   Pipe0 corresponds to read pointer dma address 0x38, pipe1 corresponds to 0x39, and so on.
 */
static _always_inline void rf_clr_tx_rptr(unsigned char pipe_id)
{
    reg_rf_dma_tx_rptr(pipe_id) = 0x40;
}

/**
 * @brief    This function serves to get the pid of different pipes.
 * @param[in]    pipe_id - The number of pipe.0<= pipe_id <=5.
 * @return       The pid of different pipe.
 */
static _always_inline unsigned char rf_get_pipe_pid(unsigned char pipe_id)
{
    return((unsigned char)(read_reg16(0xf22)>>(pipe_id*2))&0x03);
}

/**
 * @brief    This function is used to fix the RX Gain value.
 * @param[in]    value - The gain level to be fixed, with a value range of 0 to 5.
 * @return       NULL
 */
static _always_inline void rf_set_rx_fix_gain(unsigned char value)
{
    write_reg8(0x1240, (read_reg8(0x1240) & 0xe1) | ((value & 0x7) << 2) | 0x2);
}

/**
 * @brief      This interface is used to configure the BLE debug port IO.
 * @return     none.
 * @note       This function is only used for BLE mode debugging and testing.
 *              PA0  - ble_tx_en
 *              PA1  - ble_tx_on
 *              PA2  - ble_rx_en
 *              PA4  - ble_rx_data
 *              PA7  - ble_rx_access_det
 *              PB0  - ble_rx_data_clk
 *              PB1  - ble_tx_data
 *              PB2  - ble_clk_dig
 */
void rf_set_ble_bb_debugport(void);

#endif /* __RF_COMMON_H_ */
