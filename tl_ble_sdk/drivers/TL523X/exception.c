/********************************************************************************************************
 * @file    exception.c
 *
 * @brief   This is the source file for tl523x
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

#include "driver.h"

/**
 * @brief The value of the mtval register when the exception is entered.
 */
static volatile long exception_mtval;

/**
 * @brief The value of the mepc register when the exception is entered.
 */
static volatile long exception_mepc;

/**
 * @brief The value of the mstatus register when the exception is entered.
 */
static volatile long exception_mstatus;

/**
 * @brief The value of the mcause register when the exception is entered.
 */
static volatile long exception_mcause;

/**
 * @brief     Default mtime irq handler.
 * @return    none
 */
__attribute__((weak)) void mtime_irq_handler(void)
{
}

/**
 * @brief     Default swi irq handler.
 * @return    none
 */
__attribute__((weak)) void mswi_irq_handler(void)
{
}

/**
 * @brief     Default exception irq handler.
 * @return      none
 */
__attribute__((weak)) void except_handler(void)
{
    /* unhandled trap */
    while (1)
    {
        __asm__("nop");
    }
}

/**
 * @brief       This function service to handle all the platform pre-defined
 * interrupt or exception.
 * @return      none
 */
_attribute_ram_code_sec_noinline_ void trap_entry(void) __attribute__((interrupt("machine"), aligned(4)));
extern void (*__vectors[])(void);

__attribute__((weak)) void trap_entry(void)
{
    exception_mtval   = read_csr(NDS_MTVAL);
    exception_mepc    = read_csr(NDS_MEPC);
    exception_mstatus = read_csr(NDS_MSTATUS);
    exception_mcause  = read_csr(NDS_MCAUSE);

    long mcause  = read_csr(NDS_MCAUSE);
    long mepc    = 0;
    long mstatus = 0;

    if (g_plic_preempt_en)
    {
        mepc    = read_csr(NDS_MEPC);
        mstatus = read_csr(NDS_MSTATUS);
    }

    if ((mcause & 0x80000000UL) && ((mcause & 0x7FFFFFFFUL) == 11))
    {
        unsigned int claim_irq = 0;
        unsigned int threshold = 0;
        claim_irq              = plic_interrupt_claim();
        threshold              = reg_irq_threshold;
        reg_irq_threshold      = reg_irq_src_priority(claim_irq);

        void (*handler)(void) = __vectors[claim_irq];
        handler();

        reg_irq_threshold = threshold;
    }
    else if ((mcause & 0x80000000UL) && ((mcause & 0x7FFFFFFFUL) == 7)) /* machine timer interrupt */
    {
        if (g_plic_preempt_en)
        {
            /* before enable global interrupt,disable the timer interrupt to prevent re-entry */
            core_mie_disable(FLD_MIE_MTIE);
            set_csr(NDS_MSTATUS, FLD_MSTATUS_MIE);
        }

        mtime_irq_handler();

        if (g_plic_preempt_en)
        {
            clear_csr(NDS_MSTATUS, FLD_MSTATUS_MIE);
            /* re-enable the timer interrupt. */
            core_mie_enable(FLD_MIE_MTIE);
        }
    }
    else if ((mcause & 0x80000000UL) && ((mcause & 0x7FFFFFFFUL) == 3)) /* machine software interrupt */
    {
        plic_sw_clear_pending();

        /* if support interrupt nest,enable global interrupt */
        if (g_plic_preempt_en)
        {
            set_csr(NDS_MSTATUS, FLD_MSTATUS_MIE);
        }

        mswi_irq_handler();

        if (g_plic_preempt_en)
        {
            clear_csr(NDS_MSTATUS, FLD_MSTATUS_MIE);
        }
    }
    else /* unhandled Trap */
    {
        except_handler();
    }

    if (g_plic_preempt_en)
    {
        write_csr(NDS_MSTATUS, mstatus);
        write_csr(NDS_MEPC, mepc);
    }
}

