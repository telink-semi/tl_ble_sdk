/********************************************************************************************************
 * @file    pwm.h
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
#ifndef PWM_H_
#define PWM_H_

#include "reg_include/register.h"
#include "clock.h"
#include "lib/include/stimer.h"
#include "gpio.h"
#include "dma.h"
#include "reg_include/pwm_reg.h"

/**
 * @brief  enum variable, the number of PWM channels supported
 */

typedef enum {
    PWM0_ID = 0,
    PWM1_ID,
    PWM2_ID,
    PWM3_ID,
    PWM4_ID,
    PWM5_ID,
}pwm_id_e;

/**
 * @brief  enum variable used for PWM work mode setting
 */
typedef enum{
    PWM_NORMAL_MODE   = 0x00,
    PWM_COUNT_MODE    = 0x01,
    PWM_IR_MODE       = 0x03,
    PWM_IR_FIFO_MODE  = 0x07,
    PWM_IR_DMA_FIFO_MODE  = 0x0F,
}pwm_mode_e;

/**
 * @brief  Select the 32K clock source of pwm.
 */
typedef enum
{
    PWM_CLOCK_32K_CHN_PWM0 = 0x01,
    PWM_CLOCK_32K_CHN_PWM1 = 0x02,
    PWM_CLOCK_32K_CHN_PWM2 = 0x04,
    PWM_CLOCK_32K_CHN_PWM3 = 0x08,
    PWM_CLOCK_32K_CHN_PWM4 = 0x10,
    PWM_CLOCK_32K_CHN_PWM5 = 0x20
} pwm_clk_32k_en_chn_e;
/**
 * @brief  Define the structure for PWM cycle group parameters.
 */
typedef struct {
    unsigned short pnum;   /**< Number of cycles (0–16383) */
    unsigned char  carry;  /**< Carrier attribute (0/1) */
    unsigned short tmax;   /**< Period value */
    unsigned short tcmp;   /**< Duty cycle value */
} pwm_cycle_group_t;

/**
 * @brief     This function servers to set pwm mode.
 * @param[in] pwm_id_e - variable of enum to select the pwm number.
 * @param[in] mode - variable of enum to indicates the pwm mode.
 * @return    none.
 */
static inline void pwm_set_mode(pwm_id_e id, pwm_mode_e mode){
    if(PWM0_ID == id){
        reg_pwm0_mode = mode;  //only PWM0 has count/IR/fifo IR mode
    }
}

/**
 * @brief     This function servers to set pwm clock frequency, when pwm clock source is pclk.
 * @param[in] pwm_clk_div - variable of the pwm clock.
 *            PWM frequency = System_clock / (pwm_clk_div+1).
 * @return    none.
 */
static inline void pwm_set_clk(unsigned char pwm_clk_div)
{
    reg_pwm_clk = pwm_clk_div;
}

/**
 * @brief     This function servers to set pwm cycle time & count status.
 * @param[in] pwm_id_e - variable of enum to select the pwm number.
 * @param[in] cycle_tick - variable of the cycle time.
 * @param[in] cmp_tick - variable of the CMP.
 * @return    none.
 */
static inline void pwm_set_cycle_and_duty(pwm_id_e id, unsigned short cycle_tick, unsigned short cmp_tick){
    reg_pwm_cycle(id) = MASK_VAL(FLD_PWM_CMP, cmp_tick, FLD_PWM_MAX, cycle_tick);
}


/**
 * @brief     This function servers to set pwm cycle time & count status.
 * @param[in] cycle_tick - variable of the cycle time.
 * @param[in] cmp_tick - variable of the CMP.
 * @return    none.
 */
static inline void pwm_set_pwm0_tcmp_and_tmax_shadow(unsigned short cycle_tick, unsigned short cmp_tick)
{
    reg_pwm_tcmp0_shadow = cmp_tick;
    reg_pwm_tmax0_shadow = cycle_tick;
}

/**
 * @brief       This function servers to set pwm shift time.
 * @param[in]   id   - variable of enum to select the pwm number,Value range 0~5.
 * @param[in]   shift_clk_num - pwm_pclk_speed(M)*pwm_shift_time(US),pwm_shift_time=tmax/2.
 * @return      none.
 * @attention   1: must: shift time must be set before setting the duty and cycle.
 *              2: If you want to reconfigure shift time, you must reconfiguretcmp and tmax (Whether the tcmp value and tmax value need to be modified or not) again
 *               after reconfiguring shift time.
 *              3: If you only want to reconfigure tcmp and tmax, you only need to configure tcmp and tmax without first configuring shift time.
 */
static inline void pwm_set_shift_time(pwm_id_e id, unsigned short shift_clk_num)
{
    reg_pwm_phase(id) = shift_clk_num;
}

/**
 * @brief     This function servers to set the pwm pulse number.
 * @param[in] pwm_id_e - variable of enum to select the pwm number.
 * @param[in] pulse_num - variable of the pwm pulse number.
 * @return    none.
 */
static inline void pwm_set_pulse_num(pwm_id_e id, unsigned short pulse_num){
    if(PWM0_ID == id){
        reg_pwm0_pulse_num = pulse_num;
    }

}

/**
 * @brief     This function servers to start the pwm.
 * @param[in] pwm_id_e - variable of enum to select the pwm number.
 * @return    none.
 */
static inline void pwm_start(pwm_en_e id)
{
    reg_pwm_enable |= id;
}

/**
 * @brief     This function servers to stop the pwm.
 * @param[in] pwm_id_e - variable of enum to select the pwm number.
 * @return    none.
 */
static inline void pwm_stop(pwm_id_e id)
{
    if(PWM0_ID == id)
    {
        BM_CLR(reg_pwm0_enable, BIT(0));
    }
    else{
        BM_CLR(reg_pwm_enable, BIT(id));
    }
}

/**
 * @brief     This function servers to revert the PWMx.
 * @param[in] pwm_id_e - variable of enum to select the pwm number.
 * @return    none.
 */
static inline void pwm_revert(pwm_id_e id)
{
    reg_pwm_invert |= BIT(id);
}

/**
 * @brief     This function servers to revert the PWMx_N.
 * @param[in] pwm_id_e - variable of enum to select the pwm number.
 * @return    none.
 */
static inline void pwm_n_revert(pwm_id_e id)
{
    reg_pwm_n_invert |= BIT(id);
}

/**
 * @brief     This function servers to enable the pwm polarity.
 * @param[in] pwm_id_e - variable of enum to select the pwm number.
 * @param[in] en: 1 enable. 0 disable.
 * @return    none.
 */
static inline void pwm_polo_enable(pwm_id_e id, int en)
{
    if(en){
        BM_SET(reg_pwm_pol, BIT(id));
    }else{
        BM_CLR(reg_pwm_pol, BIT(id));
    }
}

/**
 * @brief     This function servers to clear the pwm interrupt status.
 * @param[in] irq  - variable of enum to select the pwm interrupt source.
 * @return    none.
 */
static inline void pwm_clr_irq_status(pwm_irq_e status)
{
    if(status==FLD_PWM0_IR_FIFO_IRQ){
     reg_pwm0_fifo_mode_irq_sta = BIT(0);
    }
    else{
     reg_pwm_irq_sta = status;
    }
}

/**
 * @brief     This function serves to set trigger level of interrupt for IR FIFO mode
 * @param[in] trig_level - FIFO  num int trigger level
 * @return    none
 */

static inline void pwm_set_pwm0_ir_fifo_irq_trig_level(unsigned char trig_level)
{
    reg_pwm_ir_fifo_irq_trig_level = trig_level;
}
/**
 * @brief     This function serves to clear data in fifo. Only when pwm is in not active mode,
 *            it is possible to clear data in fifo.
 * @param[in] none
 * @return    none
 */
static inline void pwm_ir_fifo_clr_data(void)
{
    reg_pwm_ir_clr_fifo_data |= FLD_PWM0_IR_FIFO_CLR_DATA;
}
/**
 * @brief     This function serves to get the number of data in fifo.
 * @param[in] none
 * @return    the number of data in fifo
 */
static inline unsigned char pwm_ir_fifo_get_data_num(void)
{
    return (reg_pwm_ir_fifo_data_status&FLD_PWM0_IR_FIFO_DATA_NUM);
}
/**
 * @brief     This function serves to determine whether data in fifo is empty.
 * @param[in] none
 * @return    yes: 1 ,no: 0;
 */
static inline unsigned char pwm_ir_fifo_is_empty(void)
{
    return (reg_pwm_ir_fifo_data_status&FLD_PWM0_IR_FIFO_EMPTY);
}

/**
 * @brief     This function serves to determine whether data in fifo is full.
 * @param[in] none
 * @return    yes: 1 ,no: 0;
 */

static inline unsigned char pwm_ir_fifo_is_full(void)
{
    return (reg_pwm_ir_fifo_data_status&FLD_PWM0_IR_FIFO_FULL);
}

/**
 * @brief     This function serves to write data into FIFO
 * @param[in] pulse_num  - the number of pulse
 * @param[in] use_shadow - determine whether the configuration of shadow cmp and shadow max is used
 *                         1: use shadow, 0: not use
 * @param[in] carrier_en - enable sending carrier, 1: enable, 0: disable
 * @return    none
 */
static inline void pwm_set_pwm0_ir_fifo_cfg_data(unsigned short pulse_num, unsigned char use_shadow, unsigned char carrier_en)
{
    static unsigned char index=0;
    unsigned short cfg_data = pulse_num + ((use_shadow&BIT(0))<<14) + ((carrier_en&BIT(0))<<15);
    while(pwm_ir_fifo_is_full());
    reg_pwm_ir_fifo_dat(index) = cfg_data;
    index++;
    index&=0x01;
}

/**
 * @brief     This function serves to config the pwm's dma wave form.
 * @param[in] carrier_en - must 1 or 0.
 * @param[in] pulse_type - type of pwm0's pulse.
 * @param[in] pulse_num - the number of pulse.
 * @return    none.
 */
static inline unsigned short pwm_cal_pwm0_ir_fifo_cfg_data(unsigned short pulse_num, unsigned char shadow_en, unsigned char carrier_en)

{
    return  ( carrier_en<<15 | (shadow_en << 14) | (pulse_num & 0x3fff) );
}

/**
 * @brief     This function servers to set the pwm's dma address.
 * @param[in] pdat - variable of pointer to indicate the address.
 * @return    none.
 * @note      The maximum length that the PWM can send is 511bytes
 */
static inline void pwm_set_dma_address(void * pdat, dma_chn_e chn)
{
    dma_sel_req_func(chn, DMA_REQ_PWM_TX);
    dma_set_buff_addr(chn, (unsigned int)pdat);
    dma_set_tx_buff_size(chn, 0x1ff);
    reg_dma_tx_rdy0 |= BIT(chn);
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
void pwm_set_dma_buf(dma_chn_e chn, unsigned int buf_addr, unsigned int len);

/**
 * @brief     This function servers to set the pwm's dma address in DMA_PINGPONG_MODE.
 * @param[in] pdat - variable of pointer to indicate the address.
 * @return    none.
 */
static inline void pwm_set_dma_address_pingpong(void * pdat)
{
    (void) pdat;
//    reg_dma_pwm_addr = (unsigned short)((unsigned int)pdat);
//    reg_dma7_addrHi = 0x04;
//    reg_dma_pwm_mode  &= ~FLD_DMA_WR_MEM;
//    reg_dma_pwm_mode  |= FLD_DMA_PINGPONG_EN;
//    reg_dma7_size = 0x21;//0x21 is the maximum value and the user does not need to change it.
}

/**
 * @brief     This function servers to start the dma pingpong_chain in DMA_PINGPONG_MODE.
 * @param[in] chain_num - 0:chain 0, 1:chain 1
 * @return    none.
 */
static inline void pwm_dma_pingpong_chain_start(unsigned char chain_num)
{
    (void) chain_num;

//    if(chain_num == 0)
//    {
//        reg_dma_tx_rdy0 |= FLD_DMA_CHN_PWM;
//    }
//    else
//    {
//        reg_dma_tx_rdy1 |= FLD_DMA_CHN_PWM;
//    }
}


/**
 * @brief     This function servers to stop the pwm's IRQ sending.
 * @param[in] none.
 * @return    none.
 */

static inline void pwm_stop_dma_ir_sending(void)
{
    reg_rst0 = FLD_RST0_PWM;
    delay_us(20);  //1us <-> 4 byte
    reg_rst0 = 0;
}

/**
 * @brief     This function servers to get the pwm interrupt status.
 * @param[in] status - variable of enum to select the pwm interrupt source.
 * @return    none.
 */
static inline unsigned char pwm_get_irq_status(pwm_irq_e status){

    if(status==FLD_PWM0_IR_FIFO_IRQ)
    {
        return (reg_pwm0_fifo_mode_irq_sta & BIT(0));
    }
    else
    {
        return (reg_pwm_irq_sta & status);
    }

}

/**
 * @brief     This function servers to set pwm0 output to analog.
 * @return    none.
 */
static inline void pwm_set_pwm0_output_to_ana_ir_en(void)
{
    BM_SET(reg_pwm0_mode, BIT(4));
}

/**
 * @brief     This function servers to disable pwm0 output to analog.
 * @return    none.
 */
static inline void pwm_set_pwm0_output_to_ana_ir_dis(void)
{
    BM_CLR(reg_pwm0_mode, BIT(4));
}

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
void pwm_set_pin(gpio_func_pin_e pin, gpio_func_e func);

/**
 * @brief     This function servers to enable the pwm interrupt.
 * @param[in] mask - variable of enum to select the pwm interrupt source.
 * @return    none.
 */
static inline void pwm_set_irq_mask(pwm_irq_e mask)
{
    reg_pwm_irq_mask |= mask;
}

/**
 * @brief     This function servers to disable the pwm interrupt function.
 * @param[in] mask - variable of enum to select the pwm interrupt source.
 * @return    none.
 */
static inline void pwm_clr_irq_mask(pwm_irq_e mask)
{
    reg_pwm_irq_mask &= ~mask;
}
/**
 * @brief     This function servers to set pwm0 mode.
 * @param[in] mode - variable of enum to indicates the pwm mode.
 * @return    none.
 */
static inline void pwm_set_pwm0_mode(pwm_mode_e mode)
{
     //only PWM0 has count/IR/fifo IR mode
    reg_pwm0_mode = (reg_pwm0_mode & ~0x0f) | (mode & 0x0f);
}

/**
 * @brief     This function servers to set pwm count status(CMP) time.
 * @param[in] id   - variable of enum to select the pwm number,Value range 0~5.
 * @param[in] tcmp - variable of the CMP.
 * @return    none.
 * @note      When pwm is in the process of sending and the pwm_set_tcmp() interface is called,
 *            the new value of PWM_TCMP will be valid at the beginning of the next cycle.
 */
static inline void pwm_set_tcmp(pwm_id_e id, unsigned short tcmp)
{
    reg_pwm_cmp(id) = tcmp;
}

/**
 * @brief     This function servers to set pwm cycle time.
 * @param[in] id   - variable of enum to select the pwm number,Value range 0~5.
 * @param[in] tmax - variable of the cycle time.
 * @return    none.
 * @note      When pwm is in the process of sending and the pwm_set_tmax() interface is called,
 *            the new value of PWM_TMAX will be valid at the beginning of the next cycle.
 */
static inline void pwm_set_tmax(pwm_id_e id, unsigned short tmax)
{
    reg_pwm_max(id) = tmax;
}
/**
 * @brief     This function servers to set pwm clock source is 32K.
 *            If you use 32K as the PWM clock source, you can work in suspend mode.
 *            but the 32K clock source cannot be divided and can only work in continuous mode and counting mode
 * @param[in] pwm_32K_en_chn - This variable is used to select the specific PWM channel.
 * @return    none.
 */

static inline void pwm_32k_chn_en(pwm_clk_32k_en_chn_e pwm_32K_en_chn)
{
    reg_pwm_mode32k |= pwm_32K_en_chn;
}


/**
 * @brief     This function servers to set the pwm pulse number.
 * @param[in] pwm_id - variable of enum to select the pwm number.
 * @param[in] pulse_num - variable of the pwm pulse number.
 * @return      none.
 */
static inline void pwm_set_pwm0_pulse_num(unsigned short pulse_num){
        reg_pwm0_pulse_num = pulse_num;
}

/**
 * @brief     This function servers to enable the pwm center align,the pwm defaults to edge alignment.
 *            Edge alignment:In this mode, the pulse counter is a cyclic increment count,the duty cycle count is determined at the beginning,count initial value is 0.
 *            Center alignment: In this mode, the pulse counter is a two-way count,the duty cycle count is determined at the center,count initial value is 0.
 * @param[in] id -  select the pwm id,Value range 0~5.
 * @return    none.
 */
static inline void pwm_set_align_en(pwm_id_e id)
{
    reg_pwm_align |= BIT(id);
}

/**
 * @brief     This function servers to enable the pwm polarity.
 * @param[in] id - variable of enum to select the pwm number,Value range 0~5.
 * @return    none.
 */
static inline void pwm_set_polarity_en(pwm_id_e id)
{
    BM_SET(reg_pwm_pol, BIT(id));
}

/**
 * @brief     This function servers to disable the pwm polarity.
 * @param[in] id - variable of enum to select the pwm number,Value range 0~5.
 * @return    none.
 */
static inline void pwm_set_polarity_dis(pwm_id_e id)
{
    BM_CLR(reg_pwm_pol, BIT(id));
}

/**
 * @brief     This function servers to set pwm dead time.
 * @param[in] id   - variable of enum to select the pwm number,Value range 0~5.
 * @param[in] dead - variable of the dead time.
 * @return      none.
 * @note      Only add the dead band delay time(low level) before the rising edge of pulse, and the falling edge of pulse remains unchanged.
 */
static inline void pwm_set_dead(pwm_id_e id, unsigned short dead)
{
    reg_pwm_dead(id) = dead;
}

/**
 * @brief      This function encodes PWM auto mode cycle group data into DMA buffer
 * @param[out] buf   - Pointer to DMA buffer (volatile unsigned char*), filled with 8-byte encoded data.
 * @param[in,out] idx - Pointer to current buffer index (byte offset), incremented by 8 after encoding.
 * @param[in]  group - Pointer to cycle group structure containing:
 *                         - pnum: number of pulses in this group (valid range: 0-16383 / 0x3FFF)
 *                         - carry: carrier enable bit, 1: output waveform, 0: no output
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
 *              - pnum is automatically clamped to 0x3FFF
 *              - Function returns -1 to indicate clamping occurred
 *              - Encoding continues with clamped value
 *         - carry parameter: only bit 0 is used (group->carry & 0x01), other bits ignored
 *    -# Caller responsibility:
 *         - Ensure buffer has at least (*idx + 8) bytes available
 *         - Initialize *idx before first call
 *         - Check return value to detect if clamping occurred
 *         - Verify group pointer is not NULL
 *    -# Timing calculation reference (24MHz clock):
 *         - tmax_ticks = period_us * 24
 *         - tcmp_ticks = duty_us * 24
 *         - Example: 100us period, 50us duty -> tmax = 2400, tcmp = 1200
 */
int pwm_cal_auto_mode_data(volatile unsigned char* buf, unsigned int* idx, const pwm_cycle_group_t* group);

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
void pwm_enable_auto_mode(unsigned char enable);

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
int pwm_auto_mode_buff_init(volatile unsigned char* dma_buf, unsigned int* idx, const pwm_cycle_group_t* groups, unsigned int group_num);

/**
 * @brief     This function servers to enable DMA channel.
 * @param[in] chn - to select the DMA channel.
 * @return    none
 */
static inline void pwm_ir_dma_mode_start(dma_chn_e chn)
{
    dma_chn_en(chn);
}
#endif
 /* PWM_H_ */
