/********************************************************************************************************
 * @file    spi.h
 *
 * @brief   This is the header file for TL523X
 *
 * @author  Driver Group
 * @date    2024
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
#pragma once
#ifndef SPI_H
#define SPI_H

#include "bit.h"
#include "gpio.h"
#include "compiler.h"
/**
 *  @brief  Define SPI module.
 */
typedef enum
{
    GSPI_MODULE = 1, /* Note:  Currently spi has only one gspi module.
                               The spi_sel_e parameter is retained for compatibility
                               with other spi sdk's that have two ways of spi*/
} spi_sel_e;
/**
 *  @brief  Define the mode for SPI interface
 */
typedef enum {
    SPI_MODE0 = 0,
    SPI_MODE2,
    SPI_MODE1,
    SPI_MODE3,
} spi_mode_type_e;

/**
 *  @brief  Define the clk for SPI interface(system clock = 24M)
 */
typedef enum {
    SPI_CLK_200K = 0x3b,
    SPI_CLK_250K = 0x2f,
    SPI_CLK_500K = 0x17,
    SPI_CLK_1M   = 0x0b,
    SPI_CLK_2M   = 0x05,
    SPI_CLK_4M   = 0x02,
} SPI_24M_ClkTypeDef;

/**
 * @brief  Define the SPI pin definition structure.
 */
typedef struct spi_pin_config_t
{
    gpio_func_pin_e      spi_clk_pin;
    gpio_func_pin_e      spi_csn_pin;
    gpio_func_pin_e      spi_mosi_io0_pin;
    gpio_func_pin_e      spi_miso_io1_pin;
}spi_pin_config_t;

/**
 * @brief This function reset SPI module.
 * @param[in] none
 * @return none
 */
static inline void reset_spi_module(void)
{
    reg_rst0 &= (~FLD_RST0_SPI);
    reg_rst0 |= FLD_RST0_SPI;
}

static inline void clken_spi_module(void)
{
    reg_clk_en0 &= (~FLD_CLK0_SPI_EN);
    reg_clk_en0 |= FLD_CLK0_SPI_EN;
}
/**
 * @brief      This function selects  pin for spi master or slave mode.
 * @param[in]  pin  - the selected pin.
 * @return     none
 */
void spi_set_pin_mux(gpio_func_pin_e pin,gpio_func_e function);

/**
 * @brief       This function servers configures spi pin.
 * @param[in]   config - the pointer of pin config struct.
 * @return      none
 * @attention   The connections for pin are as follows
 *               master       slave
 *               csn     <->   csn
 *               clk     <->   clk
 *               mosi    <->   miso
 *               miso    <->   mosi
 */
void spi_set_pin(spi_pin_config_t *spi_pin_config);

/**
 * @brief     This function selects a GPIO pin as CS of SPI function.
 * @param[in] CSPin - the selected CS pin
 * @return    none
 */
void spi_masterCSpin_select(gpio_pin_e CSPin);

/**
 * @brief     This function configures the clock and working mode for SPI interface
 * @param[in] spi_sel - the spi module.
 * @param[in] DivClock - the division factor for SPI module
 *            SPI clock = System clock / ((DivClock+1)*2)
 * @param[in] Mode - the selected working mode of SPI module
 *            Telink spi supports four standard working modes
 *            register  0x0b set working mode
 *            bit0:CPOL-Clock Polarity  ; bit1:CPHA-Clock Phase
 *            MODE0: CPOL = 0 , CPHA =0;
 *            MODE1: CPOL = 0 , CPHA =1;
 *            MODE2: CPOL = 1 , CPHA =0;
 *            MODE3: CPOL = 1 , CPHA =1;
 * @return    none
 */
void spi_master_init(spi_sel_e spi_sel,unsigned char DivClock, spi_mode_type_e Mode);

/**
 * @brief     This function configures the clock and working mode for SPI interface
 * @param[in] spi_sel - the spi module.
 * @param[in] DivClock - the division factor for SPI module
 *            SPI clock = System clock / ((DivClock+1)*2)
 * @param[in] Mode - the selected working mode of SPI module (slave mode)
 * @return    none
 */
void spi_slave_init(spi_sel_e spi_sel, unsigned char DivClock, spi_mode_type_e Mode);

/**
 * @brief       This function use to set the share mode of SPI.
 * @param[in]   none
 * @return      none
 */
void spi_set_share_mode_en(void);
/**
 * @brief       This function servers to enable hspi 3line mode.
 * @param[in]   spi_sel - the spi module.
 * @return      none
 */
static inline void spi_3line_mode_en(spi_sel_e spi_sel)
{
    (void)spi_sel;
    reg_spi_ctrl |= FLD_SPI_SHARE_MODE; // 0x21:bit[5] enable share mode
}

/**
 * @brief       This function servers to disable hspi 3line mode..
 * @param[in]   spi_sel     - the spi module.
 * @return      none
 */
static inline void spi_3line_mode_dis(spi_sel_e spi_sel)
{
    (void)spi_sel;
    reg_spi_ctrl &= ~FLD_SPI_SHARE_MODE; // 0x21:bit[5] disable share mode
}

/**
 * @brief       This function servers to set normal mode.
 * @param[in]   spi_sel     - the spi module.
 * @return      none
 */
void spi_set_normal_mode(spi_sel_e spi_sel);

/**
 * @brief       This function servers to set 3line mode.
 * @param[in]   spi_sel     - the spi module.
 * @return      none
 */
void spi_set_3line_mode(spi_sel_e spi_sel);

/**
 * @brief       This function serves to normal write data in normal.
 * @param[in]   spi_sel - the spi module.
 * @param[in]   data    - the pointer to the data for write.
 * @param[in]   len     - write length.
 * @return      none
 */
void spi_master_write(spi_sel_e spi_sel, unsigned char *data, unsigned int len);

/**
 * @brief       This function serves to normal write and read data.
 * This interface cannot be used for full duplex.
 * rd_len shouldn't set to 0. Must write first, then read.
 * @param[in]   spi_sel - the spi module.
 * @param[in]   wr_data - the pointer to the data for write.
 * @param[in]   wr_len  - write length.
 * @param[in]   rd_data - the pointer to the data for read.
 * @param[in]   rd_len  - read length.
 * @return      none
 */
void spi_master_write_read(spi_sel_e spi_sel, unsigned char *wr_data, unsigned int wr_len, unsigned char *rd_data, unsigned int rd_len);
#endif
