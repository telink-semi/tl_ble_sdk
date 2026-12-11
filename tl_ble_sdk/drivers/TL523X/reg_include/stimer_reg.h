/********************************************************************************************************
 * @file    stimer_reg.h
 *
 * @brief   This is the header file for tl523x
 *
 * @author  Driver Group
 * @date    2026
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
#ifndef STIMER_REG_H
#define STIMER_REG_H
#include "soc.h"

/*******************************      system timer registers: 0x740      ******************************/

#define reg_system_tick         REG_ADDR32(0x740)
#define reg_system_irq_level    REG_ADDR32(0x744)
#define reg_system_irq_mask     REG_ADDR8(0x748)
typedef enum
{
    FLD_SYSTEM_IRQ_32K_CAL_MASK    = BIT(0), /**
                                            When the current tick value of the system timer reaches the preset tick value,the IRQ_SYSTIMER interrupt is generated,
                                            This mask must be turned on if you want to trigger an interrupt.
                                            If you do not trigger an interrupt and only polling can detect the state, this mask also needs to be turned on.
                                          */
    FLD_SYSTEM_READ_32K_DONE_MASK  = BIT(1), /**
                                            When the system timer completes the calibration of 32k timer,the IRQ_SYSTIMER interrupt is generated,
                                            This mask must be turned on if you want to trigger an interrupt.
                                            If you do not trigger an interrupt and only polling can detect the state, this mask also needs to be turned on.
                                          */
    FLD_SYSTEM_IRQ_MASK            = BIT(2),
} stimer_irq_mask_e;

#define reg_system_cal_irq          REG_ADDR8(0x749)
typedef enum
{
    FLD_SYSTEM_32K_IRQ          = BIT(0), /**
                                                Get interrupt status:stimer_get_irq_status(),clear interrupt status:stimer_clr_irq_status().
                                                The interrupt flag bit needs to be manually cleared.
                                              */
    FLD_SYSTEM_READ_32K_DONE_IRQ    = BIT(1), /**
                                                Get interrupt status:stimer_get_irq_status(),clear interrupt status:stimer_clr_irq_status().
                                                The interrupt flag bit needs to be manually cleared.
                                             <p>
                                                In Non-dma mode,the received data is read by stimer_get_tracking_32k_value().
                                              */
    FLD_SYSTEM_IRQ             = BIT(2), /**
                                            Get interrupt status:stimer_get_irq_status(),clear interrupt status:stimer_clr_irq_status().
                                            The interrupt flag bit needs to be manually cleared.
                                          */
} stimer_irq_status_e;

#define reg_system_ctrl             REG_ADDR8(0x74a)
enum{
    FLD_SYSTEM_32K_WR_EN        =   BIT(0),
    FLD_SYSTEM_TIMER_MANUAL_EN  =   BIT(1),
    FLD_SYSTEM_TIMER_AUTO_EN    =   BIT(2),
    FLD_SYSTEM_32K_CAL_EN       =   BIT(3),
    FLD_SYSTEM_32K_CAL_MODE     =   BIT_RNG(4,7),
};

#define reg_system_status           REG_ADDR8(0x74b)
enum{
    FLD_SYSTEM_TIMER_STATUS             =   BIT(0),
    FLD_SYSTEM_CMD_SYNC_TRIG            =   BIT(1),
    FLD_SYSTEM_CMD_SET_TRIG             =   BIT(2),
    FLD_SYSTEM_CMD_SYNC                 =   BIT(3),
    FLD_SYSTEM_RD_BUSY                  =   BIT(6),

    FLD_SYSTEM_32K_TIMER_SYNC_TRIG      =   BIT(3),
    FLD_SYSTEM_STATE_MACHINE_STATUS     =   BIT_RNG(3,4),
    FLD_SYSTEM_32K_TIMER_UPDATE_RD      =   BIT(5),
    FLD_SYSTEM_32K_TIMER_CLEAR_RD      =   BIT(5),
    FLD_SYSTEM_32K_TIMER_BUSY           =   BIT(6),
};

#define reg_system_32k_tick_wt      REG_ADDR32(0x74c)
#define reg_system_32k_tick_rd      REG_ADDR32(0x750)
#define reg_system_32k_tick_cal     REG_ADDR32(0x754)

#endif
