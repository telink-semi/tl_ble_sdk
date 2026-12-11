/********************************************************************************************************
 * @file    soc.h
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

#include "bit.h"
/*Attention: for all the 2-byte address operation (like REG_ADDR16,write_reg16,read_reg16) ,
 *           the address parameter should  be multiple of 2. For example:REG_ADDR16(0x2),REG_ADDR16(0x4).
 *
 *           for all the 4-byte address operation (like REG_ADDR32,write_reg32,read_reg32) ,
 *           the address parameter should  be multiple of 4. For example:write_reg32(0x4),write_reg32(0x8).
*/
#define REG_BASE_ADDR           0x800000

#define REG_ADDR8(a)            (*(volatile unsigned char*) (REG_BASE_ADDR | (a)))
#define REG_ADDR16(a)           (*(volatile unsigned short*)(REG_BASE_ADDR | (a)))
#define REG_ADDR32(a)           (*(volatile unsigned long*) (REG_BASE_ADDR | (a)))

#define write_reg8(addr,v)      (*(volatile unsigned char*)  (REG_BASE_ADDR | (addr)) = (unsigned char)(v))
#define write_reg16(addr,v)     (*(volatile unsigned short*) (REG_BASE_ADDR | (addr)) = (unsigned short)(v))
#define write_reg32(addr,v)     (*(volatile unsigned long*)  (REG_BASE_ADDR | (addr)) = (v))

#define read_reg8(addr)         (*(volatile unsigned char*) (REG_BASE_ADDR | (addr)))
#define read_reg16(addr)        (*(volatile unsigned short*)(REG_BASE_ADDR | (addr)))
#define read_reg32(addr)        (*(volatile unsigned long*) (REG_BASE_ADDR | (addr)))

#define write_sram8(addr, v)    (*(volatile unsigned char *)((addr)) = (unsigned char)(v))
#define write_sram16(addr, v)   (*(volatile unsigned short *)((addr)) = (unsigned short)(v))
#define write_sram32(addr, v)   (*(volatile unsigned long *)((addr)) = (unsigned long)(v))

#define read_sram8(addr)        (*(volatile unsigned char *)((addr)))
#define read_sram16(addr)       (*(volatile unsigned short *)((addr)))
#define read_sram32(addr)       (*(volatile unsigned long *)((addr)))

#define WRITE_REG8              write_reg8
#define WRITE_REG16             write_reg16
#define WRITE_REG32             write_reg32

#define READ_REG8               read_reg8
#define READ_REG16              read_reg16
#define READ_REG32              read_reg32


/********************************************************************************************
 *****|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|*****
 *****|                             Digital  Register Table                            |*****
 *****|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|*****
 ********************************************************************************************/
/*******************************    sc-registers: 0x40     ******************************/
#define SC_BASE_ADDR          0x40

#define reg_clkks_mode REG_ADDR8(SC_BASE_ADDR + 0x04)

enum
{
    FLD_CLKKEYS_MOD        = BIT_RNG(0, 4),
    FLD_CLKKEYS_DIV_IN_SEL = BIT_RNG(5, 6),
};


#define reg_sardig_mode(num)          REG_ADDR8(((num) == 0) ? 0x45 : 0x45)
enum
{
    FLD_ADC_DIG_CLK_MOD    = BIT_RNG(0, 3),
    FLD_ADC_DIG_DIV_IN_SEL = BIT_RNG(4, 5), //0:rc24m   1:xtl 24m  2:pll0 3: rsvd
};

#define reg_trng_data           REG_ADDR8(0x48)

#define reg_probe_clk_sel       REG_ADDR8(0x54)
#define reg_lpd_ctrl      REG_ADDR8(0x55)
enum {
    FLD_LPD_FLASH_SEL = BIT(0), //1: lpd 0: lpc
    FLD_LPD_FLASH_POL = BIT(1),
    FLD_LPD_FLASH_EN  = BIT(2),
    FLD_LPD_FLASH_MASK = BIT(3),
    FLD_LPD_FLASH_RST_MCU = BIT(4),
    FLD_LPD_FLASH_RST_MSPI = BIT(5),
    FLD_LPD_FLASH_DIS_W_CMD = BIT(6),
    FLD_LPD_FLASH_DIS_REG_MODE = BIT(7),
};

#define reg_lpd_int_status    REG_ADDR8(0x56)
enum
{
    FLD_LPD_FLASH_STATUS     = BIT(0),
    FLD_CMP_RESULT           = BIT(1),
    FLD_LPD_RESULT           = BIT(2),
};

#define reg_lpd_ctrl2        REG_ADDR8(0x57)

#define reg_rst3                REG_ADDR8(0x5e)
enum{
    FLD_RST3_UART1  =   BIT(0),
    FLD_RST3_MSPI   =   BIT(1),
    FLD_RST3_MTIMER =   BIT(3),
};

#define reg_rst                 REG_ADDR32(0x60)
#define reg_rst0                REG_ADDR8(0x60)
enum{
    FLD_RST0_SPI =              BIT(0),
    FLD_RST0_I2C =              BIT(1),
    FLD_RST0_UART0 =            BIT(2),
    FLD_RST0_USB =              BIT(3),
    FLD_RST0_PWM =              BIT(4),
    FLD_RST0_QDEC =             BIT(5),
    FLD_RST0_SWIRE =            BIT(7),
};

#define reg_rst1                REG_ADDR8(0x61)
enum{
    FLD_RST1_ZB =               BIT(0),
    FLD_RST1_SYS_TIMER =        BIT(1),
    FLD_RST1_DMA =              BIT(2),
    FLD_RST1_ALGM =             BIT(3),
    FLD_RST1_SKE =              BIT(4),
    FLD_RST1_ADC =              BIT(5),
    FLD_RST1_ALG =              BIT(6),
    FLD_RST1_PKE =              BIT(7),
};

#define reg_rst2                REG_ADDR8(0x62)
enum{
    FLD_RST2_ROSR =             BIT(0),
    FLD_RST2_HASH =             BIT(3),
    FLD_RST2_RISC =             BIT(4),
    FLD_RST2_MCIC =             BIT(5),
    FLD_RST2_UART2 =            BIT(6),
    FLD_RST2_KEYSCAN =          BIT(7),

};
#define reg_clk_en              REG_ADDR32(0x63)
#define reg_clk_en0             REG_ADDR8(0x63)
enum{
    FLD_CLK0_SPI_EN =           BIT(0),
    FLD_CLK0_I2C_EN =           BIT(1),
    FLD_CLK0_UART0_EN =         BIT(2),
    FLD_CLK0_USB_EN =           BIT(3),
    FLD_CLK0_PWM_EN =           BIT(4),
    FLD_CLK0_QDEC_EN=           BIT(5),
    FLD_CLK0_SWIRE_EN =         BIT(7),
};

#define reg_clk_en1            REG_ADDR8(0x64)
enum{
    FLD_CLK1_ZB_EN =           BIT(0),
    FLD_CLK1_STIMER_EN =       BIT(1),
    FLD_CLK1_DMA_EN =          BIT(2),
    FLD_CLK1_ALGM_EN =         BIT(3),
    FLD_CLK1_SKE_EN =          BIT(4),
    FLD_CLK1_SAR_ADC_EN=       BIT(5),
    FLD_CLK1_PKE_EN =          BIT(7),
};

#define reg_clk_en2             REG_ADDR8(0x65)
enum{
    FLD_CLK2_ROSR_EN =          BIT(0),

    FLD_CLK2_HASH_EN =          BIT(3),
    FLD_CLK2_MCU_EN =           BIT(4),
    FLD_CLK2_MCIC_EN=           BIT(5),
    FLD_CLK2_UART2_EN =         BIT(6),
    FLD_CLK2_KEYSCAN_EN =       BIT(7),
};

#define reg_clk_en3             REG_ADDR8(0x5f)
enum{
    FLD_CLK3_UART1  =   BIT(0),
    FLD_CLK3_MSPI   =   BIT(1),
    FLD_CLK3_MTIMER =   BIT(3),
};

#define reg_clk_sel             REG_ADDR8(0x66)
enum{
    FLD_SCLK_DIV =              BIT_RNG(0,4),
    FLD_SCLK_SEL =              BIT_RNG(5,6),
    FLD_SCLK_HS_SEL =           BIT(7),
};

#define reg_clk_sel_ext         REG_ADDR8(0x70)
enum{
    FLD_SCLK_HS_SEL_EXT =       BIT(0),
};
//
//#define reg_i2s_step            REG_ADDR8(0x67)
//enum{
//    FLD_I2S_STEP                = BIT_RNG(0,6),
//    FLD_I2S_CLK_EN              = BIT(7),
//};
//
//#define reg_i2s_mod             REG_ADDR8(0x68)
//
//#define reg_codec_clk_step      REG_ADDR8(0x6c)
//enum{
//    FLD_DMIC_STEP               = BIT_RNG(0,6),
//    FLD_DMIC_SEL                = BIT(7),
//};
//
//#define reg_codec_clk_mod       REG_ADDR8(0x6d)

#define reg_wakeup_en           REG_ADDR8(0x6c)
typedef enum {
    FLD_WAKEUP_SRC_QDEC    = BIT(0),
    FLD_WAKEUP_SRC_KS      = BIT(1), /**< keyscan. */
    FLD_WAKEUP_SRC_USB     = BIT(2),
    FLD_WAKEUP_SRC_GPIO    = BIT(3),

    FLD_WAKEUP_SRC_RST_SYS = BIT(7),
} soc_core_wakeup_mask_e;

#define reg_pwdn_en             REG_ADDR8(0x6f)
enum
{
    FLD_RAMCRC_CLREN_TGL = BIT(4),
    FLD_PWDN_CTRL_REBOOT = BIT(5),
    FLD_PWDN_CTRL_SLEEP  = BIT(7),
};

#define reg_trng_data           REG_ADDR8(0x48)

#define reg_tmr_wdt_status      REG_ADDR8(0x72)
enum
{
    FLD_WD_STATUS       = BIT(0),
    FLD_RST_ALL_STATUS  = BIT(1),
};

#define reg_mcu_wakeup_mask     REG_ADDR32(0x78)


/*******************************      7816 registers: 0x7b      ******************************/
/*******************************      78161 registers: 0x5d      ******************************/
#define reg_7816_clk_div(i)     REG_ADDR8((i==0) ? (0x7b):(0x5d))


/*******************************      swire registers: 0xb0      ******************************/

#define reg_swire_data          REG_ADDR8(0xb0)
#define reg_swire_ctl           REG_ADDR8(0xb1)
enum{
    FLD_SWIRE_WR  =             BIT(0),
    FLD_SWIRE_RD  =             BIT(1),
    FLD_SWIRE_CMD =             BIT(2),
    FLD_SWIRE_ERR_FLAG          = BIT(3),
    FLD_SWIRE_EOP               = BIT(4),
    FLD_SWIRE_USB_DET =         BIT(6),
    FLD_SWIRE_USB_EN =          BIT(7),
};

#define reg_swire_ctl2      REG_ADDR8(0xb2)

enum
{
    FLD_SWIRE_CLK_DIV = BIT_RNG(0,6),
};

#define reg_swire_id            REG_ADDR8(0xb3)

enum
{
    FLD_SWIRE_ID_VALID        = BIT_RNG(0,6),
    FLD_SWIRE_FIFO_MODE  = BIT(7),
};






/*******************************      aes registers: 0x700      ******************************/

#define reg_aes_ctrl            REG_ADDR8(0x700)

enum {
    FLD_AES_CTRL_CODEC_TRIG = BIT(0),
    FLD_AES_CTRL_DATA_FEED = BIT(1),
    FLD_AES_CTRL_CODEC_FINISHED = BIT(2),
};

#define reg_aes_data            REG_ADDR32(0x708)
#define reg_aes_key(v)          REG_ADDR8(0x710+v)


/********************************************************************************************
 *****|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|*****
 *****|                             Aanlog  Register Table                             |*****
 *****|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|*****
 ********************************************************************************************/

/*******************************      analog registers(3v3): 0x00      ***************************/

#define areg_aon_0x00 0x00

enum
{
    FLD_FC_BG_HV   = BIT(0),        //Force start for bandgap
    FLD_BG_TRIM_3V = BIT_RNG(1, 3), //Bandgap voltage trimming
    FLD_BUF        = BIT(4),
    FLD_DCDC_BPO   = BIT_RNG(5, 7), //change the on time of PMOS switch, and it will be prolonged as the value of control bit increases
};

#define areg_aon_0x01 0x01

#define areg_aon_0x02 0x02

enum
{
    FLD_DCDC_CAL_TWOHIGH_EN = BIT(0), //Calibrate the logic bug when two EA output is high
    FLD_DCDC_VCOMP_VOS_PN   = BIT(2),
};

#define areg_aon_0x05 0x05

enum
{
    FLD_32K_RC_PD   = BIT(0),       //power down 32KHz RC oscillator

    FLD_24M_RC_PD   = BIT(2),       //power down of 24MHz RC oscillator
                                    //The power consumption of 24m rc is 400uA in DCDC mode.
    FLD_24M_XTAL_PD       = BIT(3), //power down of 24MHz XTL oscillator
    FLD_PD_PL_ALL_3V      = BIT(4), //power down of power logic, 4.2V VBUS_LDO and DCDC
    FLD_PD_PL_DCDC_LDO_3V = BIT(5), //power down of DCDC & LDO module
    FLD_PD_PL_VBAT_LDO_3V = BIT(6), //power down of VBAT_LDO(4.2V)
    FLD_ANA_LDO_PD_3V     = BIT(7), //power down ana LDO
};

#define areg_aon_0x06 0x06  //When using, please remember to update the variable g_areg_aon_06.

enum
{
    FLD_PD_TEMP_SENSOR_3V = BIT(2), //power down of temp sensor
    FLD_PD_SPD_LDO        = BIT(6), //power down of spd  ldo
    FLD_PD_DIG_RET_LDO    = BIT(7), //power down of retention  ldo
};

#define areg_aon_0x08 0x08

enum
{
    FLD_PD_VDD_RAM = BIT(3), //power down of supply to ram
    //RSVD
    FLD_PD_VDD_DCORE = BIT(7), //power down the supply to dcore
};

#define areg_aon_0x0a 0x0a  //When using, please remember to update the variable g_areg_aon_0a.
#define areg_aon_0x0b 0x0b

enum
{
    FLD_PD_NVT_1P25 = BIT(0),
    FLD_PD_NVT_1P8  = BIT(1),

    FLD_MSCN_PULLUP_RES_ENB = BIT(6),
    FLD_DP_PULLUP_RES_ENB   = BIT(7),
};

#define areg_aon_0x0c 0x0c
#define areg_aon_0x0e 0x0e
#define areg_aon_0x0f 0x0f
#define areg_aon_0x13 0x13

/**
 * Customers cannot use analog register 0x35 because driver and chip functions are occupied, details are as follows:
 * [Bit0]: If this bit is 1, it means that reboot or power on has occurred. If this bit is 0, it means that sleep has occurred.
 * [Bit1]: If this bit is 1, it means that core and sram are 0.8V. If this bit is 0, it means that core and sram are 0.9V.
 * [Bit2~7]: These bits are used by the driver and cannot be used by the customer.
 */
#define PM_ANA_REG_WD_CLR_BUF0 0x35 // initial value 0xff.

enum
{
    POWERON_FLAG = BIT(0),
    DVDD_LEVEL   = BIT(1),
};

/**
 * Customers cannot use analog register 0x3a because driver and chip functions are occupied, details are as follows:
 * [Bit0]: If this bit is 1, it means that reboot has occurred.
 * REBOOT_MANUAL, it means that manually invoke the reboot interface.
 * REBOOT_XTAL_UNSTABLE, it means that the software calls the function tlk_sys_reboot() when the crystal oscillator does not start up normally.
 * REBOOT_PM_CLR_PLIC_REQUEST_FAIL, it means that the pm_sleep_wakeup function failed to clear the PM wake flag bit when using the deep wake source, and the software called tlk_sys_reboot().
 * Bit0 has been used and can no longer be used, any combination of other bits can be used.
 */
#define PM_ANA_REG_POWER_ON_CLR_BUF0 0x3a // initial value 0x00.

typedef enum
{
    REBOOT_FLAG      = BIT(0),
    SW_REBOOT_REASON = BIT_RNG(1, 7),
} pm_poweron_clr_buf0_e;

//Since there are only 7 bits, this enumeration ranges from 0 to 127.
typedef enum
{
    APPLIC_INTERFACE         = 0x00,
    XTAL_UNSTABLE            = 0x01,
    PM_CLR_PLIC_REQUEST_FAIL = 0x02,
    WAIT_TIMEOUT             = 0x03,
    PLL_DONE                 = 0x04,
} pm_sw_reboot_reason_e;

#define areg_aon_0x3d 0x3d

#define areg_aon_0x3e 0x3e

#define areg_aon_0x4b 0x4b

#define areg_aon_0x4c 0x4c
#define areg_aon_0x4d 0x4d

enum
{
    FLD_PD_32K_RC             = BIT(0),
    FLD_PD_24M_XTAL           = BIT(3),
    FLD_PD_LOGIC              = BIT(4),
    FLD_PD_DCDC               = BIT(5),
    FLD_PD_VBUS_LDO           = BIT(6),
    FLD_PD_ANA_BBPLL_TEMP_LDO = BIT(7),

    FLD_PD_LPC                = BIT(8),
    FLD_PD_UVLO_IB            = BIT(10), //Cannot be turned off during sleep.
                                         //Here the configuration set to 1 also works because the configuration is invalid.
    FLD_PD_VBUS_SW            = BIT(11),
    FLD_PD_SEQUENCE_EN        = BIT(14),
    FLD_PD_ISOLATION          = BIT(15),
};

#define areg_aon_0x4e 0x4e

enum
{
    FLD_XO_ISEL_PMU = BIT_RNG(2, 5), //xo current sel
    FLD_CLK32K_SEL  = BIT(7),        //0: sel 32k RC 1:sel 32K Xtal
};

#define areg_aon_0x4f 0x4f

enum
{
    FLD_RC_32K_CAP_SEL = BIT(6), //0:sel cap from pm_top,1: sel cap from calibration module
    FLD_RC_24M_CAP_SEL = BIT(7), //0:sel cap from pm_top,1: sel cap from calibration module
};

#define areg_aon_0x50                0x50

#define areg_aon_0x51 0x51
#define areg_aon_0x52 0x52

#define areg_aon_0x60 0x60 //read only

#define areg_aon_0x64 0x64

#define areg_aon_0x65                0x65
enum {
    //RSVD
    FLD_RESET_XTAL_QICK_START        = BIT(6),
    FLD_RESET_32K_TIMER_CNT          = BIT(7),
};

typedef enum
{
    FLD_WAKEUP_STATUS_PAD        = BIT(0),
    FLD_WAKEUP_STATUS_CORE       = BIT(1),
    FLD_WAKEUP_STATUS_TIMER      = BIT(2),
    FLD_WAKEUP_STATUS_COMPARATOR = BIT(3),

    //To clear all wake sources, the parameter of this interface is usually FLD_WAKEUP_STATUS_ALL
    //instead of FLD_WAKEUP_STATUS_INUSE_ALL.
    FLD_WAKEUP_STATUS_ALL = 0xff,

    //After the wake source is obtained, &WAKEUP_STATUS_INUSE_ALL is needed to determine
    //whether the wake source in use has been cleared, because some of the wake sources
    //that are not in use may have been set up.
    FLD_WAKEUP_STATUS_INUSE_ALL = 0x0f,
} pm_wakeup_status_e;

#define areg_aon_0x69                0x69
enum
{
    FLD_32K_WD_OVERFLOW_STATUS       = BIT(7),
};

#define areg_aon_0x70 0x70

#define areg_aon_0x71 0x71


#define areg_aon_0x79 0x79
enum{
    FLD_32K_WATCHDOG_EN             = BIT(7),
};

#define areg_aon_0x7d 0x7d

typedef enum
{
    FLD_PD_ZB_EN    = BIT(0), //power down baseband
    FLD_PD_USB_EN   = BIT(1), //power down usb

    //RSVD
    FLD_PG_CLK_EN = BIT(7), //enable change power sequence clk
} pm_pd_module_e;

#define areg_aon_0x7e 0x7e

#define areg_aon_0x7f 0x7f  //When using, please remember to update the variable g_areg_aon_7f.

enum
{
    FLD_BOOTFROMBROM  = BIT(0),
    FLD_PAD_FILTER_EN = BIT(5),
};


#define areg_0e_pa0_pa3_pull            0x17
#define areg_0f_pa4_pa7_pull            0x18
#define areg_10_pb0_pb3_pull            0x19
#define areg_11_pb4_pb7_pull            0x1a
#define areg_12_pc0_pc3_pull            0x1b
#define areg_13_pc4_pc7_pull            0x1c
#define areg_14_pd0_pd3_pull            0x1d
#define areg_15_pd4_pd7_pull            0x1e


/*******************************      analog registers(1v): 0x80      ***************************/
#define areg_aon_0x81           0x81
enum{
    FLD_PD_48M_DOUBLER          = BIT(4),
};

#define areg_clk_setting                0x82
enum{
    FLD_DCCC_DOUBLER_POWER_DOWN         = BIT(3),
    FLD_CLK_48M_TO_RX_EN                = BIT(4),
    FLD_CLK_48M_TO_DIG_EN               = BIT(5),
    FLD_CLK_24M_TO_SAR_EN               = BIT(6),
    FLD_CLK_48M_TO_CAL_DIG_MAN_EN       = BIT(7),
};

#define areg_xo_setting                 0x8a
enum{
    FLD_XO_CDAC_ANA                     = BIT_RNG(0,5),
    FLD_XO_MODE_ANA                     = BIT(6),
    FLD_XO_CAP_OFF_ANA                  = BIT(7),
};

#define areg_0xc6                       0xc6
enum{
    FLD_CAL_32K_RC_DISABLE              = 0xf6,
    FLD_CAL_32K_RC_ENABLE               = 0xf7,
};

#define areg_0xc7                       0xc7
enum{
    FLD_CAL_24M_RC_DISABLE             = 0x0e,
    FLD_CAL_24M_RC_ENABLE              = 0x0f,
};

#define areg_cal_24m_wait_len           0xc8//wait 24m rc stable cycles
#define areg_0xc9                       0xc9
#define areg_0xca                       0xca
#define areg_rc_24m_cal_cap             0xcb
#define areg_0xcf                       0xcf
enum{
    FLD_CAL_32K_DONE                  = BIT(6),
    FLD_CAL_24M_DONE                  = BIT(7),
};
/*******************************        analog registers(PGA)        ***************************/
#define codec_ana_cfg2                  0xe6
#define codec_ana_cfg3                  0xe7
#define codec_ana_cfg4                  0xe8

/**
 * BIT[0] 1:Force start for XO LDO PTAT loop
 * BIT[1] xtal_24M clock to analog   0:turn off  1:turn on   default :0
 * BIT[2] 0: DEM function of sigma-delta ADC is disabled;1: DEM function of sigma-delta ADC is enabled
 * BIT[3:4] PD signal for two adc buffers
 * BIT[5] buffer
 * BIT[6] Selecting positive signal sent to adc_buffer between ai_p(aio)_div and vbat_div. 0 for ai_p(aio)_div;  1 for vbat_div.
 * BIT[7] Adjust output current in CODEC_BIAS
 */
#define areg_0x8c                       0x8c
enum
{
    FLD_LDO_FORCE_ANA                   = BIT(0),
    FLD_EN_CLK_ANA                      = BIT(1),
    FLD_L_DEM_EN                        = BIT(2),
    FLD_L_PD_BUFFER                     = BIT_RNG(3,4),
    FLD_BUFFER                          = BIT(5),
    FLD_L_SEL_DIVOUT_P                  = BIT(6),
    FLD_L_LV_EN                         = BIT(7),
};

/**
 * BIT[0:1] Selecting dividing ratio of vbatt.
 *          00:1/8; 01:1/4; 10: 1/2; 11:3/4
 * BIT[2] 0: Unmute PGA 1: Mute PGA.
 * BIT[3] 0: Enable PGA input 1: Disable PGA input.
 * BIT[4:7] 1111 for min PGA gain; 0000 for max PGA gain.
 */
#define areg_0x8d                       0x8d
enum
{
    FLD_SEL_VBAT_DIV                    = BIT_RNG(0,1),
    FLD_AUDIO_MUTE_PGA                  = BIT(2),
    FLD_AUDIO_PGA_DIS                   = BIT(3),
    FLD_AUDIO_PGAVOL_IN                 = BIT_RNG(4,7),
};

/**
 * BIT[0:1] Control the filtering cap value in PGA.
 * BIT[2:3] Control the driving ability of VMID.
 * BIT[4] PD signal for PGA.
 * BIT[5] PD signal for CODEC Bias
 * BIT[6] PD signal for ADC
 * BIT[7] PD signal for VMID
 */
#define areg_0x8e                       0x8e
enum
{
    FLD_AUDIO_PD_FILTCAP_CTL            = BIT_RNG(0,1),
    FLD_AUDIO_PD_VMIDSEL                = BIT_RNG(2,3),
    FLD_AUDIO_PD_PGA                    = BIT(4),
    FLD_AUDIO_PD_BIAS                   = BIT(5),
    FLD_AUDIO_PD_ADC                    = BIT(6),
    FLD_AUDIO_PD_VMID                   = BIT(7),
};

/**
 * BIT[3] Low-power mode enable signal. <3>for PGA.
          0: default mode 1: low-power mode
 * BIT[4:6] Control the selection of test signal from ADC.
 * BIT[7]   vbat detector enable signal 0:disable; 1:enable; default:0
 */
#define areg_0x8f                       0x8f
enum{
    FLD_PGA_LOWPOWER                    = BIT(3),
    FLD_ADC_TEST                        = BIT_RNG(4,6),
    FLD_EN_VBAT                         = BIT(7),
};

#define areg_sel_ana_input     0x90
enum{
    FLD_SEL_ANA_INPUT_N                   =  BIT_RNG(0,3),
    FLD_SEL_ANA_INPUT_P                   =  BIT_RNG(4,7),
};

#define areg_sel_ana_input_div     0x91
enum{
    FLD_SEL_ANA_INPUT_N_DIV                   =  BIT_RNG(0,1),
    FLD_SEL_ANA_INPUT_P_DIV                   =  BIT_RNG(2,3),
};
#if defined(__cplusplus)
}
#endif




