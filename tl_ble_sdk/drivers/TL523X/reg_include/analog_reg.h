/********************************************************************************************************
 * @file    analog_reg.h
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
#ifndef ANALOG_REG_H
#define ANALOG_REG_H
#include "soc.h"

/*******************************      analog control registers: 0xb8      ******************************/

#define reg_ana_ctrl32          REG_ADDR32(0xb8)
#define reg_ana_addr_data       REG_ADDR16(0xb8)
#define reg_ana_addr            REG_ADDR8(0xb8)
#define reg_ana_data            REG_ADDR8(0xb9)
#define reg_ana_ctrl            REG_ADDR8(0xba)

enum{
    FLD_ANA_BUSY  =             BIT(0),
    FLD_ANA_RSV =               BIT(4),
    FLD_ANA_RW  =               BIT(5),
    FLD_ANA_START  =            BIT(6),
    FLD_ANA_CYC  =              BIT(7),
};

#endif
