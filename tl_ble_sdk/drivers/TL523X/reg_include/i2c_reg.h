/********************************************************************************************************
 * @file    i2c_reg.h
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
#ifndef I2C_REG_H_
#define I2C_REG_H_
#include "soc.h"
/*******************************      i2c registers: 0x00      ******************************/
#define reg_i2c_set             REG_ADDR32(0x00)
#define reg_i2c_speed           REG_ADDR8(0x00)
#define reg_i2c_id              REG_ADDR8(0x01)
enum{
    FLD_I2C_WRITE_READ_BIT  =  BIT(0),
    FLD_I2C_ID              =  BIT_RNG(1,7),
};

#define reg_i2c_status          REG_ADDR8(0x02)
enum{
    FLD_I2C_CMD_BUSY        =     BIT(0),
    FLD_I2C_BUS_BUSY        =     BIT(1),
    FLD_I2C_ACK_IN          =     BIT(2),       //mst_ack_in
};

#define reg_i2c_mode            REG_ADDR8(0x03)
enum{
    FLD_I2C_ADDR_AUTO_ADD       =   BIT(0),
    FLD_I2C_MASTER_EN           =   BIT(1),      // 1: master, 0: slave
    FLD_I2C_SLAVE_MAPPING       =   BIT(2),      // write i2c data to predefined memory address which set by other register
    FLD_I2C_HOLD_MASTER         =   BIT(3),
};

#define reg_i2c_adr_dat         REG_ADDR16(0x04)
#define reg_i2c_dat_ctrl        REG_ADDR32(0x04)
#define reg_i2c_di_ctrl         REG_ADDR16(0x06)
#define reg_i2c_adr             REG_ADDR8(0x04)
#define reg_i2c_do              REG_ADDR8(0x05)
#define reg_i2c_di              REG_ADDR8(0x06)
#define reg_i2c_ctrl            REG_ADDR8(0x07)
enum{
    FLD_I2C_CMD_ID          =       BIT(0),
    FLD_I2C_CMD_ADDR        =       BIT(1),
    FLD_I2C_CMD_DO          =       BIT(2),
    FLD_I2C_CMD_DI          =       BIT(3),
    FLD_I2C_CMD_START       =       BIT(4),
    FLD_I2C_CMD_STOP        =       BIT(5),
    FLD_I2C_CMD_READ_ID     =       BIT(6),
    FLD_I2C_CMD_ACK         =       BIT(7),
};
/*******************************  i2c address map registers: 0xe0      ******************************/
#define reg_i2c_map_hadr             REG_ADDR8(0xe0)

#define reg_i2c_slave_map_addrl      REG_ADDR8(0xe1)
#define reg_i2c_slave_map_addrm      REG_ADDR8(0xe2)
#define reg_i2c_slave_map_addrh      REG_ADDR8(0xe3)

#define reg_i2c_slave_irq_status     REG_ADDR8(0xe4)
#define reg_spi_slave_irq_status     REG_ADDR8(0xe4)
#define reg_i2c_map_host_status      REG_ADDR8(0xe4)
enum{
    FLD_HOST_CMD_IRQ  =     BIT(0),  FLD_SLAVE_SPI_IRQ = FLD_HOST_CMD_IRQ,  //both host write & read trigger this status
    FLD_HOST_READ_IRQ =     BIT(1),                                        //only host read trigger this status
};

#define reg_i2c_map_read0            REG_ADDR8(0xe5)
#define reg_i2c_map_read1            REG_ADDR8(0xe6)
#define reg_i2c_map_read2            REG_ADDR8(0xe7)

#endif
