/********************************************************************************************************
 * @file    rf_private.h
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
#ifndef __RF_PRIVATE_H_
#define __RF_PRIVATE_H_

/**********************************************************************************************************************
 *                                       Private global data type                                                          *
 *********************************************************************************************************************/

/**
 * @brief   RF packet filtering parameters
 * @note    The packet filtering function matches from the high byte, so the high byte of the set match value cannot be 0.
 *          rf_pkt_flt_start  - Byte to start detection
 *          rf_pkt_flt_end    - Byte to end detection
 *          rf_pkt_match_threshold - Matching threshold for packet filtering, used to set how many bits of data to match
 *          rf_pkt_match_low  - Used to set the lower 4bytes of the match value
 *          rf_pkt_match_high - Used to set the higher 4bytes of the match value
 *          rf_pkt_mask_low   - Set mask to match the lower 4bytes of the match value
 *          rf_pkt_mask_high  - Set mask to match the higher 4bytes of the match value
 */
typedef struct
{
    unsigned char rf_pkt_flt_start;
    unsigned char rf_pkt_flt_end;
    unsigned char rf_pkt_match_threshold;
    unsigned int  rf_pkt_match_low;
    unsigned int  rf_pkt_match_high;
    unsigned int  rf_pkt_mask_low;
    unsigned int  rf_pkt_mask_high;
} rf_pkt_flt_t;

/**********************************************************************************************************************
 *                                         RF_PRIVATE global macro                                                    *
 *********************************************************************************************************************/

/******************************************************FOR TPLL************************************************************/

/**
 *  @brief Those setting of offset according to private tpll packet format, so this setting for ble only.
 */
#define RF_PRI_TPLL_DMA_RFRX_OFFSET_RFLEN 4

/**
 *  @brief According to the packet format find the information of packet through offset.
 */
#define rf_pri_tpll_dma_rx_offset_crc(p)         (p[RF_PRI_TPLL_DMA_RFRX_OFFSET_RFLEN] + 5)  //data len:2
#define rf_pri_tpll_dma_rx_offset_time_stamp(p)  (p[RF_PRI_TPLL_DMA_RFRX_OFFSET_RFLEN] + 7)  //data len:4
#define rf_pri_tpll_dma_rx_offset_freq_offset(p) (p[RF_PRI_TPLL_DMA_RFRX_OFFSET_RFLEN] + 11) //data len:2
#define rf_pri_tpll_dma_rx_offset_rssi(p)        (p[RF_PRI_TPLL_DMA_RFRX_OFFSET_RFLEN] + 13) //data len:1, signed
#define rf_pri_tpll_packet_crc_ok(p)             ((p[((p[4] & 0x3f) + 11 + 3)] & 0x01) == 0x00)
#define rf_pri_sb_packet_crc_ok(p)               ((p[(read_reg8(0x406) & 0x3f) + 4 + 9] & 0x01) == 0x00)
#define rf_ant_packet_crc_ok(p)                  ((p[(read_reg8(0x406) & 0x3f) + 4 + 9] & 0x01) == 0x00)

/*********************************************************************************************************************
 *                                         RF_PRIVATE function declaration                                           *
 *********************************************************************************************************************/

/**
 * @brief     This function serves to set pri_250K  mode of RF.
 * @return    none.
 */
void rf_set_pri_250K_mode(void);

/**
 * @brief     This function serves to  set pri_500K  mode of RF.
 * @return    none.
 */
void rf_set_pri_500K_mode(void);

/**
 * @brief     This function serves to set pri_1M  mode of RF.
 * @return    none.
 */
void rf_set_pri_1M_mode(void);

/**
 * @brief     This function serves to set pri_2M  mode of RF.
 * @return    none.
 */
void rf_set_pri_2M_mode(void);

/**
 * @brief       This function serves to set pri sb mode enable.
 * @return      none.
 */
void rf_private_sb_en(void);

/**
 * @brief       This function serves to set pri sb mode payload length.
 * @param[in]   pay_len  - In private sb mode packet payload length.
 * @return      none.
 */
void rf_set_private_sb_len(int pay_len);

/**
 * @brief   This function serve to set access code.This function will first get the length of access code from register 0x170005
 *          and then set access code in addr.
 * @param[in]   pipe_id -The number of pipe.0<= pipe_id <=5.
 * @param[in]   acc -The value access code
 * @note        For compatibility with previous versions the access code should be bit transformed by bit_swap();
 */
void rf_set_pipe_access_code(unsigned int pipe_id, unsigned char *addr);

/**
 * @brief     This function serves to set ant  mode of RF.
 * @return    none.
 */
void rf_set_ant_mode(void);

#endif /* __RF_PRIVATE_H_ */
