/********************************************************************************************************
 * @file    spi_reg.h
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
#ifndef SPI_REG_H
#define SPI_REG_H
#include "soc.h"

/*******************************      spi registers: 0x20      ******************************/

#define reg_spi_data            REG_ADDR8(0x20)
#define reg_spi_ctrl            REG_ADDR8(0x21)
enum{
    FLD_SPI_CS                  = BIT(0),
    FLD_SPI_MASTER_MODE_EN      = BIT(1),
    FLD_SPI_DATA_OUT_DIS        = BIT(2),
    FLD_SPI_RD                  = BIT(3),
    FLD_SPI_ADDR_AUTO_ADD       = BIT(4),
    FLD_SPI_SHARE_MODE          = BIT(5),
    FLD_SPI_BUSY                = BIT(6),
};

#define reg_spi_sp              REG_ADDR8(0x22)
enum{
    FLD_MSPI_CLK =              BIT_RNG(0,6),
    FLD_SPI_ENABLE =            BIT(7),
};

#define reg_spi_inv_clk         REG_ADDR8(0x23) //spi supports four modes
enum {
    FLD_SPI_MODE_WORK_MODE =    BIT_RNG(0,1),
};

#endif
