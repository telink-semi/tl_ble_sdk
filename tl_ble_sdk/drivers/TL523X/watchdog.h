/********************************************************************************************************
 * @file    watchdog.h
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
/** @page WATCHDOG
 *
 *  Introduction
 *  ===============
 *   -----------------------------------------------------------------------------------------------------------------------------------------------
 *  |  watchdog mode | timer source |            Usage scenarios                         |                          note                            |
 *   -----------------------------------------------------------------------------------------------------------------------------------------------
 *  |                |              |                                                    |the timer watchdog does not work while sleep              |
 *  | timer watchdog | system clock | only reset exceptions that occur during active     |(because its clock source is no longer available)         |
 *  |                |              |                                                    |                                                          |
 *   -----------------------------------------------------------------------------------------------------------------------------------------------
 *  |                |              |                                                    |If want to use 32K watchdog to handle sleep exceptions,   |
 *  | 32k watchdog   |  32k timer   | 1. reset exceptions that occur during active       |need to pay attention:if there is no timer as the wake-up |
 *  |                |              | 2. reset exceptions that occur during sleep wakeup |source in the sleep state,32K watchdog cannot be enabled. |
 *  |                |              |                                                    |                                                          |
 *   -----------------------------------------------------------------------------------------------------------------------------------------------
 *  API Reference
 *  ===============
 *  Header File: watchdog.h
 */
#pragma once

#include "lib/include/sys.h"
#include "lib/include/core.h"
#include "reg_include/register.h"
#include "analog.h"
#include "clock.h"
#include "reg_include/timer_reg.h"

enum{
    FLD_SC_WD_STATUS  =          BIT(0),
    FLD_SC_ALL_STATUS =          BIT(1),
};

/**
 * @brief   wakeup tick type definition
 */
typedef enum
{
    WK_32K_CLK_WIDTH_256MS      = 0x00,
    WK_32K_CLK_WIDTH_8192MS     = 0x20,
    WK_32K_CLK_WIDTH_262144MS   = 0x40,
    WK_32K_CLK_WIDTH_8388608MS  = 0x60,
} wd_32k_clk_sel_e;

typedef struct {
    wd_32k_clk_sel_e clk_sel;
    unsigned int width_ms;
} wd_32k_gear_t;

/**
 * @brief     This function set the feed dog capture value (capture_tick), the clock source is the system clock.
 *               When this capture value is reached, the chip will restart. The actual capture value is only high 14Bits will work,
 *               so there will be some deviation from the set value, the deviation can be calculated by the following principle,
 *               the actual capture value is: capture_tick = (period_ms*tick_per_ms) & 0xfffc0000.
 * @param[in] period_ms - feeding period time, the unit is ms
 * @return    none
 * @note      Since the SW reset of Raptor A0 cannot be used, it also leads to the inability to use the Timer watchdog.
 */
static inline void wd_set_interval_ms(unsigned int period_ms)
{
    static unsigned short tmp_period_ms = 0;
    /*tick_per_ms = sys_clk.pclk(MHz) * 1000, the same as the other TL series chips*/
    tmp_period_ms = (period_ms*(sys_clk.pclk*1000)>>18);
    reg_tmr2_tick = 0x00000000;    //reset tick register
    reg_tmr_ctrl=(((reg_tmr_ctrl&(~FLD_TMR_WD_CAPT))|((tmp_period_ms<<9)&FLD_TMR_WD_CAPT))&0x00ffffff);//set the capture register

}

/**
 * @brief     start watchdog. ie enable watchdog
 * @param[in] none
 * @return    none
 * @note      Since the SW reset of Raptor A0 cannot be used, it also leads to the inability to use the Timer watchdog.
 */
static inline void wd_start(void){
    BM_SET(reg_tmr_ctrl8, FLD_TMR2_EN);
    BM_SET(reg_wd_ctrl1, FLD_WD_EN);
}
/**
 * @brief     stop watchdog. ie disable watchdog
 * @param[in] none
 * @return    none
 * @note      Since the SW reset of Raptor A0 cannot be used, it also leads to the inability to use the Timer watchdog.
 */
static inline void wd_stop(void){
    BM_CLR(reg_wd_ctrl1, FLD_WD_EN);
}

/**
 * @brief     clear watchdog.
 * @param[in] none
 * @return    none
 * @note      Since the SW reset of Raptor A0 cannot be used, it also leads to the inability to use the Timer watchdog.
 */
static inline void wd_clear(void)
{
    reg_tmr_sta = FLD_TMR_STA_WD;
}

/**
 * @brief     get watchdog overflow status.
 * @return    watchdog overflow status.
 */
static inline unsigned char wd_get_status(void)
{
    return (reg_tmr_wdt_status & FLD_WD_STATUS);
}

/**
 * @brief     Clear the reset state caused by the watchdog overflow.
 * @return    none.
 */
static inline void wd_clear_status(void)
{
    reg_tmr_wdt_status = FLD_WD_STATUS;
}

/**
 * @brief     start 32k watchdog.
 * @return    none.
 * @note      For otp products, if all codes cannot be executed in ram code, there will be a risk of crash,
 *            so 32K watchdog needs to be enabled to reduce the risk (this interface must be put in ram code to reduce the risk, if put in text segment, there will be a risk of error).
 */
_attribute_ram_code_sec_noinline_ void wd_32k_start(void);

/**
 * @brief     stop 32k watchdog.
 * @return    none.
 * @note      For otp products, if all codes cannot be executed in ram code, there will be a risk of crash,
 *            so 32K watchdog needs to be enabled to reduce the risk (this interface must be put in ram code to reduce the risk, if put in text segment, there will be a risk of error).
 * @note      -# the interface sys_init() must be called before this interface can be invoked.
 *            -# after calling this interface, wd_32k_get_status() will be cleared.
 */
_attribute_ram_code_sec_noinline_ void wd_32k_stop(void);

/**
 * @brief     feed 32k watch dog.
 * @return    none.
 */
_attribute_ram_code_sec_noinline_ void wd_32k_feed(void);

/**
 * @brief     get 32k watch dog count.
 * @return    32k watch dog count.
 */
_attribute_ram_code_sec_noinline_ unsigned int wd_32k_get_count_ms(void);

/**
 * @brief     get 32k watchdog overflow status.
 * @return    watchdog overflow status.
 * @note      -# After the 32k watchdog reboot returns, the status is set to 1,before the mcu enters the next state, wd_32k_clear_status() must be used to clear the status,
 *               otherwise, the next status judgment of the mcu will be affected;
 *            -# When the status is set to 1, if it is not cleared by calling wd_32k_clear_status():
 *                - software reboot(tlk_sys_reboot())/deep/deepretation/32k watchdog come back,the interface status remains;
 *                - power cyele/reset pin/vbus detect come back, the status of the interface is lost;
 */
_attribute_ram_code_sec_noinline_ unsigned char wd_32k_get_status(void);

/**
 * @brief     Clear the reset state caused by the 32k watchdog overflow.
 * @return    none.
 * @note      -# the interface sys_init() must be called before this interface can be invoked.
 */
_attribute_ram_code_sec_noinline_ void wd_32k_clear_status(void);

/**
 * @brief     This function set the watchdog trigger time.
 * @param[in] period_ms - The watchdog trigger time. Unit is  millisecond.
 * @return    none.
 */
_attribute_ram_code_sec_noinline_ void wd_32k_set_target_value(wd_32k_clk_sel_e wd_32k_clk_sel, unsigned char wd_32k_target);

/**
 * @brief     This function set the watchdog trigger time.
 * @param[in] period_ms - The watchdog trigger time. Unit is millisecond.
 * @return    none.
 * @note      | period(ms)                   | 256-8192 | 8192-262144 |  262144-8388608 | 8388608-268435456 |
 *            | One wd clock cycle width(ms) |   256    |    8192     |     262144      |       8388608     |
 */
_attribute_ram_code_sec_noinline_ void wd_32k_set_interval_ms(unsigned int period_ms);
