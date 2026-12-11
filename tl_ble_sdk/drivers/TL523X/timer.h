/********************************************************************************************************
 * @file    timer.h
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
#ifndef TIMER_H
#define TIMER_H

#include "bit.h"
#include "reg_include/timer_reg.h"
#include "gpio.h"

/**********************************************************************************************************************
 *                                         global data type                                                           *
 *********************************************************************************************************************/

/**
 * @brief     Timer type enumeration.
 */
typedef enum {
    TIMER0,     /**< Timer 0 channel */
    TIMER1,     /**< Timer 1 channel */
    TIMER2,     /**< Timer 2 channel */
} timer_type_e;

/**
 * @brief     Timer irq type enumeration.
 */
typedef enum {
    TMR_STA_TMR0,     /**< Timer 0 channel */
    TMR_STA_TMR1,     /**< Timer 1 channel */
    TMR_STA_TMR2,     /**< Timer 2 channel */
} timer_irq_type_e;

/**
 * @brief     Timer mode enumeration.
 */
typedef enum {
    TIMER_MODE_SYSCLK        = 0, /**< System clock mode - timer counts system clock cycles */
    TIMER_MODE_GPIO_TRIGGER  = 1, /**< GPIO trigger mode - timer starts counting on GPIO edge */
    TIMER_MODE_GPIO_WIDTH    = 2, /**< GPIO width mode - measures GPIO pulse width */
    TIMER_MODE_TICK          = 3, /**< Tick mode - timer counts down from preset value */
} timer_mode_e;

/**********************************************************************************************************************
 *                                      inline function prototypes                                                   *
 *********************************************************************************************************************/

/**
 * @brief     This function refer to get timer irq status.
 * @param[in] status - variable of enum to select the timer interrupt source.
 * @retval    non-zero - the interrupt occurred.
 * @retval    zero - the interrupt did not occur.
 */
static inline unsigned char timer_get_irq_status(timer_irq_type_e status)
{
    switch (status) {
        case TMR_STA_TMR0:
            return (reg_tmr_sta & FLD_TMR_STA_TMR0) ? 1 : 0;
        case TMR_STA_TMR1:
            return (reg_tmr_sta & FLD_TMR_STA_TMR1) ? 1 : 0;
        case TMR_STA_TMR2:
            return (reg_tmr_sta & FLD_TMR_STA_TMR2) ? 1 : 0;
        default:
            return 0;
    }
}

/**
 * @brief     This function refer to clear timer irq status.
 * @param[in] status - variable of enumeration to select the timer interrupt source.
 * @return    none
 */
static inline void timer_clr_irq_status(timer_irq_type_e status)
{
    switch (status) {
        case TMR_STA_TMR0:
            reg_tmr_sta = FLD_TMR_STA_TMR0;
            break;
        case TMR_STA_TMR1:
            reg_tmr_sta = FLD_TMR_STA_TMR1;
            break;
        case TMR_STA_TMR2:
            reg_tmr_sta = FLD_TMR_STA_TMR2;
            break;
        default:
            break;
    }
}

/**
 * @brief   This function refer to set timer0 tick .
 * @param[in] tick - the tick of timer0
 * @return  none
 */
static inline void timer0_set_tick(unsigned int tick)
{
    reg_tmr0_tick = tick;
}

/**
 * @brief   This function refer to get timer0 tick.
 * @return  timer0 tick value
 */
static inline unsigned int timer0_get_tick(void)
{
    return reg_tmr0_tick;
}

/**
 * @brief   This function refer to set timer1 tick.
 * @param[in] tick - the tick of timer1
 * @return  none
 */
static inline void timer1_set_tick(unsigned int tick)
{
    reg_tmr1_tick = tick;
}

/**
 * @brief   This function refer to get timer1 tick.
 * @return  timer1 tick value
 */
static inline unsigned int timer1_get_tick(void)
{
    return reg_tmr1_tick;
}

/**
 * @brief   This function refer to set timer2 tick.
 * @param[in] tick - the tick of timer2
 * @return  none
 */
static inline void timer2_set_tick(unsigned int tick)
{
    reg_tmr2_tick = tick;
}

/**
 * @brief   This function refer to get timer2 tick.
 * @return  timer2 tick value
 */
static inline unsigned int timer2_get_tick(void)
{
    return reg_tmr2_tick;
}

/**
 * @brief   This function refer to get timer0 gpio width.
 * @return  gpio width value
 */
static inline unsigned int timer0_get_gpio_width(void)
{
    return reg_tmr0_tick;
}

/**
 * @brief   This function refer to get timer1 gpio width.
 * @return  gpio width value
 */
static inline unsigned int timer1_get_gpio_width(void)
{
    return reg_tmr1_tick;
}

/**
 * @brief   This function refer to get timer2 gpio width.
 * @return  gpio width value
 */
static inline unsigned int timer2_get_gpio_width(void)
{
    return reg_tmr2_tick;
}

/**
 * @brief     This function set to initial tick for timer0/timer1/timer2.
 * @param[in] type - timer0/timer1/timer2.
 * @param[in] init_tick - initial tick value.
 * @return    none
 */
static inline void timer_set_init_tick(timer_type_e type, unsigned int init_tick)
{
    switch (type) {
        case TIMER0:
            reg_tmr0_tick = init_tick;
            break;
        case TIMER1:
            reg_tmr1_tick = init_tick;
            break;
        case TIMER2:
            reg_tmr2_tick = init_tick;
            break;
        default:
            break;
    }
}

/**
 * @brief     This function set to capture tick for timer0/timer1/timer2.
 * @param[in] type - timer0/timer1/timer2.
 * @param[in] cap_tick - set capture tick value.
 * @return    none
 */
static inline void timer_set_cap_tick(timer_type_e type, unsigned int cap_tick)
{
    switch (type) {
        case TIMER0:
            reg_tmr0_capt = cap_tick;
            break;
        case TIMER1:
            reg_tmr1_capt = cap_tick;
            break;
        case TIMER2:
            reg_tmr2_capt = cap_tick;
            break;
        default:
            break;
    }
}

/**********************************************************************************************************************
 *                                      global function prototypes                                                   *
 *********************************************************************************************************************/

/**
 * @brief     the specified timer start working.
 * @param[in] type - select the timer to start.
 * @return    none
 */
void timer_start(timer_type_e type);

/**
 * @brief     set mode of timer.
 * @param[in] type - select the timer to start.
 * @param[in] mode - select mode for timer.
 * @return    none
 */
void timer_set_mode(timer_type_e type, timer_mode_e mode);

/**
 * @brief     initiate GPIO for gpio trigger and gpio width mode of timer.
 * @param[in] type - select the timer to start.
 * @param[in] pin - select pin for timer.
 * @param[in] pol - select polarity for gpio trigger and gpio width
 * @return    none
 */
void timer_gpio_init(timer_type_e type, gpio_pin_e pin, gpio_pol_e pol);

/**
 * @brief     the specified timer stop working.
 * @param[in] type - select the timer to stop.
 * @return    none
 */
void timer_stop(timer_type_e type);

#endif /* TIMER_H */
