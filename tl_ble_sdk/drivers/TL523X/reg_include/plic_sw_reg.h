/********************************************************************************************************
 * @file    plic_sw_reg.h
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
#ifndef __PLIC_SW_REG_H_
#define __PLIC_SW_REG_H_

#include "soc.h"

/*******************************     plic software interrupt registers: 0x860400   ******************************/
#define PLIC_SW_BASE_ADDR  0x860400
#define reg_irq_sw_pending (*(volatile unsigned long *)(PLIC_SW_BASE_ADDR))
enum
{
    FLD_PLIC_SW_SRC = BIT(0),
};

#endif /* end of __PLIC_SW_REG_H_ */
