/********************************************************************************************************
 * @file    analog.c
 *
 * @brief   This is the source file for tl523x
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
#include "analog.h"

#include "compiler.h"
#include "reg_include/register.h"
#include "lib/include/sys.h"
#include "lib/include/core.h"
#include "lib/include/plic.h"
/**
 * @brief      This function serves to wait for analog register ready.
 * @param[in]  none.
 * @return     none.
 */
static _always_inline void analog_wait(void)
{
    while(reg_ana_ctrl & FLD_ANA_BUSY){}
}

/**
 * @brief      This function serves to analog register read.
 * @param[in]  addr - address need to be read.
 * @return     the result of read.
 */
_attribute_ram_code_sec_noinline_ unsigned char analog_read_reg8(unsigned int addr)
{
    unsigned int r = core_interrupt_disable();

    reg_ana_addr = addr;
    reg_ana_ctrl = (FLD_ANA_START);
    analog_wait();
    unsigned char data = reg_ana_data;
    reg_ana_ctrl = 0;
     core_restore_interrupt(r);
    return data;
}

/**
 * @brief      This function serves to analog register write.
 * @param[in]  addr - address need to be write.
 * @param[in]  v - the value need to be write.
 * @return     none.
 */
_attribute_ram_code_sec_noinline_ void analog_write_reg8(unsigned int addr, unsigned char v)
{
    unsigned int r = core_interrupt_disable();

    reg_ana_addr = addr;
    reg_ana_data = v;
    reg_ana_ctrl = (FLD_ANA_START | FLD_ANA_RW);
    analog_wait();
    reg_ana_ctrl = 0;
     core_restore_interrupt(r);
}

/**
 * @brief      This function serves to analog register read by halfword.
 * @param[in]  addr - address need to be read.
 * @return     the result of read.
 */
_attribute_ram_code_sec_noinline_ unsigned short analog_read_reg16(unsigned int addr)
{
    unsigned char data_l = analog_read_reg8(addr);
    unsigned short data_h = analog_read_reg8(addr + 1);

    return ((data_h << 8) | data_l);
}

/**
 * @brief      This function serves to analog register write by halfword.
 * @param[in]  addr - address need to be write.
 * @param[in]  data - the value need to be write.
 * @return     none.
 */
_attribute_ram_code_sec_noinline_ void analog_write_reg16(unsigned int addr, unsigned short data)
{
    analog_write_reg8(addr, (data & 0xff));
    analog_write_reg8(addr + 1, ((data >> 8) & 0xff));
}

/**
 * @brief      This function serves to analog register read by word.
 * @param[in]  addr - address need to be read.
 * @return     the result of read.
 */
_attribute_ram_code_sec_noinline_ unsigned int analog_read_reg32(unsigned int addr)
{
    unsigned int data = 0;
    unsigned char *p_d = (unsigned char *)&data;

    for(int i = 0; i < 4; i++, p_d++)
    {
        *p_d = analog_read_reg8(addr + i);
    }

    return data;
}

/**
 * @brief      This function serves to analog register write by word.
 * @param[in]  addr - address need to be write.
 * @param[in]  data - the value need to be write.
 * @return     none.
 */
_attribute_ram_code_sec_noinline_ void analog_write_reg32(unsigned int addr, unsigned int data)
{
    unsigned int temp = data;
    unsigned char *p_d = (unsigned char *)&temp;

    for(int i = 0; i < 4; i++, p_d++)
    {
        analog_write_reg8(addr + i, *p_d);
    }
}
