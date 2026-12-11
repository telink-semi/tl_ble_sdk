/********************************************************************************************************
 * @file    clock.c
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
#include "lib/include/sys.h"
#include "clock.h"
#include "lib/include/stimer.h"
#include "lib/include/pm/pm.h"
#include "lib/include/pm/pm_internal.h"
#include <stdbool.h>
_attribute_data_retention_sec_ unsigned char tl_24mrc_cal = 0x80;

/**********************************************************************************************************************
 *                                            local constants                                                       *
 *********************************************************************************************************************/


/**********************************************************************************************************************
 *                                              local macro                                                        *
 *********************************************************************************************************************/


/**********************************************************************************************************************
 *                                             local data type                                                     *
 *********************************************************************************************************************/


/**********************************************************************************************************************
 *                                              global variable                                                       *
 *********************************************************************************************************************/
sys_clk_t sys_clk = {
    .cclk     = 24,
    .hclk     = 24,
    .pclk     = 24,
    .mspi_clk = 24,
};

sys_clk_config_t sys_clk_config = {
    .clk_sel_l       = 0x00,
    .clk_sel_h       = 0x00,
    .rc_24m_is_used  = MODULE_CPU | MODULE_MSPI,
};

/**********************************************************************************************************************
 *                                              local variable                                                     *
 *********************************************************************************************************************/
_attribute_data_retention_sec_  unsigned int system_clk_type;

/*24m rc calibrate configuration, the default value is set to require calibration*/
static unsigned char g_24m_rc_calib_flag = 1;
unsigned char g_24m_rc_is_used = MODULE_CPU | MODULE_MSPI;
/**********************************************************************************************************************
 *                                          local function prototype                                               *
 *********************************************************************************************************************/

/**********************************************************************************************************************
 *                                         global function implementation                                             *
 *********************************************************************************************************************/

/**
 * @brief   This function serve to configure the efuse timing function.
 * @return  none.
 */
extern _attribute_ram_code_sec_noinline_ void efuse_timing_cfg(void);

#if (FPGA == 0)
/**
 * @brief      This function serves to 24m rc calibration wait.
 * @return     1:busy  0:not busy
 */
static bool clock_24m_rc_cal_busy(void)
{
    return ((analog_read_reg8(areg_0xcf) & FLD_CAL_24M_DONE) == 0x00);
}
#endif

/**
 * @brief     This function performs to select 24M as the system clock source.
 * @param[in] none.
 * @note      When the system clock is set to 24M RC, the 24M RC calibration (clock_cal_24m_rc) cannot be invoked.
 * @return    none.
 * @note      During the first power-on, after the xtal is stable (cpu_wakeup_init()), it is necessary to calibrate the 24m rc as soon as possible 
 *              to prevent some unknown problems caused by a large frequency deviation of the RC clock.
 *            1. If the sleep function is not used and the accuracy of 24m rc is not high, then there is no need for regular calibration.
 *            2. If the sleep wake-up function is required, it is necessary to calibrate the 24m rc before the first sleep, otherwise it may cause the 
 *                  oscillator to fail to start after waking up.The recommended interval for regular calibration is 10 seconds. 
 *            3. If the 24m rc is more accurate, the oscillator will start up faster after waking up. If it is not accurate, the oscillator may not start
 *                  up after waking up.Therefore, regular calibration is needed to prevent the impact of temperature changes.
 *            Before invoking this interface, ensure that the current system clock is not 24M rc.
 *            Otherwise, the system clock will fluctuate, affecting the normal operation of the chip.
 */
void clock_cal_24m_rc(void)
{
#if (FPGA == 0)
    pm_24mrc_power_up();

    analog_write_reg8(areg_aon_0x4f, analog_read_reg8(areg_aon_0x4f) | FLD_RC_24M_CAP_SEL);

    analog_write_reg8(areg_0xc7, FLD_CAL_24M_RC_DISABLE);
    analog_write_reg8(areg_0xc7, FLD_CAL_24M_RC_ENABLE);

    while(clock_24m_rc_cal_busy());

    analog_write_reg8(areg_aon_0x52, analog_read_reg8(areg_rc_24m_cal_cap)); //write 24m cap into manual register

    analog_write_reg8(areg_aon_0x4f, analog_read_reg8(areg_aon_0x4f) & (~FLD_RC_24M_CAP_SEL));

    analog_write_reg8(areg_0xc7, FLD_CAL_24M_RC_DISABLE);
    tl_24mrc_cal = analog_read_reg8(areg_aon_0x52);

    pm_24mrc_power_down_if_unused();
#endif
}

#if (FPGA == 0)
/**
 * @brief      This function serves to 32k rc calibration wait.
 * @return     1:busy  0: not busy
 */
static bool clock_32k_rc_cal_busy(void)
{
    return ((analog_read_reg8(areg_0xcf) & FLD_CAL_32K_DONE) == 0x00);
}
#endif

/**
 * @brief     This function performs to select 32K as the system clock source.
 * @param[in] none.
 * @return    none.
 * @note      1. If a more accurate 32K RC timing is required, then to prevent temperature effects, calibration can be performed regularly.
 *            2. If it is to ensure accurate sleep time, then the 32K RC calibration is not necessary. Although sleep time is measured by 32K RC, 
 *                  sleep time is obtained through tracking way and will not affected by 32K RC deviation. So in this scenario, it is necessary to 
 *                  calibrate once when power-on (to prevent significant frequency deviation caused by 32K RC), and regular calibration is not necessary.
 */
void clock_cal_32k_rc(void)
{
#if (FPGA == 0)
    analog_write_reg8(areg_aon_0x4f, analog_read_reg8(areg_aon_0x4f) | FLD_RC_32K_CAP_SEL);//rc_32k_cap_sel, sel cap from calibration module

    analog_write_reg8(areg_0xc6, FLD_CAL_32K_RC_DISABLE);//cal 32k rc disable
    analog_write_reg8(areg_0xc6, FLD_CAL_32K_RC_ENABLE);//cal 32k rc enable
    while(clock_32k_rc_cal_busy());

    analog_write_reg8(areg_aon_0x51, analog_read_reg8(areg_0xc9));//write 32k res[13:6] into manual register
    analog_write_reg8(areg_aon_0x4f,
                      (analog_read_reg8(areg_aon_0x4f) & 0xc0) | analog_read_reg8(areg_0xca)); //write 32k res[5:0] into manual register

    analog_write_reg8(areg_0xc6, FLD_CAL_32K_RC_DISABLE);//cal 32k rc disable
    analog_write_reg8(areg_aon_0x4f, analog_read_reg8(areg_aon_0x4f) & (~FLD_RC_32K_CAP_SEL));//cal_32k_cap_sel: manual
#endif
}

/**
 * @brief  This function serves to set the 32k tick.
 * @param  tick - the value of to be set to 32k.
 * @return none.
 */
_attribute_ram_code_sec_noinline_ void clock_set_32k_tick(unsigned int tick)
{
    stimer_set_32k_write_mode(); //r_32k_wr = 1;
    stimer_wait_read_32k_done();
    stimer_set_32k_tick(tick);

    stimer_set_32k_tick_write_trig(); //cmd_sync = 1,trig write
    /**
     * This delay time is about 1.38us under the calibrated 24M RC clock.
     * The minimum waiting time here is 3*pclk cycles+3*24M xtal cycles, a total of 0.25us,
     * wait 0.25us before you can use wr_busy signal for judgment, jianzhi suggested that this time to 1us is enough.
     * add by bingyu.li, confirmed by jianzhi.chen 20231115
     * Each new chip needs to confirm this time with chip design colleagues, which tl721x has confirmed.
     */
    __asm__ __volatile__("nop");__asm__ __volatile__("nop");__asm__ __volatile__("nop");__asm__ __volatile__("nop");
    __asm__ __volatile__("nop");__asm__ __volatile__("nop");__asm__ __volatile__("nop");__asm__ __volatile__("nop");
    __asm__ __volatile__("nop");__asm__ __volatile__("nop");__asm__ __volatile__("nop");__asm__ __volatile__("nop");
    __asm__ __volatile__("nop");__asm__ __volatile__("nop");__asm__ __volatile__("nop");__asm__ __volatile__("nop");

    stimer_wait_write_32k_done();
}

/**
 * Reading a 32k tick value using a digital register may cause a crash, so an analog register is used instead.
 * add by bingyu.li,confirmed by jianzhi.chen
 */
/**
 * @brief   This function serves to get the 32k tick.
 * @param   none.
 * @return  variable of 32k tick.
 */
_attribute_ram_code_sec_noinline_ unsigned int clock_get_32k_tick(void)
{
    unsigned int t0 = 0;
    unsigned int t1 = 0;
    unsigned int n = 0;

    while (1) {

        t0 = t1;
        t1 = analog_read_reg8(0x63);
        t1 <<= 8;
        t1 += analog_read_reg8(0x62);
        t1 <<= 8;
        t1 += analog_read_reg8(0x61);
        t1 <<= 8;
        t1 += analog_read_reg8(0x60);
        if (n)
        {
            /**
             * The 32k tick value is read byte by byte. If the read occurs during a jump on the edge, the result will be that several bytes are the value of the previous tick and several bytes are the
             * value of the later tick, resulting in an incorrect tick value. Therefore, after reading the analog register, add a judgment: (t1-t0) is <2 (that is, t1-t0 is 0/1, 0/1 is normal).
             * add by bingyu.li,confirmed by sihui.wang
             */
            if ((unsigned int)(t1 - t0) < 2) {
                return t1;
            }
            /**
             * After checking with BLE team sihui and sunwei, the code for the "else if" branch is redundant, but it has been used for a long time, so it is still used today.
             * add by bingyu.li,confirmed by sihui.wang
             */
            else if ( (t0^t1) == 1 ) {
                return t0;
            }
        }
        n++;
    }
    return t1;
}

/**
 * @brief       This function to select the system clock source.
 * @param[in]   SYS_CLK - the clock source of the system clock.
 * @note        1. Do not switch the clock during the DMA sending and receiving process because during the clock switching process, 
 *                  the system clock will be suspended for a period of time, which may cause data loss.
 *              2. When this function called after power on or deep sleep wakeup, it will perform 24m rc calibration. 
 *                  The usage rules of 24m rc, please refer to the clock_cal_24m_rc() for details.
 *                  If do not want this logic, you can check the usage and precautions of clock_init_calib_24m_rc_cfg().
 */
_attribute_ram_code_sec_noinline_ void clock_init(SYS_CLK_TypeDef SYS_CLK)
{
    if (SYS_CLK == SYS_CLK_48M_DOUBLER || SYS_CLK == SYS_CLK_32M_DOUBLER) {
        analog_write_reg8(0x80, (analog_read_reg8(0x80) & ~0xc0) | 0x40);
    }
    delay_us(10);
    reg_clk_sel_ext = (unsigned char)(SYS_CLK >> 8);
    reg_clk_sel = (unsigned char)SYS_CLK;
    system_clk_type = SYS_CLK;

    sys_clk.cclk    = SYS_CLK >> 16;

    /*
        In some customer application scenarios, they want code execution time to be short and power consumption to be low.
        Meanwhile, they do not concerned about the accuracy of 24m rc or they want to control the calibration cycle themselves. 
        Therefore, here we provide a way for users to configure the calibration logic without affecting compatibility.
        Before invoking this interface, ensure that the current system clock is not 24M rc.
        Otherwise, the system clock will fluctuate, affecting the normal operation of the chip.
    */
    if((g_pm_status_info.mcu_status != MCU_DEEPRET_BACK) && (g_24m_rc_calib_flag == 1))
    {
        clock_cal_24m_rc();
    }
    efuse_timing_cfg();
}


/**
 * @brief     This function performs to configure whether to calibrate the 24m rc in the clock_init() when power-on or wakeup from deep sleep mode.
 *              If wakeup from deep retention sleep mode will not calibrate.
 * @param[in] calib_flag - Choose whether to calibrate the 24m rc or not.
 *                      1 - calibrate; 0 - not calibrate
 * @return    none
 * @note      This function will not take effect until it is called before clock_init(). 
 */
void clock_init_calib_24m_rc_cfg(char calib_flag)
{
    g_24m_rc_calib_flag = calib_flag;
}

