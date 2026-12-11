/********************************************************************************************************
 * @file    gpio.c
 *
 * @brief   This is the source file for tl523x
 *
 * @author  Driver Group
 * @date    2024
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
#include "bit.h"
#include "compiler.h"
#include "reg_include/register.h"
#include "analog.h"
#include "gpio.h"
/**********************************************************************************************************************
 *                                            local constants                                                       *
 *********************************************************************************************************************/


/**********************************************************************************************************************
 *                                              local macro                                                        *
 *********************************************************************************************************************/
#define GPIO_BIT_POSITION(byte) (byte ? __builtin_ctz(byte) : -1)

/**********************************************************************************************************************
 *                                             local data type                                                     *
 *********************************************************************************************************************/


/**********************************************************************************************************************
 *                                              global variable                                                       *
 *********************************************************************************************************************/

/**********************************************************************************************************************
 *                                              local variable                                                     *
 *********************************************************************************************************************/

/**********************************************************************************************************************
 *                                          local function prototype                                               *
 *********************************************************************************************************************/

/**********************************************************************************************************************
 *                                         global function implementation                                             *
 *********************************************************************************************************************/

/**
 * @brief      This function serves to set the gpio-mux function.
 * @param[in]  pin      - the pin needs to set.
 * @param[in]  function - the function need to set.
 * @return     none.
 */
/**Steps to set GPIO as a multiplexing function is as follows.
 * Step 1: Set GPIO as a multiplexing function.
 * Step 2: Disable GPIO function.
 * NOTE: Failure to follow the above steps may result in risks.
 */
void gpio_set_mux_function(gpio_func_pin_e pin, gpio_func_e function)
{
    reg_gpio_func_mux(pin) = function;
    BM_CLR(reg_gpio_func(pin), pin & 0xff);
}
/**
 * @brief      This function enable the input function of a pin.
 * @param[in]  pin - the pin needs to set the input function.
 * @return     none.
 */
void gpio_input_en(gpio_pin_e pin)
{
    unsigned char   bit = pin & 0xff;
    unsigned short group = pin & 0xf00;
    if(group == GPIO_GROUPC) {
        analog_write_reg8(areg_gpio_pc_ie, analog_read_reg8(areg_gpio_pc_ie)|bit);
    } else {
        BM_SET(reg_gpio_ie(pin), bit);
    }
}

/**
 * @brief      This function set the pin's driving strength.
 * @param[in]  pin - the pin needs to set the driving strength.
 *             Each call to this function can set only one pin.
 * @param[in]  value - the level of driving strength.
 * @note        | DS1(PIN2) | DS0(PIN1) | Drv Strength                                              |
                | --------- | ----------| --------------------------------------------------------- |
                | 0         | 0         | 2.2mA(1.8v), 3.6mA(2.5v), 4.7mA(3.3v);          |
                | 0         | 1         | 4.4mA(1.8v), 7.2mA(2.5v), 9.4mA(3.3v);                     |
                | 1         | 0         | 6.6mA(1.8v), 10.8mA(2.5v), 14.1mA(3.3v);                  |
                | 1         | 1         | 8.8mA(1.8v), 14.4mA(2.5v), 18.8mA(3.3v);                  |
 * @return     none
 */
void gpio_set_data_strength(gpio_pin_e pin, gpio_drv_strength_e value)
{
    unsigned char bit = pin & 0xff;
    unsigned short group = pin & 0xf00;

    if(group == GPIO_GROUPC)
    {
        if(DRV_STRENGTH_4P7MA == value)
        {
            analog_write_reg8(areg_gpio_pc_pin1, analog_read_reg8(areg_gpio_pc_pin1) & (~bit));
            analog_write_reg8(areg_gpio_pc_pin2, analog_read_reg8(areg_gpio_pc_pin2) & (~bit));
        }
        else if(DRV_STRENGTH_9P4MA == value)
        {
            analog_write_reg8(areg_gpio_pc_pin1, analog_read_reg8(areg_gpio_pc_pin1) | bit);
            analog_write_reg8(areg_gpio_pc_pin2, analog_read_reg8(areg_gpio_pc_pin2) & (~bit));
        }
        else if(DRV_STRENGTH_14P1MA == value)
        {

            analog_write_reg8(areg_gpio_pc_pin1, analog_read_reg8(areg_gpio_pc_pin1) & (~bit));
            analog_write_reg8(areg_gpio_pc_pin2, analog_read_reg8(areg_gpio_pc_pin2) | bit);
        }
            else if(DRV_STRENGTH_18P8MA == value)
        {
            analog_write_reg8(areg_gpio_pc_pin1, analog_read_reg8(areg_gpio_pc_pin1) | bit);
            analog_write_reg8(areg_gpio_pc_pin2, analog_read_reg8(areg_gpio_pc_pin2) | bit);
        } 
    }
    else
    {
        if(DRV_STRENGTH_4P7MA == value)
        {
            BM_CLR(reg_gpio_pin1(pin), bit);
            BM_CLR(reg_gpio_pin2(pin), bit);
        }
        else if(DRV_STRENGTH_9P4MA == value)
        {
            BM_SET(reg_gpio_pin1(pin), bit);
            BM_CLR(reg_gpio_pin2(pin), bit);
            
        }
        else if(DRV_STRENGTH_14P1MA == value)
        {
            BM_CLR(reg_gpio_pin1(pin), bit);
            BM_SET(reg_gpio_pin2(pin), bit);
        }
        else if(DRV_STRENGTH_18P8MA == value)
        {
            BM_SET(reg_gpio_pin1(pin), bit);
            BM_SET(reg_gpio_pin2(pin), bit);
        }
    }
}

/**
 * @brief      This function disable the input function of a pin.
 * @param[in]  pin - the pin needs to set the input function.
 * @return     none.
 */
void gpio_input_dis(gpio_pin_e pin)
{
    unsigned char  bit   = pin & 0xff;
    unsigned short group = pin & 0xf00;
    if(group == GPIO_GROUPC) {
        analog_write_reg8(areg_gpio_pc_ie, analog_read_reg8(areg_gpio_pc_ie) & (~bit));
    } else {
        BM_CLR(reg_gpio_ie(pin), bit);
    }
}

/**
 * @brief      This function set the input function of a pin.
 * @param[in]  pin - the pin needs to set the input function
 * @param[in]  value - enable or disable the pin's input function(1: enable,0: disable )
 * @return     none
 */
void gpio_set_input(gpio_pin_e pin, unsigned char value)
{
    if (value) {
        gpio_input_en(pin);
    } else {
        gpio_input_dis(pin);
    }
}

/**
 * @brief      This function servers to set the specified GPIO as high resistor.
 *             To prevent power leakage, you need to call gpio_shutdown(GPIO_ALL) (set all gpio to high resistance, except SWS and MSPI.)
 *             as front as possible in the program, and then initialize the corresponding GPIO according to the actual using situation.
 * @param[in]  pin  - select the specified GPIO, GPIOE group is not included in GPIO_ALL
 * @return     none.
 */
void gpio_shutdown(gpio_pin_e pin)
{
    unsigned short group = pin & 0xf00;
    unsigned char bit = pin & 0xff;
    switch(group){
        case GPIO_GROUPA:
            reg_gpio_pa_out_clear |= bit;
            reg_gpio_pa_oe |= bit;
            reg_gpio_pa_gpio |= (bit&0xf7);
            reg_gpio_pa_ie &= ((~bit)|0x08);
            break;
        case GPIO_GROUPB:
            reg_gpio_pb_out_clear |= bit;
            reg_gpio_pb_oe |= bit;
            reg_gpio_pb_gpio |= bit;
            reg_gpio_pb_ie &= (~bit);
            break;
        case GPIO_GROUPC:
            reg_gpio_pc_out_clear |= bit;
            reg_gpio_pc_oe |= bit;
            reg_gpio_pc_gpio |= bit;
            analog_write_reg8(areg_gpio_pc_ie, analog_read_reg8(areg_gpio_pc_ie) & (~bit));
            break;
        case GPIO_GROUPD:
            reg_gpio_pd_out_clear |= bit;
            reg_gpio_pd_oe |= bit;
            reg_gpio_pd_gpio |= bit;
            reg_gpio_pd_ie &= (~bit);
            break;
        case GPIO_ALL:
        {
            //ie = 0
            reg_gpio_pa_ie = 0x08;            //SWS   501<3>
            reg_gpio_pb_ie = 0x00;
            analog_write_reg8(areg_gpio_pc_ie, 0);
            reg_gpio_pd_ie = 0x00;        
            //output disable
            reg_gpio_pa_oe = 0xff;
            reg_gpio_pb_oe = 0xff;
            reg_gpio_pc_oe = 0xff;
            reg_gpio_pd_oe = 0xff;
        
            //as gpio
            reg_gpio_pa_gpio = 0xf7; //except SWS
            reg_gpio_pb_gpio = 0xff;
            reg_gpio_pc_gpio = 0xff;
            reg_gpio_pd_gpio = 0xff;
            
            //set low level
            reg_gpio_pa_out_clear = 0xff;
            reg_gpio_pb_out_clear = 0xff;
            reg_gpio_pc_out_clear = 0xff;
            reg_gpio_pd_out_clear = 0xff;

            /* PA3(SWS) pullup, others pulldown */
            analog_write_reg8(0x17, 0x6a);
            analog_write_reg8(0x18, 0xaa);
            analog_write_reg8(0x19, 0xaa);
            analog_write_reg8(0x1a, 0xaa);
            analog_write_reg8(0x1b, 0xaa);
            analog_write_reg8(0x1c, 0xaa);
            analog_write_reg8(0x1d, 0xaa);
            analog_write_reg8(0x1e, 0xaa);

            break;
        }
    }
}
/**
 * @brief     This function set a pin's IRQ , here you can choose from 8 interrupts for flexible configuration, each interrupt is independent.
 * @param[in] irq           - there are 8 types of irq to choose.(irq0/irq1/irq2/irq3/irq4/irq5/irq6/irq7)
 * @param[in] pin           - the pin needs to enable its IRQ.
 * @param[in] trigger_type  - gpio interrupt type.
 *                            0: rising edge.
 *                            1: falling edge.
 *                            2: high level.
 *                            3: low level.
 * @return    none.
 */
void gpio_set_irq(gpio_irq_num_e irq, gpio_pin_e pin, gpio_irq_trigger_type_e trigger_type)
{
    /*
     * Incorrect sequence during GPIO interrupt configuration often leads to spurious interrupts. 
     * The configuration must strictly follow the following sequence (jira DRIV-4162):
     * Enable irq first (before setting Polarity)  
     * Set irq config
     * Finally, clear the interrupt status flag 
     */
    gpio_irq_en(pin, irq);
    switch (trigger_type) {
    case INTR_RISING_EDGE:
        BM_CLR(reg_gpio_pol(pin), pin & 0xff);
        BM_CLR(reg_gpio_irq_lvl, BIT(irq));
        break;
    case INTR_FALLING_EDGE:
        BM_SET(reg_gpio_pol(pin), pin & 0xff);
        BM_CLR(reg_gpio_irq_lvl, BIT(irq));
        break;
    case INTR_HIGH_LEVEL:
        BM_CLR(reg_gpio_pol(pin), pin & 0xff);
        BM_SET(reg_gpio_irq_lvl, BIT(irq));
        break;
    case INTR_LOW_LEVEL:
        BM_SET(reg_gpio_pol(pin), pin & 0xff);
        BM_SET(reg_gpio_irq_lvl, BIT(irq));
        break;
    }
    if (irq == GPIO_IRQ0) {
        reg_gpio_irq_ctrl |= FLD_IRQ_EN; //Only GPIO_IRQ0 needs to enable FLD_GPIO_CORE_INTERRUPT_EN.
    }

    gpio_clr_irq_status((gpio_irq_e)BIT(irq)); //must clear cause to unexpected interrupt.

}
/**
 * @brief     This function set a pin's pull-up/down resistor.
 * @param[in] gpio - the pin needs to set its pull-up/down resistor, GPIOE group is not supported
 * @param[in] up_down - the type of the pull-up/down resistor
 * @return    none
 * @note    the following two point need to noticed when using PB0, PB1, PB3, PD4 and PF0 GPIO ports:
 *          1. These pins are not recommend to use as wake-up source;
 *          2. Since these pins are output functions by default, even if they are configured with pull-up/pull-down retention,
 *          when deep/deep Retention is invoked, they can't maintain high/low level and an abnormal level will occur.
 *          Therefore, these pins can't be used in applications where a certain level state needs to be maintained all the time.
 */
void  gpio_set_up_down_res(gpio_pin_e gpio, gpio_pull_type_e up_down)
{
    if ((gpio & 0xF00) == GPIO_GROUPE)  return;
    unsigned char r_val = up_down & 0x03;

    unsigned char base_ana_reg = 0x17 + ((gpio >> 8) << 1) + ( (gpio & 0xf0) ? 1 : 0 );  //group = gpio>>8;
    unsigned char shift_num, mask_not;

    if(gpio & 0x11){
        shift_num = 0;
        mask_not = 0xfc;
    }
    else if(gpio & 0x22){
        shift_num = 2;
        mask_not = 0xf3;
    }
    else if(gpio & 0x44){
        shift_num = 4;
        mask_not = 0xcf;
    }
    else if(gpio & 0x88){
        shift_num = 6;
        mask_not = 0x3f;
    }
    else{
        return;
    }
    analog_write_reg8(base_ana_reg, (analog_read_reg8(base_ana_reg) & mask_not) | (r_val << shift_num));
}

/**
 * @brief     This function performs to probe clock to IO.
 * @param[in] pin - the pin to probe clock, only support PB[0]/PD0/PE[1:0].
 * @param[in] sel_clk - the clock source which you want to probe.
 * @return    none.
 */
void gpio_set_probe_clk_function(gpio_func_pin_e pin, prob_clock_src_e sel_clk)
{
    reg_probe_clk_sel = (reg_probe_clk_sel & 0xe0) | sel_clk; //probe_clk_sel_e
    gpio_set_mux_function(pin, DBG_PROBE_CLK);                //sel probe_clk function
    gpio_function_dis((gpio_pin_e)pin);
}

/**
 * @brief     This function set jtag or sdp function.
 * @param[in] pin
 * @return    none.
 */
void jtag_sdp_set_pin(gpio_pin_e pin)
{
    gpio_input_en(pin);
    reg_gpio_func_mux(pin) = 0;
    gpio_function_dis(pin);
}
/**
 * @brief     This function serves to set jtag(4 wires) pin . Where, PD[4]; PD[5]; PD[6]; PD[7] correspond to TDI; TDO; TMS; TCK functions mux respectively.
 * @param[in] none
 * @return    none.
 * @note      Power-on or hardware reset will detect the level of PB0 (reboot will not detect it), detecting a low level is configured as jtag,
               detecting a high level is configured as sdp.  the level of PB0 can not be configured internally by the software, and can only be input externally.
 */
void jtag_set_pin_en(void)
{
    jtag_sdp_set_pin(GPIO_PD4); //TDI
    gpio_set_up_down_res(GPIO_PD4, GPIO_PIN_PULLDOWN_100K);
    jtag_sdp_set_pin(GPIO_PD5); //TDO
    jtag_sdp_set_pin(GPIO_PD6); //TMS
    gpio_set_up_down_res(GPIO_PD6, GPIO_PIN_PULLUP_20K);
    jtag_sdp_set_pin(GPIO_PD7); //TCK
    gpio_set_up_down_res(GPIO_PD7, GPIO_PIN_PULLUP_20K);
}

/**
 * @brief     This function serves to set sdp(2 wires) pin . where, PD[6]; PD[7] correspond to TMS and TCK functions mux respectively.
 * @param[in] none
 * @return    none.
 * @note      Power-on or hardware reset will detect the level of PB0 (reboot will not detect it), detecting a low level is configured as jtag,
               detecting a high level is configured as sdp.  the level of PB0 can not be configured internally by the software, and can only be input externally.
 */
void sdp_set_pin_en(void)
{
    jtag_sdp_set_pin(GPIO_PD6); //TMS
    gpio_set_up_down_res(GPIO_PD6, GPIO_PIN_PULLUP_20K);
    jtag_sdp_set_pin(GPIO_PD7); //TCK
    gpio_set_up_down_res(GPIO_PD7, GPIO_PIN_PULLUP_20K);
}
#if 0
/**
 * @brief      This function servers to shut down all the GPIO when power on or wakeup from deep sleep.
 * @return     none.
 * @note       This function called by .S file to shutdown all the GPIO input which can decrease the current early.
 *             If this C function is called in the S file, it needs to be called after setting sp.
 *             In order to be compatible with flash_boot_ramcode.link, added a new code segment named flash_code.
 *             If this function compiled to the text segment, then it cannot be found.
 *             If this function compiled to the vectors segment, then it will at the starting address of vectors segment which can not be accepted.
*/
_attribute_flash_code_sec_noinline_ void gpio_shutdown_flashcode_for_asm(void)
{
    //disable input
    reg_gpio_pa_ie = 0x08; //SWS
    reg_gpio_pb_ie &= 0xf0;

    reg_gpio_pd_ie = 0x00;
    reg_gpio_pe_ie = 0x00;

    reg_rst1 |= FLD_RST1_ALGM;
    reg_clk_en1 |= FLD_CLK1_ALGM_EN;

    reg_ana_len     = 1;
    reg_ana_addr    = 0xbd;
    reg_ana_data(0) = 0x00;
    while (!(reg_ana_buf_cnt & FLD_ANA_TX_BUFCNT))
        ;
    reg_ana_ctrl = (FLD_ANA_CYC | FLD_ANA_RW);
    while (reg_ana_ctrl & FLD_ANA_BUSY)
        ;
    reg_ana_ctrl = 0x00;

    reg_ana_len     = 1;
    reg_ana_addr    = 0xbf;
    reg_ana_data(0) = 0x00;
    while (!(reg_ana_buf_cnt & FLD_ANA_TX_BUFCNT))
        ;
    reg_ana_ctrl = (FLD_ANA_CYC | FLD_ANA_RW);
    while (reg_ana_ctrl & FLD_ANA_BUSY)
        ;
    reg_ana_ctrl = 0x00;

    reg_rst1 &= ~(FLD_RST1_ALGM);
    reg_clk_en1 &= ~(FLD_CLK1_ALGM_EN);
}
/**
 * @brief      This function servers to shut down all the GPIO when wakeup from deep retention sleep.
 * @return     none.
 * @note       This function called by .S file to shutdown all the GPIO input which can decrease the current early.
 *             If this C function is called in the S file, it needs to be called after setting sp.
 */
_attribute_ram_code_sec_optimize_o2_ void gpio_shutdown_ramcode_for_asm(void)
{
    //disable input
    reg_gpio_pa_ie = 0x80; //SWS
    reg_gpio_pb_ie &= 0xf0;

    reg_gpio_pd_ie = 0x00;
    reg_gpio_pe_ie = 0x00;

    reg_rst1 |= FLD_RST1_ALGM;
    reg_clk_en1 |= FLD_CLK1_ALGM_EN;

    reg_ana_len     = 1;
    reg_ana_addr    = 0xbd;
    reg_ana_data(0) = 0x00;
    while (!(reg_ana_buf_cnt & FLD_ANA_TX_BUFCNT))
        ;
    reg_ana_ctrl = (FLD_ANA_CYC | FLD_ANA_RW);
    while (reg_ana_ctrl & FLD_ANA_BUSY)
        ;
    reg_ana_ctrl = 0x00;

    reg_ana_len     = 1;
    reg_ana_addr    = 0xbf;
    reg_ana_data(0) = 0x00;
    while (!(reg_ana_buf_cnt & FLD_ANA_TX_BUFCNT))
        ;
    reg_ana_ctrl = (FLD_ANA_CYC | FLD_ANA_RW);
    while (reg_ana_ctrl & FLD_ANA_BUSY)
        ;
    reg_ana_ctrl = 0x00;

    reg_rst1 &= ~(FLD_RST1_ALGM);
    reg_clk_en1 &= ~(FLD_CLK1_ALGM_EN);
}
#endif
