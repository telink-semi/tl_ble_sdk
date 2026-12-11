/********************************************************************************************************
 * @file    plic_reg.h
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
#ifndef INTERRUPT_REG_H
#define INTERRUPT_REG_H
#include "soc.h"

/*******************************     interrupt registers:  plic base 0x860000   ******************************/
#define PLIC_BASE_ADDR          0x860000
#define reg_irq_src_priority(i) (*(volatile unsigned long *)(PLIC_BASE_ADDR + ((i) << 2)))
#define reg_irq_pending(i)      (*(volatile unsigned long *)(PLIC_BASE_ADDR + 0x100 + ((i) / 32) * 4))
#define reg_irq_src0            (*(volatile unsigned long *)(PLIC_BASE_ADDR + 0x110))
#define reg_irq_src1            (*(volatile unsigned long *)(PLIC_BASE_ADDR + 0x114))
#define reg_irq_src(i)          (*(volatile unsigned long *)(PLIC_BASE_ADDR + 0x110 + ((i) / 32) * 4))
#define reg_irq_threshold       (*(volatile unsigned long *)(PLIC_BASE_ADDR + 0x120))
#define reg_irq_done            (*(volatile unsigned long *)(PLIC_BASE_ADDR + 0x130))

#endif
