/********************************************************************************************************
 * @file    timer_reg.h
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
#ifndef TIMER_REG_H
#define TIMER_REG_H

#include "soc.h"

/*******************************      timer registers: 0x620      ******************************/
#define TIMER_BASE_ADDR 0x620

/**
 * This register is used to configure timer control.
 * BIT[0]: Timer0 enable.
 * BIT[1:2]: Timer0 mode selection.
 * BIT[3]: Timer1 enable.
 * BIT[4:5]: Timer1 mode selection.
 * BIT[6]: Timer2 enable.
 * BIT[7:8]: Timer2 mode selection.
 * BIT[9:22]: Watchdog capture value.
 * BIT[23]: Watchdog enable.
 * BIT[24]: Timer0 status.
 * BIT[25]: Timer1 status.
 * BIT[26]: Timer2 status.
 * BIT[27]: Clear watchdog.
 */
#define reg_tmr_ctrl            REG_ADDR32(TIMER_BASE_ADDR + 0x00)
#define reg_tmr_ctrl16          REG_ADDR16(TIMER_BASE_ADDR + 0x00)
#define reg_tmr_ctrl8           REG_ADDR8(TIMER_BASE_ADDR + 0x00)

enum{
    FLD_TMR0_EN              = BIT(0),
    FLD_TMR0_MODE            = BIT_RNG(1, 2),
    FLD_TMR1_EN              = BIT(3),
    FLD_TMR1_MODE            = BIT_RNG(4, 5),
    FLD_TMR2_EN              = BIT(6),
    FLD_TMR2_MODE            = BIT_RNG(7, 8),
    FLD_TMR_WD_CAPT          = BIT_RNG(9, 22),
    FLD_TMR_WD_EN            = BIT(23),
    FLD_TMR0_STA             = BIT(24),
    FLD_TMR1_STA             = BIT(25),
    FLD_TMR2_STA             = BIT(26),
    FLD_CLR_WD               = BIT(27),
};

/**
 * This register is used to configure watchdog control.
 * BIT[7]: Watchdog enable.
 */
#define reg_wd_ctrl1            REG_ADDR8(TIMER_BASE_ADDR + 0x02)

enum{
    FLD_WD_EN                = BIT(7),
};

/**
 * This register is used to indicate timer status.
 * BIT[0]: Timer0 status.
 * BIT[1]: Timer1 status.
 * BIT[2]: Timer2 status.
 * BIT[3]: Watchdog status.
 */
#define reg_tmr_sta             REG_ADDR8(TIMER_BASE_ADDR + 0x03)

enum{
    FLD_TMR_STA_TMR0         = BIT(0),
    FLD_TMR_STA_TMR1         = BIT(1),
    FLD_TMR_STA_TMR2         = BIT(2),
    FLD_TMR_STA_WD           = BIT(3),
};

/**
 * This register is used to capture the current value of Timer0.
 */
#define reg_tmr0_capt           REG_ADDR32(TIMER_BASE_ADDR + 0x04)

/**
 * This register is used to capture the current value of Timer1.
 */
#define reg_tmr1_capt           REG_ADDR32(TIMER_BASE_ADDR + 0x08)

/**
 * This register is used to capture the current value of Timer2.
 */
#define reg_tmr2_capt           REG_ADDR32(TIMER_BASE_ADDR + 0x0c)

/**
 * This register is used to capture the current value of Timer i.
 * @param i - Timer number (0-2)
 */
#define reg_tmr_capt(i)         REG_ADDR32(TIMER_BASE_ADDR + 0x04 + ((i) << 2))

/**
 * This register is used to set the tick value for Timer0.
 */
#define reg_tmr0_tick           REG_ADDR32(TIMER_BASE_ADDR + 0x10)

/**
 * This register is used to set the tick value for Timer1.
 */
#define reg_tmr1_tick           REG_ADDR32(TIMER_BASE_ADDR + 0x14)

/**
 * This register is used to set the tick value for Timer2.
 */
#define reg_tmr2_tick           REG_ADDR32(TIMER_BASE_ADDR + 0x18)

/**
 * This register is used to set the tick value for Timer i.
 * @param i - Timer number (0-2)
 */
#define reg_tmr_tick(i)         REG_ADDR32(TIMER_BASE_ADDR + 0x10 + ((i) << 2))

#endif /* TIMER_REG_H */
