/********************************************************************************************************
 * @file    plic_sw.h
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
/** @page PLIC_SW
 *
 *  Introduction
 *  ===============
 *   Software Platform-Level Interrupt Controller(PLIC_SW)
 *
 *  API Reference
 *  ===============
 *  Header File: plic_sw.h
 *
 *  PLIC_SW features
 *  ===============
 *    - Number of interrupt : 1.
 *    - Software-programmable interrupt generation.
 *
 *  How to use this driver
 *  ===============
 *    -# Enable global interrupt using the function core_interrupt_enable().
 *    -# Enable MSI(Machine Software Interrupt) using the function core_mie_enable()
 *    -# Enable plic_sw interrupt using the function plic_sw_interrupt_enable().
 *    -# Trigger a software interrupt using the function plic_sw_set_pending().
 *    -# Re-implement the mswi_irq_handler() function and write your application code in it.
 * 
 */

#ifndef __PLIC_SW_H_
#define __PLIC_SW_H_
#include "reg_include/plic_sw_reg.h"

/**
 * @brief       This function serves to set software interrupt pending. its means trigger a software interrupt.
 * @return      none
 */
static inline void plic_sw_set_pending(void)
{
    BM_SET(reg_irq_sw_pending, FLD_PLIC_SW_SRC); 
}

/**
 * @brief       This function serves to clear software interrupt pending. its means clear the software interrupt.
 * @return      none
 */
static inline void plic_sw_clear_pending(void)
{
    BM_CLR(reg_irq_sw_pending, FLD_PLIC_SW_SRC); 
}

#endif /* end of __PLIC_SW_H_ */
