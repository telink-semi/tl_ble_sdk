/********************************************************************************************************
 * @file    pwm.c
 *
 * @brief   This is the source file for tl523x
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
#include "pwm.h"


/**
 * @brief      This function serves to set the pwm function.
 * @param[in]  pin      - the pin needs to set.
 * @param[in]  function - the function need to set.
 * @return     none.
 * @note
 *    -# PWM-capable pins: PA0, PA1, PA2, PA4, PA7, PB0-PB7, PC0-PC7, PD0-PD7.
 *    -# Non-PWM pins: PA3, PA5, PA6, PE0, PE1, PE2, PE3.
 *    -# If the selected pin does not support PWM function, this function will have no effect.
 *    -# For pins that support PWM, the function parameter selects which PWM channel to use.
 */
void pwm_set_pin(gpio_func_pin_e pin, gpio_func_e func)
{
    gpio_set_mux_function(pin, func);
    gpio_function_dis((gpio_pin_e)pin);
}

/**
 * @brief     This function servers to configure DMA channel address and length.
 * @param[in] chn - to select the DMA channel.
 * @param[in] buf_addr - the address where DMA need to get data from SRAM.
 * @param[in] len - the length of data in SRAM(byte).
 * @return    none
 * @note      The first four bytes of the buffer are used to store the data length,
 *            the actual data starts at buf_addr + 4.
 */
void pwm_set_dma_buf(dma_chn_e chn, unsigned int buf_addr, unsigned int len)
{
    volatile unsigned char *p = (volatile unsigned char *)buf_addr;

    p[0] = len & 0xff;
    p[1] = (len >> 8) & 0xff;
    p[2] = (len >> 16) & 0xff;
    p[3] = (len >> 24) & 0xff;

    pwm_set_dma_address((void *)buf_addr, chn);
}

/**
 * @brief      Encode PWM auto mode cycle group data into DMA buffer (8-byte format)
 * @param[out] buf   - Pointer to DMA buffer (volatile unsigned char*), filled with 8-byte encoded data.
 * @param[in,out] idx - Pointer to current buffer index (byte offset), incremented by 8 after encoding.
 * @param[in]  group - Pointer to cycle group structure (read-only) containing:
 *                         - pnum: number of pulses in this group (valid range: 0-16383 / 0x3FFF)
 *                         - carry: carrier enable bit (1: output waveform, 0: no output)
 *                         - tmax: period value in ticks (24MHz clock: ticks = us * 24)
 *                         - tcmp: duty value in ticks (24MHz clock: ticks = us * 24)
 * @return     int    - 0 on success, -1 if pnum exceeded limit and was clamped to 0x3FFF.
 * @note
 *    -# Each cycle group occupies exactly 8 bytes in DMA buffer:
 *         - B0: pnum[7:0] (lower 8 bits of pulse count)
 *         - B1: pnum[13:8] (upper 6 bits of pulse count) + carry[7] (carrier enable bit)
 *         - B2: tmax[7:0] (lower 8 bits of period value)
 *         - B3: tmax[15:8] (upper 8 bits of period value)
 *         - B4: tcmp[7:0] (lower 8 bits of duty value)
 *         - B5: tcmp[15:8] (upper 8 bits of duty value)
 *         - B6: 0x00 (padding byte for 32-bit DMA alignment)
 *         - B7: 0x00 (padding byte for 32-bit DMA alignment)
 *    -# Hardware DMA requirements:
 *         - DMA reads 4 bytes (32-bit) at a time, B6/B7 must be filled with 0 for alignment
 *         - Total 8 bytes per group ensures 32-bit boundary alignment
 *    -# Parameter validation behavior:
 *         - If group->pnum exceeds 14-bit limit (max 0x3FFF / 16383):
 *              - pnum is automatically clamped to 0x3FFF internally
 *              - Function returns -1 to indicate clamping occurred
 *              - Encoding continues with clamped value
 *         - Original group structure remains unchanged (const parameter)
 *    -# Caller responsibility:
 *         - Ensure buffer has at least (*idx + 8) bytes available
 *         - Initialize *idx before first call
 *         - Check return value to detect if clamping occurred
 */
int pwm_cal_auto_mode_data(volatile unsigned char* buf, unsigned int* idx, const pwm_cycle_group_t* group)
{
    int ret = 0;
    unsigned short pnum = group->pnum;  // Use local variable instead of modifying const parameter

    // Parameter check: pnum must not exceed 14 bits (0-16383)
    if (pnum > 0x3FFF) {
        pnum = 0x3FFF;  // Clamp to max valid value
        ret = -1;       // Error: pnum exceeds 14-bit limit
    }

    buf[(*idx)++] = pnum & 0xFF;                                          // B0: pnum[7:0]
    buf[(*idx)++] = ((pnum >> 8) & 0x3F) | ((group->carry & 0x01) << 7); // B1: pnum[13:8] + carry
    buf[(*idx)++] = group->tmax & 0xFF;                                   // B2: tmax[7:0]
    buf[(*idx)++] = (group->tmax >> 8) & 0xFF;                            // B3: tmax[15:8]
    buf[(*idx)++] = group->tcmp & 0xFF;                                   // B4: tcmp[7:0]
    buf[(*idx)++] = (group->tcmp >> 8) & 0xFF;                            // B5: tcmp[15:8]
    buf[(*idx)++] = 0x00;                                                 // B6: padding (must be 0)
    buf[(*idx)++] = 0x00;                                                 // B7: padding (must be 0)

    return ret;
}

/**
 * @brief     This function enables/disables PWM auto mode (2-word DMA mode)
 * @param[in] enable - 1: enable auto mode (new mode), 0: disable auto mode (legacy mode)
 * @return    none
 * @note      When auto mode is enabled (1, new mode):
 *            - PWM expects to receive 2 words (4 bytes) of data per cycle group from DMA
 *            - Actually needs to write to 8 registers (B0~B7), with B6/B7 padded with 0
 *            - Each cycle group contains: {carry+pnum, tmax, tcmp} (3 words, 6 bytes total)
 *            - DMA must write data to PWM_RDAT_2W_DMA_B0~B5 registers
 *            - B6/B7 must be padded with 0 for 32-bit DMA alignment
 *            When auto mode is disabled (0, legacy mode):
 *            - PWM expects to receive 1 half-word (2 bytes) of data per cycle group from DMA
 *            - Each cycle group contains: {carry+fsk_sel+pnum} (1 half-word, 2 bytes total)
 *            - tmax/tcmp come from fixed registers (tmax_r/tcmp_r or tmax_fsk/tcmp_fsk)
 */
void pwm_enable_auto_mode(unsigned char enable)
{
    if (enable) {
        reg_pwm0_mode |= PWM0_AUTO_CTRL_BIT;   // Enable auto mode (new 2-word DMA mode)
    } else {
        reg_pwm0_mode &= ~PWM0_AUTO_CTRL_BIT;  // Disable auto mode, fallback to legacy mode
    }
}
/**
 * @brief      Encode multiple PWM cycle groups into DMA buffer (auto mode format)
 * @param[out] dma_buf   - Pointer to DMA buffer (volatile unsigned char*), filled with encoded PWM data.
 * @param[in,out] idx    - Pointer to current buffer index (byte offset), incremented by 8 per group.
 * @param[in]  groups    - Pointer to array of pwm_cycle_group_t structures.
 * @param[in]  group_num - Number of cycle groups to encode.
 * @return     int       - Number of groups that failed encoding (pnum exceeded 14-bit limit).
 * @note
 *    -# Each cycle group is encoded into fixed 8 bytes (B0~B7):
 *         - B0: pnum[7:0]
 *         - B1: pnum[13:8] + carry(bit7)
 *         - B2: tmax[7:0]
 *         - B3: tmax[15:8]
 *         - B4: tcmp[7:0]
 *         - B5: tcmp[15:8]
 *         - B6: padding (must be 0x00)
 *         - B7: padding (must be 0x00)
 *    -# This format matches PWM auto mode (2-word DMA mode requirement):
 *         - DMA writes 8 bytes per cycle group aligned to 32-bit boundary
 *         - Hardware consumes B0~B5, B6/B7 must be zero padding for alignment
 *    -# Function guarantees:
 *         - Each group always occupies exactly 8 bytes in buffer (no alignment break)
 *         - idx is monotonically increased regardless of encoding success or failure
 *         - No early exit even if parameter validation fails for some groups
 *    -# Error handling behavior:
 *         - If group->pnum exceeds 14-bit limit (max 0x3FFF / 16383):
 *              - Encoding proceeds but the invalid group is skipped (idx is advanced)
 *              - Error counter (return value) is incremented
 *              - Buffer contents for the failed group are undefined
 *         - Caller should check return value to determine if any groups were invalid
 *    -# Caller responsibility:
 *         - Ensure dma_buf has sufficient space: group_num * 8 bytes minimum
 *         - Initialize *idx before calling (typically to 0)
 *         - Validate groups array pointer is not NULL
 *         - Handle non-zero return value appropriately (log error, retry with corrected data, etc.)
 */
int pwm_auto_mode_buff_init(volatile unsigned char* dma_buf, unsigned int* idx, const pwm_cycle_group_t* groups, unsigned int group_num)
{
    int err_cnt = 0;

    for (unsigned int i = 0; i < group_num; i++) {
        int ret = pwm_cal_auto_mode_data(dma_buf, idx, &groups[i]);
        if (ret != 0) {
            err_cnt++;
        }
    }

    return err_cnt;
}
