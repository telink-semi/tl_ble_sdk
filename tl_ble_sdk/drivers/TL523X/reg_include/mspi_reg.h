/********************************************************************************************************
 * @file    mspi_reg.h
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
#ifndef MSPI_REG_H
#define MSPI_REG_H
#include "soc.h"

/*******************************      mspi registers: 0x0c      ******************************/

#define reg_mspi_data       REG_ADDR8(0x0c)
#define reg_mspi_ctrl       REG_ADDR8(0x0d)

enum{
    FLD_MSPI_CS     =       BIT(0),
    FLD_MSPI_SDO    =       BIT(1),
    FLD_MSPI_CONT   =       BIT(2),
    FLD_MSPI_RD     =       BIT(3),
    FLD_MSPI_BUSY   =       BIT(4),
};

#define reg_mspi_mode           REG_ADDR8(0x0f)
enum
{
    FLD_MSPI_DUAL_DATA_MODE_EN  = BIT(0),
    FLD_MSPI_DUAL_ADDR_MODE_EN  = BIT(1),
    FLD_MSPI_CLK_DIV            = BIT_RNG(2,7),
};
#endif
