/********************************************************************************************************
 * @file    spi.c
 *
 * @brief   This is the source file for TL523X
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
#include "spi.h"
#include "reg_include/register.h"
#include "gpio.h"

/**
 * @brief      This function selects  pin for spi master or slave mode.
 * @param[in]  pin  - the selected pin.
 * @return     none
 */
void spi_set_pin_mux(gpio_func_pin_e pin,gpio_func_e function)
{
   if (pin != GPIO_NONE_PIN)
   {
        gpio_input_en((gpio_pin_e)pin);
        gpio_set_mux_function(pin, function);
   }
}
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
void spi_set_pin(spi_pin_config_t *spi_pin_config)
{
    spi_set_pin_mux(spi_pin_config->spi_clk_pin,SPI_CK_IO);
    spi_set_pin_mux(spi_pin_config->spi_csn_pin,SPI_CN_IO);
    spi_set_pin_mux(spi_pin_config->spi_mosi_io0_pin,SPI_MOSI_IO);
    spi_set_pin_mux(spi_pin_config->spi_miso_io1_pin,SPI_MISO_IO);
}

/**
 * @brief     This function selects a GPIO pin as CS of SPI function.
 * @param[in] CSPin - the selected CS pin
 * @return    none
 */
void spi_masterCSpin_select(gpio_pin_e CSPin)
{
    gpio_function_en(CSPin);
    gpio_input_dis(CSPin);
    gpio_output_en(CSPin);
    gpio_set_high_level(CSPin);          // output high level in idle state

}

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
void spi_master_init(spi_sel_e spi_sel, unsigned char DivClock, spi_mode_type_e Mode)
{
    reset_spi_module();
    clken_spi_module();
    (void)spi_sel;
    reg_spi_sp = 0;                         // clear register(0x0a) value
    reg_spi_sp |= DivClock;                 // 0x0a: bit0~bit6 set spi clock; spi clock=system clock/((DivClock+1)*2)
    reg_spi_sp |= FLD_SPI_ENABLE;           // 0x0a: bit7 enables spi function mode
    reg_spi_ctrl |= FLD_SPI_MASTER_MODE_EN; // 0x09: bit1 enables master mode
    reg_spi_inv_clk = ((reg_spi_inv_clk & (~FLD_SPI_MODE_WORK_MODE)) | Mode); // select SPI mode, support four modes
}

/**
 * @brief       This function servers to set normal mode.
 * @param[in]   spi_sel     - the spi module.
 * @return      none
 */
void spi_set_normal_mode(spi_sel_e spi_sel)
{
    spi_3line_mode_dis(spi_sel);
}

/**
 * @brief       This function servers to set 3line mode.
 * @param[in]   spi_sel     - the spi module.
 * @return      none
 */
void spi_set_3line_mode(spi_sel_e spi_sel)
{
    spi_3line_mode_en(spi_sel);
}

/**
 * @brief       This function serves to normal write data in normal.
 * @param[in]   spi_sel - the spi module.
 * @param[in]   data    - the pointer to the data for write.
 * @param[in]   len     - write length.
 * @return      none
 */
void spi_master_write(spi_sel_e spi_sel, unsigned char *data, unsigned int len)
{
    (void)spi_sel;
    unsigned int i = 0;

    reg_spi_ctrl &=~(FLD_SPI_CS);           // Hardware CS level is low
    reg_spi_ctrl &= ~FLD_SPI_DATA_OUT_DIS;  // 0x09-bit2 enables spi data output
    reg_spi_ctrl &= ~FLD_SPI_RD;            // enable write, 0x09-bit3 : 0 for read, 1 for write

    /* write Data */
    for (i = 0; i < len; i++) {
        reg_spi_data = data[i];
        while(reg_spi_ctrl & FLD_SPI_BUSY); // wait writing finished
    }
    reg_spi_ctrl |=FLD_SPI_CS;              // Hardware CS level is high
}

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
void spi_master_write_read(spi_sel_e spi_sel, unsigned char *wr_data, unsigned int wr_len, unsigned char *rd_data, unsigned int rd_len)
{
    (void)spi_sel;
    unsigned int i = 0;
    unsigned char temp = 0;

    reg_spi_ctrl &=~(FLD_SPI_CS);           // Hardware CS level is low
    reg_spi_ctrl &= ~FLD_SPI_DATA_OUT_DIS;  // 0x09-bit2 enables spi data output

    /* write Data */
    for (i = 0; i < wr_len; i++) {
        reg_spi_data = wr_data[i];
        while(reg_spi_ctrl & FLD_SPI_BUSY); // wait writing finished
    }

    reg_spi_ctrl |= FLD_SPI_DATA_OUT_DIS;

    /* when the read_bit was set 1,you can read 0x800008 to take eight clock cycle */
    reg_spi_ctrl |= FLD_SPI_RD;             // enable read, 0x09-bit3 : 0 for read,1 for write
    temp = reg_spi_data;                    // first byte isn't useful data, only take 8 clock cycle
    (void)temp;                             // avoid compiler warning 
    while(reg_spi_ctrl & FLD_SPI_BUSY);     // wait reading finished

    /* read data */
    for (i = 0; i < rd_len; i++) {
        if(i == (rd_len-1))
        {
           reg_spi_ctrl &= ~FLD_SPI_RD;     // when last byte,disable RD function.
        }
        rd_data[i] = reg_spi_data;             // take 8 clock cycles
        while(reg_spi_ctrl & FLD_SPI_BUSY); // wait reading finished
    }
    reg_spi_ctrl |=FLD_SPI_CS;          // Hardware CS level is high
}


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
void spi_slave_init(spi_sel_e spi_sel, unsigned char DivClock, spi_mode_type_e Mode)
{
    reset_spi_module();
    clken_spi_module();
    (void)spi_sel;
    reg_spi_sp = 0;                            // clear register(0x0a) value
    reg_spi_sp |= DivClock;                    // 0x22:bit[0]~bit[6] set spi clock; spi clock=system clock/((DivClock+1)*2)
    reg_spi_sp |= FLD_SPI_ENABLE;              // 0x22:bit[7] enables spi function mode
    reg_spi_ctrl &= (~FLD_SPI_MASTER_MODE_EN); // disable master mode
    reg_spi_inv_clk = ((reg_spi_inv_clk & (~FLD_SPI_MODE_WORK_MODE)) | Mode); // select SPI mode, support four modes
}

/**
 * @brief       This function use to set the share mode of SPI.
 * @param[in]   none
 * @return      none
 */
void spi_set_share_mode_en(void)
{
    reg_spi_ctrl |= FLD_SPI_SHARE_MODE; // 0x21:bit[5] enable share mode
}
