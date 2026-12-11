/********************************************************************************************************
 * @file    gpio_reg.h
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
#ifndef GPIO_REG_H
#define GPIO_REG_H
#include "soc.h"

/*******************************      gpio registers: 0x500      ******************************/
#define GPIO_BASE_ADDR          0x500
#define reg_gpio_pa_in          REG_ADDR8(GPIO_BASE_ADDR)
#define reg_gpio_pa_ie          REG_ADDR8(GPIO_BASE_ADDR+0x01)
#define reg_gpio_pa_oe          REG_ADDR8(GPIO_BASE_ADDR+0x02)
#define reg_gpio_pa_pol         REG_ADDR8(GPIO_BASE_ADDR+0x03)
#define reg_gpio_pa_pin1         REG_ADDR8(GPIO_BASE_ADDR+0x04) //pin0
#define reg_gpio_pa_pin2         REG_ADDR8(GPIO_BASE_ADDR+0x05) //pin1
#define reg_gpio_pa_gpio        REG_ADDR8(GPIO_BASE_ADDR+0x06)
#define reg_gpio_pa_toggle      REG_ADDR8(GPIO_BASE_ADDR+0x07)
#define reg_gpio_pa_out_set     REG_ADDR8(GPIO_BASE_ADDR+0x08)
#define reg_gpio_pa_out_clear   REG_ADDR8(GPIO_BASE_ADDR+0x09)

#define reg_gpio_pb_in          REG_ADDR8(GPIO_BASE_ADDR+0x10)
#define reg_gpio_pb_ie          REG_ADDR8(GPIO_BASE_ADDR+0x11)
#define reg_gpio_pb_oe          REG_ADDR8(GPIO_BASE_ADDR+0x12)
#define reg_gpio_pb_pol         REG_ADDR8(GPIO_BASE_ADDR+0x13)
#define reg_gpio_pb_pin1        REG_ADDR8(GPIO_BASE_ADDR+0x14)
#define reg_gpio_pb_pin2        REG_ADDR8(GPIO_BASE_ADDR+0x15)
#define reg_gpio_pb_gpio        REG_ADDR8(GPIO_BASE_ADDR+0x16)
#define reg_gpio_pb_toggle      REG_ADDR8(GPIO_BASE_ADDR+0x17)
#define reg_gpio_pb_out_set     REG_ADDR8(GPIO_BASE_ADDR+0x18)
#define reg_gpio_pb_out_clear   REG_ADDR8(GPIO_BASE_ADDR+0x19)

#define reg_gpio_pc_in          REG_ADDR8(GPIO_BASE_ADDR+0x20)
#define areg_gpio_pc_ie         0xa4
#define reg_gpio_pc_oe          REG_ADDR8(GPIO_BASE_ADDR+0x22)
#define reg_gpio_pc_pol         REG_ADDR8(GPIO_BASE_ADDR+0x23)
#define areg_gpio_pc_pin1        0xa6
#define areg_gpio_pc_pin2        0xa7
#define reg_gpio_pc_gpio        REG_ADDR8(GPIO_BASE_ADDR+0x26)
#define reg_gpio_pc_toggle      REG_ADDR8(GPIO_BASE_ADDR+0x27)
#define reg_gpio_pc_out_set     REG_ADDR8(GPIO_BASE_ADDR+0x28)
#define reg_gpio_pc_out_clear   REG_ADDR8(GPIO_BASE_ADDR+0x29)

#define reg_gpio_pd_in          REG_ADDR8(GPIO_BASE_ADDR+0x30)
#define reg_gpio_pd_ie          REG_ADDR8(GPIO_BASE_ADDR+0x31)
#define reg_gpio_pd_oe          REG_ADDR8(GPIO_BASE_ADDR+0x32)
#define reg_gpio_pd_pol         REG_ADDR8(GPIO_BASE_ADDR+0x33)
#define reg_gpio_pd_pin1         REG_ADDR8(GPIO_BASE_ADDR+0x34)
#define reg_gpio_pd_pin2         REG_ADDR8(GPIO_BASE_ADDR+0x35)
#define reg_gpio_pd_gpio        REG_ADDR8(GPIO_BASE_ADDR+0x36)
#define reg_gpio_pd_toggle      REG_ADDR8(GPIO_BASE_ADDR+0x37)
#define reg_gpio_pd_out_set     REG_ADDR8(GPIO_BASE_ADDR+0x38)
#define reg_gpio_pd_out_clear   REG_ADDR8(GPIO_BASE_ADDR+0x39)

#define reg_gpio_pe_in          REG_ADDR8(GPIO_BASE_ADDR+0x40)
#define reg_gpio_pe_ie          REG_ADDR8(GPIO_BASE_ADDR+0x41)
#define reg_gpio_pe_oe          REG_ADDR8(GPIO_BASE_ADDR+0x42)
#define reg_gpio_pe_pol         REG_ADDR8(GPIO_BASE_ADDR+0x43)
#define reg_gpio_pe_pin1         REG_ADDR8(GPIO_BASE_ADDR+0x44)
#define reg_gpio_pe_pin2         REG_ADDR8(GPIO_BASE_ADDR+0x45)
#define reg_gpio_pe_gpio        REG_ADDR8(GPIO_BASE_ADDR+0x46)
#define reg_gpio_pe_toggle      REG_ADDR8(GPIO_BASE_ADDR+0x47)
#define reg_gpio_pe_out_set     REG_ADDR8(GPIO_BASE_ADDR+0x48)
#define reg_gpio_pe_out_clear   REG_ADDR8(GPIO_BASE_ADDR+0x49)

#define reg_gpio_pa_setting1    REG_ADDR32(GPIO_BASE_ADDR)
#define reg_gpio_pa_setting2    REG_ADDR32(GPIO_BASE_ADDR+0x04)
#define reg_gpio_pb_setting1    REG_ADDR32(GPIO_BASE_ADDR+0x10)
#define reg_gpio_pb_setting2    REG_ADDR32(GPIO_BASE_ADDR+0x14)
#define reg_gpio_pc_setting1    REG_ADDR32(GPIO_BASE_ADDR+0x20)
#define reg_gpio_pc_setting2    REG_ADDR32(GPIO_BASE_ADDR+0x24)
#define reg_gpio_pd_setting1    REG_ADDR32(GPIO_BASE_ADDR+0x30)
#define reg_gpio_pd_setting2    REG_ADDR32(GPIO_BASE_ADDR+0x34)
#define reg_gpio_pe_setting1    REG_ADDR32(GPIO_BASE_ADDR+0x40)
#define reg_gpio_pe_setting2    REG_ADDR32(GPIO_BASE_ADDR+0x44)

#define reg_gpio_in(i)              REG_ADDR8(GPIO_BASE_ADDR+((i>>8)<<4))
#define reg_gpio_ie(i)              REG_ADDR8(GPIO_BASE_ADDR+0x01+((i>>8)<<4))
#define reg_gpio_oe(i)              REG_ADDR8(GPIO_BASE_ADDR+0x02+((i>>8)<<4))
#define reg_gpio_pol(i)             REG_ADDR8(GPIO_BASE_ADDR+0x03+((i>>8)<<4))
#define reg_gpio_pin1(i)             REG_ADDR8(GPIO_BASE_ADDR+0x04+((i>>8)<<4))
#define reg_gpio_pin2(i)             REG_ADDR8(GPIO_BASE_ADDR+0x05+((i>>8)<<4))
#define reg_gpio_func(i)            REG_ADDR8(GPIO_BASE_ADDR+0x06+((i>>8)<<4))
#define reg_gpio_out_toggle(i)      REG_ADDR8(GPIO_BASE_ADDR+0x07+(((i)>>8)<<4))
#define reg_gpio_out_set_clear(i)   REG_ADDR16(GPIO_BASE_ADDR+0x08+(((i)>>8)<<4))
#define reg_gpio_out_set(i)         REG_ADDR8(GPIO_BASE_ADDR+0x08+(((i)>>8)<<4))
#define reg_gpio_out_clear(i)       REG_ADDR8(GPIO_BASE_ADDR+0x09+(((i)>>8)<<4))


#define reg_gpio_func_mux(i)        REG_ADDR8(GPIO_BASE_ADDR + 0x60 + ((i >> 8) << 3) + BIT_LOW_BIT(i))

#define reg_gpio_irq_ctrl                REG_ADDR8(0x590)
enum{
    FLD_WIFI_IO_SEL = BIT(0),
    FLD_WKUP_EN = BIT(1),
    FLD_IRQ_EN = BIT(2),
    FLD_DBG_IN = BIT(3),
    FLD_DBG_SEL = BIT(4),
    FLD_BB_DBG_SEL = BIT(5),
};
#define reg_gpio_irq_pad_mask     REG_ADDR8(0x591)
#define reg_gpio_irq_lvl          REG_ADDR8(0x592)
#define reg_gpio_irq_status       REG_ADDR8(0x593)

#define reg_gpio_irq_en(i, j)     REG_ADDR8((GPIO_BASE_ADDR + 0x94 + (j)) + ((i >> 8) << 3))
#define reg_gpio_irq0_en(i)       REG_ADDR8(GPIO_BASE_ADDR + 0x94 + ((i >> 8) << 3))
#define reg_gpio_irq1_en(i)       REG_ADDR8(GPIO_BASE_ADDR + 0x95 + ((i >> 8) << 3))
#define reg_gpio_irq2_en(i)       REG_ADDR8(GPIO_BASE_ADDR + 0x96 + ((i >> 8) << 3))
#define reg_gpio_irq3_en(i)       REG_ADDR8(GPIO_BASE_ADDR + 0x97 + ((i >> 8) << 3))
#define reg_gpio_irq4_en(i)       REG_ADDR8(GPIO_BASE_ADDR + 0x98 + ((i >> 8) << 3))
#define reg_gpio_irq5_en(i)       REG_ADDR8(GPIO_BASE_ADDR + 0x99 + ((i >> 8) << 3))
#define reg_gpio_irq6_en(i)       REG_ADDR8(GPIO_BASE_ADDR + 0x9a + ((i >> 8) << 3))
#define reg_gpio_irq7_en(i)       REG_ADDR8(GPIO_BASE_ADDR + 0x9b + ((i >> 8) << 3))
#endif
