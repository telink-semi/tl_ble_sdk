/********************************************************************************************************
 * @file    gpio.h
 *
 * @brief   This is the header file for tl523x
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
#pragma once

#include "reg_include/register.h"
#include "analog.h"
#include "types.h"

/**
 *  @brief  Define GPIO group types
 */
typedef enum
{
    GPIO_GROUP_A = 0,
    GPIO_GROUP_B = 1,
    GPIO_GROUP_C = 2,
    GPIO_GROUP_D = 3,
    GPIO_GROUP_E = 4,
} gpio_group_e;

/**
 *  @brief  Define GPIO types.
 *  @note   the following two point need to noticed when using PB0, PB1, PB3, PD4 and PF0 GPIO ports:
 *          1. These pins are not recommend to use as wake-up source;
 *          2. Since these pins are output functions by default, even if they are configured with pull-up/pull-down retention,
 *          when deep/deep Retention is invoked, they can't maintain high/low level and an abnormal level will occur.
 *          Therefore, these pins can't be used in applications where a certain level state needs to be maintained all the time.
 */
typedef enum
{
    GPIO_GROUPA = 0x000,
    GPIO_GROUPB = 0x100,
    GPIO_GROUPC = 0x200,
    GPIO_GROUPD = 0x300,
    GPIO_GROUPE = 0x400,

    GPIO_PA0 = GPIO_GROUPA | BIT(0),
    GPIO_PA1 = GPIO_GROUPA | BIT(1),
    GPIO_PA2 = GPIO_GROUPA | BIT(2),
    GPIO_PA3 = GPIO_GROUPA | BIT(3),
    GPIO_SWS = GPIO_PA3,            //only support  SWS
    GPIO_PA4 = GPIO_GROUPA | BIT(4),
    GPIO_PA5 = GPIO_GROUPA | BIT(5),
    GPIO_DM   = GPIO_PA5,
    GPIO_PA6 = GPIO_GROUPA | BIT(6),
    GPIO_DP   = GPIO_PA6,
    GPIO_PA7 = GPIO_GROUPA | BIT(7),
    GPIOA_ALL = GPIO_GROUPA | 0x00ff,

    GPIO_PB0 = GPIO_GROUPB | BIT(0),
    GPIO_PB1 = GPIO_GROUPB | BIT(1),//only support SPI_CLK/KEY_SCAN
    GPIO_PB2 = GPIO_GROUPB | BIT(2),
    GPIO_PB3 = GPIO_GROUPB | BIT(3),//only support UART2_RTX_IO/KEY_SCAN
    GPIO_PB4 = GPIO_GROUPB | BIT(4),
    GPIO_PB5 = GPIO_GROUPB | BIT(5),
    GPIO_PB6 = GPIO_GROUPB | BIT(6),
    GPIO_PB7 = GPIO_GROUPB | BIT(7),
    GPIOB_ALL = GPIO_GROUPB | 0x00ff,

    GPIO_PC0 = GPIO_GROUPC | BIT(0),
    GPIO_PC1 = GPIO_GROUPC | BIT(1),
    GPIO_PC2 = GPIO_GROUPC | BIT(2),
    GPIO_PC3 = GPIO_GROUPC | BIT(3),
    GPIO_PC4 = GPIO_GROUPC | BIT(4),
    GPIO_PC5 = GPIO_GROUPC | BIT(5),
    GPIO_PC6 = GPIO_GROUPC | BIT(6),
    GPIO_PC7 = GPIO_GROUPC | BIT(7),
    GPIOC_ALL = GPIO_GROUPC | 0x00ff,

    GPIO_PD0 = GPIO_GROUPD | BIT(0),
    GPIO_PD1 = GPIO_GROUPD | BIT(1),
    GPIO_PD2 = GPIO_GROUPD | BIT(2),
    GPIO_PD3 = GPIO_GROUPD | BIT(3),
    GPIO_PD4 = GPIO_GROUPD | BIT(4),//only support IR_LEARN_I/KEY_SCAN
    GPIO_PD5 = GPIO_GROUPD | BIT(5),
    GPIO_PD6 = GPIO_GROUPD | BIT(6),
    GPIO_PD7 = GPIO_GROUPD | BIT(7),
    GPIOD_ALL = GPIO_GROUPD | 0x00ff,

    GPIO_PE0 = GPIO_GROUPE | BIT(0),
    GPIO_PE1 = GPIO_GROUPE | BIT(1),
    GPIO_PE2 = GPIO_GROUPE | BIT(2),
    GPIO_PE3 = GPIO_GROUPE | BIT(3),
    GPIOE_ALL = GPIO_GROUPE | 0x00ff,

    GPIO_MSPI_MOSI = GPIO_PE0,      //only support MSPI_MOSI
    GPIO_MSPI_MCLK = GPIO_PE1,      //only support MSPI_MCLK
    GPIO_MSPI_MSCN = GPIO_PE2,      //only support MSPI_MSCN
    GPIO_MSPI_MISO = GPIO_PE3,      //only support MSPI_MISO
    GPIO_ALL = 0x500,
} gpio_pin_e;

/**
 *  @brief  Define GPIO function pin types.
 */
typedef enum
{

    GPIO_FC_PA0 = GPIO_PA0,
    GPIO_FC_PA1 = GPIO_PA1,
    GPIO_FC_PA2 = GPIO_PA2,
    GPIO_FC_PA4 = GPIO_PA4,
    GPIO_FC_PA7 = GPIO_PA7,

    GPIO_FC_PB0 = GPIO_PB0,
    GPIO_FC_PB1 = GPIO_PB1,
    GPIO_FC_PB2 = GPIO_PB2,
    GPIO_FC_PB3 = GPIO_PB3,
    GPIO_FC_PB4 = GPIO_PB4,
    GPIO_FC_PB5 = GPIO_PB5,
    GPIO_FC_PB6 = GPIO_PB6,
    GPIO_FC_PB7 = GPIO_PB7,

    GPIO_FC_PC0 = GPIO_PC0,
    GPIO_FC_PC1 = GPIO_PC1,
    GPIO_FC_PC2 = GPIO_PC2,
    GPIO_FC_PC3 = GPIO_PC3,
    GPIO_FC_PC4 = GPIO_PC4,
    GPIO_FC_PC5 = GPIO_PC5,
    GPIO_FC_PC6 = GPIO_PC6,
    GPIO_FC_PC7 = GPIO_PC7,

    GPIO_FC_PD0 = GPIO_PD0,
    GPIO_FC_PD1 = GPIO_PD1,
    GPIO_FC_PD2 = GPIO_PD2,
    GPIO_FC_PD3 = GPIO_PD3,
    GPIO_FC_PD4 = GPIO_PD4,
    GPIO_FC_PD5 = GPIO_PD5,
    GPIO_FC_PD6 = GPIO_PD6,
    GPIO_FC_PD7 = GPIO_PD7,

    GPIO_FC_PE0 = GPIO_PE0,
    GPIO_FC_PE1 = GPIO_PE1,
    GPIO_FC_PE2 = GPIO_PE2,
    GPIO_FC_PE3 = GPIO_PE3,
    GPIO_NONE_PIN = 0x00,
} gpio_func_pin_e;
/**
 *  @brief  Define GPIO function mux types
 */

typedef enum
{
    SWS_IO = 0,
    DM_IO = 0,
    DP_IO = 0,
    MOSI =0, MCLK=0,MSCN=0,MISO=0,
    KEYS_IO= 1,
    PA_KS0_IO = 1,
    DBG0_IO = 2,
    PWM0 = 3,
    PWM1 = 4,
    PWM2 = 5,
    PWM3 = 6,
    PWM4 = 7,
    PWM5 = 8,
    PWM0_N = 3,
    PWM1_N = 4,
    PWM2_N = 5,
    PWM3_N = 6,
    PWM4_N = 7,
    PWM5_N = 8,
    UART_CTS_I = 9,
    UART_RTS = 10,
    CLK_7816 = 11,
    UART_RX_I = 12,
    UART_RTX_IO = 13,

    UART1_CTS_I = 14,
    UART1_RTS = 15,
    UART1_RX_I = 16,
    UART1_RTX_IO = 17,
    I2C_SCL_IO = 18,
    I2C_SDA_IO = 19,
    RX_CYC2LNA = 20,
    TX_CYC2PA = 21,

    SPI_MISO_IO = 22,
    SPI_MOSI_IO = 23,
    SPI_CK_IO = 24,
    SPI_CN_IO = 25,
    DBG_PROBE_CLK = 26,
    WIFI_DENY_I = 27,
    BLE_STATUS = 27,
    BLE_ACTIVITY = 27,
    SWM_IO = 28,
    TDI_I = 29,
    TDO_IO = 29,
    TMS_I = 29,
    TCK_I = 29,
} gpio_func_e;
typedef enum
{
    AS_GPIO,

    AS_SWS,

    AS_TDI,
    AS_TDO,
    AS_TMS,
    AS_TCK,

    AS_MSPI,
} gpio_fuc_e;
/*
 * @brief define gpio irq status types
 */
typedef enum
{
    GPIO_IRQ_IRQ0 = BIT(0),
    GPIO_IRQ_IRQ1 = BIT(1),
    GPIO_IRQ_IRQ2 = BIT(2),
    GPIO_IRQ_IRQ3 = BIT(3),
    GPIO_IRQ_IRQ4 = BIT(4),
    GPIO_IRQ_IRQ5 = BIT(5),
    GPIO_IRQ_IRQ6 = BIT(6),
    GPIO_IRQ_IRQ7 = BIT(7),
} gpio_irq_e;
/**
 *  @brief  Define rising/falling types
 */
typedef enum
{
    POL_RISING  = 0,
    POL_FALLING = 1,
} gpio_pol_e;

/**
 *  @brief  Define interrupt types
 */
typedef enum
{
    INTR_RISING_EDGE = 0,
    INTR_FALLING_EDGE,
    INTR_HIGH_LEVEL,
    INTR_LOW_LEVEL,
} gpio_irq_trigger_type_e;

/**
 *  @brief  Define IRQ types
 */
typedef enum
{
    GPIO_IRQ0 = 0,
    GPIO_IRQ1 = 1,
    GPIO_IRQ2 = 2,
    GPIO_IRQ3 = 3,
    GPIO_IRQ4 = 4,
    GPIO_IRQ5 = 5,
    GPIO_IRQ6 = 6,
    GPIO_IRQ7 = 7,
} gpio_irq_num_e;

/**
 *  @brief  Define pull up or down types
 *  @note   The GPIO pull-up/pull-down resistance is a simulation result by the internal
 *          MOSFET and affected by the IO voltage VDDO3. The lower the IO voltage of GPIO,
 *          the higher the pull-up/pull-down resistance of GPIO.
 */
typedef enum
{
    GPIO_PIN_UP_DOWN_FLOAT = 0,
    GPIO_PIN_PULLUP_1M     = 1,
    GPIO_PIN_PULLDOWN_100K = 2,
    GPIO_PIN_PULLUP_20K    = 3,
} gpio_pull_type_e;

typedef enum
{
    PROB_CLK_32K = 0,
    PROB_CLK_24M_RC,
    PROB_CLK_24M_XTAL,
    PROB_CLK_HS,
    PROB_CLK_SYS,
    PROB_CLK_STIMER,
    PROB_CLK_KS,
    PROB_CLK_24M_SAR,
    PROB_CLK_USB_PHY,
    PROB_CLK_7816,
}prob_clock_src_e;

/**
 *  @brief  Define pull up or down types
 *  @note
 *  The names of the enumeration members are named according to the driving capability under 3.3V power supply.
 *  PIN2 = 0, PIN1 = 0, Driving strength: 2.2mA(1.8v), 3.6mA(2.5v), 4.7mA(3.3v);
    PIN2 = 0, PIN1 = 1, Driving strength: 4.4mA(1.8v), 7.2mA(2.5v), 9.4mA(3.3v);
    PIN2 = 1, PIN1 = 0, Driving strength: 6.6mA(1.8v), 10.8mA(2.5v), 14.1mA(3.3v);
    PIN2 = 1, PIN1 = 1, Driving strength: 8.8mA(1.8v), 14.4mA(2.5v), 18.8mA(3.3v);
 */
typedef enum
{
    DRV_STRENGTH_4P7MA = 0,
    DRV_STRENGTH_9P4MA = 1,
    DRV_STRENGTH_14P1MA = 2,
    DRV_STRENGTH_18P8MA = 3,
} gpio_drv_strength_e;

/**
 * @brief      This function servers to enable gpio function.
 * @param[in]  pin - the selected pin.
 * @return     none.
 */
static inline void gpio_function_en(gpio_pin_e pin)
{
    unsigned char bit = pin & 0xff;
    BM_SET(reg_gpio_func(pin), bit);
}
/**
 * @brief      This function servers to disable gpio function.
 * @param[in]  pin - the selected pin.
 * @return     none.
 */
static inline void gpio_function_dis(gpio_pin_e pin)
{
    unsigned char bit = pin & 0xff;
    BM_CLR(reg_gpio_func(pin), bit);
}

/**
 * @brief     This function set the pin's output high level.
 * @param[in] pin - the pin needs to set its output level.
 * @return    none.
 */
static _always_inline void gpio_set_high_level(gpio_pin_e pin)
{
    unsigned char bit     = pin & 0xff;
    reg_gpio_out_set(pin) = bit;
}

/**
 * @brief     This function set the pin's output low level.
 * @param[in] pin - the pin needs to set its output level.
 * @return    none.
 */
static _always_inline void gpio_set_low_level(gpio_pin_e pin)
{
    unsigned char bit       = pin & 0xff;
    reg_gpio_out_clear(pin) = bit;
}

/**
 * @brief     This function set the pin's output level.
 * @param[in] pin - the pin needs to set its output level
 * @param[in] value - value of the output level(1: high 0: low)
 * @return    none
 */
static _always_inline void gpio_set_level(gpio_pin_e pin, unsigned char value)
{
    if (value) {
        gpio_set_high_level(pin);
    } else {
        gpio_set_low_level(pin);
    }
}

/**
 * @brief     This function read the pin's input level.
 * @param[in] pin - the pin needs to read its input level.
 * @return    1: the pin's input level is high.
 *            0: the pin's input level is low.
 */
static inline _Bool gpio_get_level(gpio_pin_e pin)
{
    return BM_IS_SET(reg_gpio_in(pin), pin & 0xff);
}

/**
 * @brief      This function read all the pins' input level.
 * @param[out] p - the buffer used to store all the pins' input level
 * @return     none
 */
static inline void gpio_get_level_all(unsigned char *p)
{
    p[0] = reg_gpio_pa_in;
    p[1] = reg_gpio_pb_in;
    p[2] = reg_gpio_pc_in;
    p[3] = reg_gpio_pd_in;
    p[4] = reg_gpio_pe_in;
}


/**
 * @brief     This function set the pin toggle.
 * @param[in] pin - the pin needs to toggle
 * @return    none
 */
static inline void gpio_toggle(gpio_pin_e pin)
{
    reg_gpio_out_toggle(pin) = pin & 0xff;
}

/**
 * @brief      This function enable the output function of a pin.
 * @param[in]  pin - the pin needs to set the output function.
 * @return     none.
 */
static inline void gpio_output_en(gpio_pin_e pin)
{
    unsigned char bit = pin & 0xff;
    BM_CLR(reg_gpio_oe(pin), bit);
}
/**
 * @brief      This function disable the output function of a pin.
 * @param[in]  pin - the pin needs to set the output function.
 * @return     none.
 */
static inline void gpio_output_dis(gpio_pin_e pin)
{
    unsigned char bit = pin & 0xff;
    BM_SET(reg_gpio_oe(pin), bit);
}

/**
 * @brief      This function enable set output function of a pin.
 * @param[in]  pin - the pin needs to set the output function
 * @param[in]  value - enable or disable the pin's output function(1: enable,0: disable )
 * @return     none
 */
static inline void gpio_set_output(gpio_pin_e pin, unsigned char value)
{
    if (value) {
        gpio_output_en(pin);
    } else {
        gpio_output_dis(pin);
    }
}

/**
 * @brief      This function determines whether the output function of a pin is enabled.
 * @param[in]  pin - the pin needs to determine whether its output function is enabled.
 * @return     1: the pin's output function is enabled ;
 *             0: the pin's output function is disabled
 */
static inline int gpio_is_output_en(gpio_pin_e pin)
{
    return !BM_IS_SET(reg_gpio_oe(pin), pin & 0xff);
}

/**
 * @brief     This function determines whether the input function of a pin is enabled.
 * @param[in] pin - the pin needs to determine whether its input function is enabled.
 * @return    1: the pin's input function is enabled ;
 *            0: the pin's input function is disabled
 */

static inline int gpio_is_input_en(gpio_pin_e pin)
{
    return BM_IS_SET(reg_gpio_ie(pin), pin & 0xff);
}
/**
 * @brief       This function is used to enable the GPIO pin of mspi.
 * @param[in]   none.
 * @return      none.
 * @note        This interface is for internal use only.
 */
static _always_inline void gpio_set_mspi_pin_ie_en(void)
{
    reg_gpio_pe_ie = 0x0f;
}

/**
 * @brief       This function is used to disable the GPIO pin of mspi.
 * @param[in]   none.
 * @return      none.
 * @note        This interface is for internal use only.
 */
static _always_inline void gpio_set_mspi_pin_ie_dis(void)
{
    reg_gpio_pe_ie  = 0x00;
}
/**
 * @brief      This function serves to enable gpio irq0~7 function.
 * @param[in]  pin  - the pin needs to enable its IRQ.
 * @param[in]  irq  - there are 8 types of irq to choose.(irq0/irq1/irq2/irq3/irq4/irq5/irq6/irq7)
 * @return     none.
 */
static inline void gpio_irq_en(gpio_pin_e pin, gpio_irq_num_e irq)
{
    BM_SET(reg_gpio_irq_en(pin, irq), pin & 0xff);
}

/**
 * @brief      This function serves to disable gpio irq0 function.
 * @param[in]  pin  - the pin needs to disable its IRQ.
 * @param[in]  irq  - there are 8 types of irq to choose.(irq0/irq1/irq2/irq3/irq4/irq5/irq6/irq7)
 * @return     none.
 */
static inline void gpio_irq_dis(gpio_pin_e pin, gpio_irq_num_e irq)
{
    BM_CLR(reg_gpio_irq_en(pin, irq), pin & 0xff);
}

/**
 * @brief      This function serves to enable gpio irq mask function.
 * @param[in]  mask  - to select interrupt type.
 * @return     none.
 */
static inline void gpio_set_irq_mask(gpio_irq_e mask)
{
    BM_SET(reg_gpio_irq_pad_mask, mask);
}

/**
 * @brief      This function serves to clr gpio irq status.
 * @param[in]  status  - the irq need to clear.
 * @return     none.
 */
static inline void gpio_clr_irq_status(gpio_irq_e status)
{
    reg_gpio_irq_status = status;
}

/**
 * @brief      This function serves to disable gpio irq mask function.
 *             if disable gpio interrupt,choose disable gpio mask , use interface gpio_clr_irq_mask instead of gpio_irq_dis/gpio_gpio2risc0_irq_dis/gpio_gpio2risc1_irq_dis.
 * @return     none.
 */
static inline void gpio_clr_irq_mask(gpio_irq_e mask)
{
    BM_CLR(reg_gpio_irq_pad_mask, mask);
}



/**
 * @brief     This function set a pin's IRQ , here you can choose from 8 interrupts for flexible configuration, each interrupt is independent and equal to each other.
 * @param[in] irq           - there are 8 types of irq to choose.(irq0/irq1/irq2/irq3/irq4/irq5/irq6/irq7)
 * @param[in] pin           - the pin needs to enable its IRQ.
 * @param[in] trigger_type  - gpio interrupt type.
 *                            0: rising edge.
 *                            1: falling edge.
 *                            2: high level.
 *                            3: low level.
 * @return    none.
 */
void gpio_set_irq(gpio_irq_num_e irq, gpio_pin_e pin, gpio_irq_trigger_type_e trigger_type);

/**
 * @brief      This function serves to set the gpio-mux function.
 * @param[in]  pin      - the pin needs to set.
 * @param[in]  function - the function need to set.
 * @return     none.
 */
void gpio_set_mux_function(gpio_func_pin_e pin, gpio_func_e function);

/**
 * @brief      This function set the input function of a pin.
 * @param[in]  pin - the pin needs to set the input function.
 * @return     none.
 */
void gpio_input_en(gpio_pin_e pin);

/**
 * @brief      This function disable the input function of a pin.
 * @param[in]  pin - the pin needs to set the input function.
 * @return     none.
 */
void gpio_input_dis(gpio_pin_e pin);

/**
 * @brief      This function set the input function of a pin.
 * @param[in]  pin - the pin needs to set the input function
 * @param[in]  value - enable or disable the pin's input function(1: enable,0: disable )
 * @return     none
 */
void gpio_set_input(gpio_pin_e pin, unsigned char value);


/**
 * @brief      This function servers to set the specified GPIO as high resistor.
 * @param[in]  pin  - select the specified GPIO, GPIOE group is not included in GPIO_ALL
 * @return     none.
 */
void gpio_shutdown(gpio_pin_e pin);

/**
 * @brief     This function set a pin's pull-up/down resistor.
 * @param[in] gpio - the pin needs to set its pull-up/down resistor, GPIOE group is not supported
 * @param[in] up_down - the type of the pull-up/down resistor
 * @return    none
 * @note    * @note the following two point need to noticed when using PB0, PB1, PB3, PD4 and PF0 GPIO ports:
 *          1. These pins are not recommend to use as wake-up source;
 *          2. Since these pins are output functions by default, even if they are configured with pull-up/pull-down retention,
 *          when deep/deep Retention is invoked, they can't maintain high/low level and an abnormal level will occur.
 *          Therefore, these pins can't be used in applications where a certain level state needs to be maintained all the time.
 */
void  gpio_set_up_down_res(gpio_pin_e gpio, gpio_pull_type_e up_down);

/**
 * @brief     This function performs to probe clock to IO.
 * @param[in] pin - the pin to probe clock, only support PB[0]/PD0/PE[1:0].
 * @param[in] sel_clk - the clock source which you want to probe.
 * @return    none.
 */
void gpio_set_probe_clk_function(gpio_func_pin_e pin, prob_clock_src_e sel_clk);

/**
 * @brief     This function serves to set jtag(4 wires) pin , Where, PD[4]; PD[5]; PD[6]; PD[7] correspond to TDI; TDO; TMS; TCK functions mux respectively.
 * @param[in] none
 * @return    none.
 * @note      Power-on or hardware reset will detect the level of PB0 (reboot will not detect it), detecting a low level is configured as jtag,
               detecting a high level is configured as sdp.  the level of PB0 can not be configured internally by the software, and can only be input externally.
 */
void jtag_set_pin_en(void);

/**
 * @brief     This function serves to set sdp(2 wires) pin . where, PD[6]; PD[7] correspond to TMS and TCK functions mux respectively.
 * @param[in] none
 * @return    none.
 * @note      Power-on or hardware reset will detect the level of PB0 (reboot will not detect it), detecting a low level is configured as jtag,
               detecting a high level is configured as sdp.  the level of PB0 can not be configured internally by the software, and can only be input externally.
 */
void sdp_set_pin_en(void);

/**
 * @brief      This function set the pin's driving strength.
 * @param[in]  pin - the pin needs to set the driving strength.
 *             Each call to this function can set only one pin.
 * @param[in]  value - the level of driving strength.
 * @note        | DS1(PIN2) | DS0(PIN1) | Drv Strength                                              |
                | --------- | ----------| --------------------------------------------------------- |
                | 0         | 0         | 2.2mA(1.8v), 3.6mA(2.5v), 4.7mA(3.3v);                    |
                | 0         | 1         | 4.4mA(1.8v), 7.2mA(2.5v), 9.4mA(3.3v);                     |
                | 1         | 0         | 6.6mA(1.8v), 10.8mA(2.5v), 14.1mA(3.3v);                  |
                | 1         | 1         | 8.8mA(1.8v), 14.4mA(2.5v), 18.8mA(3.3v);                  |
 * @return     none
 */
void gpio_set_data_strength(gpio_pin_e pin, gpio_drv_strength_e value);
