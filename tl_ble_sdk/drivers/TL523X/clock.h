/********************************************************************************************************
 * @file    clock.h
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
#pragma once

#include "compiler.h"
#include "reg_include/register.h"

#define DOUBLER_48M_SYSCLK_48M     clock_init(SYS_CLK_48M_DOUBLER)
#define DOUBLER_48M_SYSCLK_32M     clock_init(SYS_CLK_32M_DOUBLER)
#define XTAL_24M_SYSCLK_24M        clock_init(SYS_CLK_24M_CRYSTAL)
#define XTAL_24M_SYSCLK_16M        clock_init(SYS_CLK_16M_CRYSTAL)
#define XTAL_24M_SYSCLK_12M        clock_init(SYS_CLK_12M_CRYSTAL)

#define RC_24M_SYSCLK_24M       clock_init(SYS_CLK_24M_RC)

typedef enum{
    SYS_CLK_12M_CRYSTAL = (0x01 << 8) | 0x42 | (12<<16),
    SYS_CLK_16M_CRYSTAL = (0x01 << 8) | 0x60 | (16<<16),
    SYS_CLK_24M_CRYSTAL = (0x01 << 8) | 0x20 | (24<<16),
    SYS_CLK_32M_DOUBLER = (0x00 << 8) | 0x60 | (32<<16),
    SYS_CLK_48M_DOUBLER = (0x00 << 8) | 0x20 | (48<<16),
    SYS_CLK_24M_RC      = 0x00 | (24<<16),

}SYS_CLK_TypeDef;

/**
 * @brief 32K clock type.
 * @note  this chip do not support 32k xtal, here is to keep compatibility.
 */
typedef enum
{
    CLK_32K_RC   = 0,
} clk_32k_type_e;

/**
 *  @brief  Define sys_clk struct.
 */
typedef struct
{
    unsigned char  cclk;     /**< cpu clk */
    unsigned char  hclk;     /**< hclk */
    unsigned char  pclk;     /**< pclk */
    unsigned char  mspi_clk; /**< mspi_clk */
} sys_clk_t;

/**
 *  @brief  Define sys_clk_config_t struct.
 */
typedef struct
{
    unsigned char clk_sel_l;     /* 0x66 */
    unsigned char clk_sel_h;     /* 0x70 */
    unsigned char rc_24m_is_used;
    unsigned char resv;
} sys_clk_config_t;

extern sys_clk_config_t sys_clk_config;

/**
 * @brief system clock power up status.
 */
typedef enum
{
    MODULE_CPU  = BIT(0),
    MODULE_MSPI = BIT(1),
    MODULE_GSPI = BIT(2), //The driver does not provide an interface for selecting 24M RC,
                          //so no relevant processing is done here.
    MODULE_LSPI = BIT(3), //The driver does not provide an interface for selecting 24M RC,
                          //so no relevant processing is done here.
} clk_src_use_modules_e;
/**********************************************************************************************************************
 *                                     global variable declaration                                                    *
 *********************************************************************************************************************/
extern unsigned int system_clk_type;
extern sys_clk_t      sys_clk;
//extern clk_32k_type_e g_clk_32k_src;
extern unsigned char g_sys_clk_freq;
extern unsigned char g_24m_rc_is_used;
/**********************************************************************************************************************
 *                                      global function prototype                                                     *
 *********************************************************************************************************************/

/**
 * @brief       This function to get the system clock source.
 * @param[in]   none
 * @return      system clock source
 */

static inline int clock_get_system_clk(void)
{
    return system_clk_type;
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
_attribute_ram_code_sec_noinline_ void clock_init(SYS_CLK_TypeDef SYS_CLK);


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
 */
void clock_cal_24m_rc(void);

/**
 * @brief     This function performs to select 32K as the system clock source.
 * @param[in] none.
 * @return    none.
 * @note      1. If a more accurate 32K RC timing is required, then to prevent temperature effects, calibration can be performed regularly.
 *            2. If it is to ensure accurate sleep time, then the 32K RC calibration is not necessary. Although sleep time is measured by 32K RC, 
 *                  sleep time is obtained through tracking way and will not affected by 32K RC deviation. So in this scenario, it is necessary to 
 *                  calibrate once when power-on (to prevent significant frequency deviation caused by 32K RC), and regular calibration is not necessary.
 */
void clock_cal_32k_rc(void);

/**
 * @brief  This function serves to get the 32k tick.
 * @param  none.
 * @return variable of 32k tick.
 */
_attribute_ram_code_sec_noinline_ unsigned int clock_get_32k_tick(void);

/**
 * @brief  This function serves to set the 32k tick.
 * @param  tick - the value of to be set to 32k.
 * @return none.
 */
_attribute_ram_code_sec_noinline_ void clock_set_32k_tick(unsigned int tick);

/**
 * @brief       This function use to set all clock to default. 
 * @return      none.
 */
static _always_inline void clock_set_all_clock_to_default(void)
{
    reg_clk_sel = (unsigned char)SYS_CLK_24M_RC;              //change to 24M rc clock
}

/**
 * @brief       This function use to save all clock configuration for the follow-up restore. 
 * @return      system clock config.
 * @note        This function needs to be used in conjunction with clock_restore_clock_config().
 */
static _always_inline void clock_save_clock_config(void)
{
    sys_clk_config.clk_sel_l = reg_clk_sel;
    sys_clk_config.clk_sel_h = reg_clk_sel_ext;
}

/**
 * @brief       This function use to restore all previously saved clock configurations.
 * @param[in]   src - system clock config.
 * @return      none.
 * @note        This function needs to be used in conjunction with clock_save_clock_config().
 */
static _always_inline void clock_restore_clock_config(void)
{
    reg_clk_sel_ext = sys_clk_config.clk_sel_h;
    reg_clk_sel     = sys_clk_config.clk_sel_l;
}

/**
 * @brief     This function performs to configure whether to calibrate the 24m rc in the clock_init() when power-on or wakeup from deep sleep mode.
 *              If wakeup from deep retention sleep mode will not calibrate.
 * @param[in] calib_flag - Choose whether to calibrate the 24m rc or not.
 *                      1 - calibrate; 0 - not calibrate
 * @return    none
 * @note      This function will not take effect until it is called before clock_init(). 
 */
void clock_init_calib_24m_rc_cfg(char calib_flag);

