/********************************************************************************************************
 * @file    lpc.h
 *
 * @brief   This is the header file for tl322x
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
#pragma once

#include "lib/include/analog.h"
#include "pem.h"
#include "lib/include/pm/pm.h"
#include "lpc_flash_prot.h"

/**
 * define input IO.
 */
typedef enum
{
    LPC_INPUT_PB1 = 1,
    LPC_INPUT_PB2 = 2,
    LPC_INPUT_PB3 = 3,
    LPC_INPUT_PB4 = 4,
    LPC_INPUT_PB5 = 5,
    LPC_INPUT_PB6 = 6,
    LPC_INPUT_PB7 = 7,
} lpc_input_channel_e;

/**
 * define work mode.
 */
typedef enum
{
    LPC_NORMAL = 0,
    LPC_LOWPOWER,
} lpc_mode_e;

/**
 * define Reference voltage.
 * When BG or UVLO is enabled, the same value in the register represents a different vref value.
 * Default is UVLO Vref.
 */
typedef enum
{
    LPC_REF_974MV = 1,
    LPC_REF_923MV = 2,
    LPC_REF_872MV = 3,
    LPC_REF_820MV = 4,
    LPC_REF_PB0   = 5,
    LPC_REF_PB3   = 6,
} lpc_reference_e;

/**
 * define scale.
 * The input voltage is multiplied by the voltage divider factor and then compared to the reference voltage.
 */
typedef enum
{
    LPC_SCALING_PER25  = 0, // 1/4
    LPC_SCALING_PER50  = 1, // 2/4
    LPC_SCALING_PER75  = 2, // 3/4
    LPC_SCALING_PER100 = 3, // 4/4
} lpc_scaling_e;

/**
 * @brief       This function servers to powers down low power comparator.
 * @return      none.
 */
static inline void lpc_power_down(void)
{
#if (PM_POWER_OPTIMIZATION)
    g_areg_aon_06 |= FLD_PD_LC_COMP_3V;
    analog_write_reg8(areg_aon_0x06, g_areg_aon_06);
#else
    analog_write_reg8(0x06, (analog_read_reg8(0x06)) | FLD_PD_LC_COMP_3V);
#endif
}

/**
 * @brief       This function servers to power on low power comparator.
 * @return      none.
 */
static inline void lpc_power_on(void)
{
#if (PM_POWER_OPTIMIZATION)
    g_areg_aon_06 &= ~FLD_PD_LC_COMP_3V;
    analog_write_reg8(areg_aon_0x06, g_areg_aon_06);
#else
    analog_write_reg8(0x06, analog_read_reg8(0x06) & ~(FLD_PD_LC_COMP_3V));
#endif
}

/**
 * @brief       This function selects input channel for low power comparator.
 * @param[in]   pin     - selected input channel.Input derived from external PortB(PB<1>~PB<7>).
 * @return      none.
 */
static inline void lpc_set_input_chn(lpc_input_channel_e pin)
{
    analog_write_reg8(0x0d, (analog_read_reg8(0x0d) & 0xf8) | pin);
}

/**
 * @brief       This function serves to set scaling_coefficient for low power comparator.
 * @param[in]   divider - selected scaling coefficient.(%25,%50,%75,%100)
 * @return      none.
 */
static inline void lpc_set_scaling_coeff(lpc_scaling_e divider)
{
    analog_write_reg8(0x0b, (analog_read_reg8(0x0b) & 0xcf) | (divider << 4));
}

/**
 * @brief       This function serves to get the comparison results.if Vin>Vref 0x108[0]=0,else 0x108[0]=1.
 * @return      comparison results.
 */
static inline unsigned char lpc_get_result(void)
{
    return (analog_read_reg8(areg_0x108) & FLD_LC_COMP_OUT);
}

/**
 * @brief       This function serves to set the low power comparator diff mode.
 * @return      none
 */
static inline void lpc_set_diff_mode(void)
{
    analog_write_reg8(0x0c, analog_read_reg8(0x0c) & 0xf7); //ana_0x0c[3]
}

/**
 * @brief       This function serves to set the low power comparator single mode.
 * @return      none
 */
static inline void lpc_set_single_mode(void)
{
    analog_write_reg8(0x0c, analog_read_reg8(0x0c) | 0x08); //ana_0x0c[3]
}

/**
 * @brief       This function selects input reference voltage for low power comparator.
 * @param[in]   mode    - lower power comparator working mode includes normal mode and low power mode.
 * @param[in]   ref     - selected input reference voltage.
 * @return      none.
 */
void lpc_set_input_ref(lpc_mode_e mode, lpc_reference_e ref);

/**
 * @brief       This function serves to use LPC to trigger DMA via PEM to write the value to reg_rst to hold all reset signals, thereby protecting the flash during the chip power-down process.
 * @param[in]   lpc_chn - selected input channel.Input derived from external PortB(PB<1>~PB<7>).
 * @param[in]   pem_chn - to select the PEM channel.
 * @param[in]   dma_chn - to select the DMA channel.
 * @return      none.
 * @note       -# In order to improve the robustness of the chip during high-speed operation, the low power comparator (LPC) is used to
 *              protect the flash during power-down of the chip.
 *              When this feature is enabled, there are the following limitations:
 *               -# The chip power supply voltage is limited to 2.1V to 4.2V.
 *               -# One of PB[1:7] must be reserved for this feature.
 *               -# One of PEM must be reserved for this feature.
 *               -# One of DMA0-7 must be reserved for this feature.
 *               -# The LPC comparator is dedicated to this feature. While this feature is enabled, do not
 *                  call lpc_gpio_vol_detect_init(), lpc_set_input_chn(), lpc_set_input_ref(),
 *                  lpc_set_scaling_coeff() or lpc_power_down() for other purposes, otherwise the power-down
 *                  threshold will be changed and the protection will not work.
 *               -# Once the PBx pin is used by this feature, it can no longer be used for any other function
 *                  (GPIO or peripheral), and it must stay configured as output-high. If gpio_shutdown(GPIO_ALL)
 *                  (or the GPIO_GROUPB group) or gpio_init(1) is called after this function, make sure they
 *                  do NOT set the pull-down on this pin, because the pull-down will pull it low and may
 *                  falsely trigger the LPC.
 *               -# This function does not initialize the PEM module. pem_init() MUST be called once before
 *                  this function. After this function is called, do NOT call pem_init() again(such as when
 *                  using other PEM channels), otherwise the whole PEM module will be reset and the
 *                  power-down protection will silently fail.
 *               -# The DMA source data is stored at the fixed RAM address(LPC_FLASH_PROT_VALUE_ADDR,
 *                  reserved by the ".word" in cstartup_flash.S/cstartup_nvm.S/cstartup_ram.S and the
 *                  multi-bin SDK cstartup_flash_multi_bin_sdk.S), so all firmwares in the multi-boot chain
 *                  must reserve the same address.
 *               -# It is recommended to call this function as early as possible, so that the flash is
 *                  protected as soon as possible.
 *               -# Before enabling this feature, activate the 32k watchdog or timer watchdog to prevent the LPC from triggering due to power supply voltage fluctuations.
 *                  This prevents the MCU from stalling and the chip from being unable to reset for an extended period.
 */
void lpc_pem_flash_prot_config(lpc_input_channel_e lpc_chn, pem_chn_e pem_chn, dma_chn_e dma_chn);

/**
 * @brief       This function is used to initialize GPIO voltage detection.
 * @param[in]   mode    - lower power comparator working mode includes normal mode and low power mode.
 * @param[in]   pin     - selected input channel.Input derived from external PortB(PB<1>~PB<7>).
 * @param[in]   ref     - selected input reference voltage.
 * @param[in]   divider - selected scaling coefficient.(%25,%50,%75,%100)
 * @return      none.
 */
void lpc_gpio_vol_detect_init(lpc_mode_e mode, lpc_input_channel_e pin, lpc_reference_e ref,lpc_scaling_e divider);

