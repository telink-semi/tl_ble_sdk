/********************************************************************************************************
 * @file    ble_flash.c
 *
 * @brief   This is the source file for BLE SDK
 *
 * @author  BLE GROUP
 * @date    06,2022
 *
 * @par     Copyright (c) 2022, Telink Semiconductor (Shanghai) Co., Ltd. ("TELINK")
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
#include "tl_common.h"
#include "drivers.h"
#include "ble_flash.h"
#include "stack/ble/ble.h"

/**
 * @brief   BLE parameters on flash
 */
typedef struct __attribute__((packed))
{
    u8 cap_frqoffset_en;
    u8 cap_frqoffset_value;

} nv_para_t;

/**
 * @brief   flash voltage definition
 */
typedef enum
{
    USER_CALIB_FROM_FLASH = 0x01,
    USER_CALIB_FROM_OTP   = 0x02,
} user_calib_from_e;

_attribute_data_retention_ nv_para_t blc_nvParam;


/* global variable for some flash sector address, initial value use 2M flash.
 * attention that they will be changed in function "blc readFlashSize_autoConfigCustomFlashSector"  */
_attribute_data_retention_ u32 flash_sector_mac_address    = CFG_ADR_MAC_2M_FLASH;
_attribute_data_retention_ u32 flash_sector_calibration    = CFG_ADR_CALIBRATION_2M_FLASH;
_attribute_data_retention_ u32 flash_sector_smp_storage    = FLASH_ADR_SMP_PAIRING_2M_FLASH;
_attribute_data_retention_ u32 flash_sector_simple_sdp_att = FLASH_SDP_ATT_ADDRESS_2M_FLASH;

_attribute_data_retention_ unsigned int  blc_flash_mid    = 0;
_attribute_data_retention_ unsigned int  blc_flash_vendor = 0;
_attribute_data_retention_ unsigned char blc_flash_capacity;
#if MCU_RUN_IN_NVM
extern void write_storage_from_ram(unsigned int addr, unsigned int len, unsigned int *data);
extern void read_storage_to_ram(unsigned int addr, unsigned int len, unsigned char *data);
#endif
/**
 * @brief       This function is used to read flash mid, get flash vendor, and set flash capacity
 * @param[in]   none
 * @return      none
 */
void blc_flash_read_mid_get_vendor_set_capacity(void)
{
    /*
        Flash Type  uid CMD     MID         Company
        P25Q80U     0x4b        0x146085    PUYA
        P25Q16SU    0x4b        0x156085    PUYA
        P25Q32SU    0x4b        0x166085    PUYA
        P25Q128L    0x4b        0x186085    PUYA
        PY25Q128H   0x4b        0x182085    PUYA
        GD25LQ16E   0x4b        0x1560c8    GD
        P25Q80SU    0x4b        0x146085    PUYA
        GD25LE80E   0x4b        0x1460c8    GD
        GD25LE16E   0x4b        0x1560c8    GD
     */
    /* attention: blc_flash_mid/blc_flash_vendor/blc_flash_capacity will be used by application and stack later
     * so do not change code here */
    blc_flash_mid      = ble_flash_read_mid();
    blc_flash_vendor   = flash_get_vendor(blc_flash_mid);
    blc_flash_capacity = ((blc_flash_mid & 0x00ff0000) >> 16);

    tlkapi_send_string_u32s(APP_FLASH_INIT_LOG_EN, "[FLASH][INI] flash initialization", blc_flash_mid, blc_flash_vendor, blc_flash_capacity);
}

/**
 * @brief       This function can automatically recognize the flash size,
 *              and the system selects different customized sector according
 *              to different sizes.
 * @param[in]   none
 * @return      none
 */
void blc_readFlashSize_autoConfigCustomFlashSector(void)
{
    blc_flash_read_mid_get_vendor_set_capacity();

    if (0) {
    }

#if (FLASH_P25Q40SU_SUPPORT_EN || FLASH_TH25D40U_SUPPORT_EN) //512K
    else if (blc_flash_capacity == FLASH_SIZE_512K) {
        flash_sector_mac_address = CFG_ADR_MAC_512K_FLASH;
        flash_sector_calibration = CFG_ADR_CALIBRATION_512K_FLASH;
        flash_sector_smp_storage = FLASH_ADR_SMP_PAIRING_512K_FLASH;

    #if (ACL_CENTRAL_SIMPLE_SDP_ENABLE)
        flash_sector_simple_sdp_att = FLASH_SDP_ATT_ADDRESS_512K_FLASH;
    #endif

        tlkapi_printf(APP_FLASH_INIT_LOG_EN, "[FLASH][INI] 512K Flash, MAC on %x\r\n", flash_sector_mac_address);
    }
#endif
#if (FLASH_P25Q80U_SUPPORT_EN || FLASH_P25Q80SU_SUPPORT_EN || FLASH_GD25LE80E_SUPPORT_EN || FLASH_GD25LQ80E_SUPPORT_EN || FLASH_TH25Q80U_SUPPORT_EN) //1M
    else if (blc_flash_capacity == FLASH_SIZE_1M) {
        flash_sector_mac_address = CFG_ADR_MAC_1M_FLASH;
        flash_sector_calibration = CFG_ADR_CALIBRATION_1M_FLASH;
        flash_sector_smp_storage = FLASH_ADR_SMP_PAIRING_1M_FLASH;

    #if (ACL_CENTRAL_SIMPLE_SDP_ENABLE)
        flash_sector_simple_sdp_att = FLASH_SDP_ATT_ADDRESS_1M_FLASH;
    #endif

        tlkapi_printf(APP_FLASH_INIT_LOG_EN, "[FLASH][INI] 1M Flash, MAC on %x\r\n", flash_sector_mac_address);
    }
#endif
#if (FLASH_P25Q16SU_SUPPORT_EN || FLASH_GD25LQ16E_SUPPORT_EN || FLASH_GD25LE16E_SUPPORT_EN || FLASH_TH25Q16U_SUPPORT_EN) //2M
    else if (blc_flash_capacity == FLASH_SIZE_2M) {
        flash_sector_mac_address = CFG_ADR_MAC_2M_FLASH;
        flash_sector_calibration = CFG_ADR_CALIBRATION_2M_FLASH;
        flash_sector_smp_storage = FLASH_ADR_SMP_PAIRING_2M_FLASH;

    #if (ACL_CENTRAL_SIMPLE_SDP_ENABLE)
        flash_sector_simple_sdp_att = FLASH_SDP_ATT_ADDRESS_2M_FLASH;
    #endif

        tlkapi_printf(APP_FLASH_INIT_LOG_EN, "[FLASH][INI] 2M Flash, MAC on %x\r\n", flash_sector_mac_address);
    }
#endif
#if (FLASH_P25Q32SU_SUPPORT_EN || FLASH_TH25Q32U_SUPPORT_EN) //4M
    else if (blc_flash_capacity == FLASH_SIZE_4M) {
        flash_sector_mac_address = CFG_ADR_MAC_4M_FLASH;
        flash_sector_calibration = CFG_ADR_CALIBRATION_4M_FLASH;
        flash_sector_smp_storage = FLASH_ADR_SMP_PAIRING_4M_FLASH;

    #if (ACL_CENTRAL_SIMPLE_SDP_ENABLE)
        flash_sector_simple_sdp_att = FLASH_SDP_ATT_ADDRESS_4M_FLASH;
    #endif

        tlkapi_printf(APP_FLASH_INIT_LOG_EN, "[FLASH][INI] 4M Flash, MAC on %x\r\n", flash_sector_mac_address);
    }
#endif
#if (FLASH_P25Q128L_SUPPORT_EN || FLASH_P25Q128H_SUPPORT_EN) //16M
    else if (blc_flash_capacity == FLASH_SIZE_16M) {
        flash_sector_mac_address = CFG_ADR_MAC_16M_FLASH;
        flash_sector_calibration = CFG_ADR_CALIBRATION_16M_FLASH;
        flash_sector_smp_storage = FLASH_ADR_SMP_PAIRING_16M_FLASH;

    #if (ACL_CENTRAL_SIMPLE_SDP_ENABLE)
        flash_sector_simple_sdp_att = FLASH_SDP_ATT_ADDRESS_16M_FLASH;
    #endif

        tlkapi_printf(APP_FLASH_INIT_LOG_EN, "[FLASH][INI] 16M Flash, MAC on  %x\r\n", flash_sector_mac_address);
    }
#endif
    else {
        /*This SDK do not support other flash size except what listed above
          If code stop here, please check your Flash */
        tlkapi_send_string_data(APP_FLASH_INIT_LOG_EN, "[FLASH][INI] flash size do not support !!!", &blc_flash_capacity, 1);
        while (1) {
#if (TLKAPI_DEBUG_ENABLE)
            tlkapi_debug_handler();
#endif
        }
    }
}

#if (MCU_CORE_TYPE == MCU_CORE_B91) || (MCU_CORE_TYPE == MCU_CORE_B92) || \
    (MCU_CORE_TYPE == MCU_CORE_TL721X) || (MCU_CORE_TYPE == MCU_CORE_TL321X) || \
    (MCU_CORE_TYPE == CHIP_TYPE_TL322X) || (MCU_CORE_TYPE == CHIP_TYPE_TL323X) || \
    (MCU_CORE_TYPE == MCU_CORE_TL521X)
/**
 * @brief      This function serves to update rf frequency offset.
 * @param[in]  velfrom - the calibration value from flash or otp.
 * @param[in]  addr - the frequency offset value address of flash or otp.
 * @return     1 - the frequency offset update, 0 - the frequency offset is not update.
 */
unsigned char user_calib_freq_offset(user_calib_from_e velfrom, unsigned int addr)
{
    unsigned char frequency_offset_value = 0xff;
    if (velfrom == USER_CALIB_FROM_FLASH) {
#if MCU_RUN_IN_NVM
        read_storage_to_ram(addr, 1, &frequency_offset_value);
#else
        flash_read_page(addr, 1, &frequency_offset_value);
#endif
    }
    if (0xff != frequency_offset_value) {
        /*<! BLE USED */
        blc_nvParam.cap_frqoffset_en    = 1;
        blc_nvParam.cap_frqoffset_value = frequency_offset_value;
        /*<! BLE USED END */
        rf_update_internal_cap(frequency_offset_value);
        tlkapi_printf(APP_FLASH_INIT_LOG_EN, "[FLASH][INI] user_calib_freq_offset value=0x%02X", frequency_offset_value);
        return 1;
    }
    tlkapi_printf(APP_FLASH_INIT_LOG_EN, "[FLASH][INI] user_calib_freq_offset value error\r\n");
    return 0;
}
#endif

#if ((MCU_CORE_TYPE == MCU_CORE_B91) || (MCU_CORE_TYPE == MCU_CORE_B92))
/**
 * @brief      This function serves to update the calibration value of rf rx dcoc.
 * @param[in]  velfrom - the calibration value from flash.
 * @param[in]  addr - the rf rx software calibration value address of flash.
 * @return        1 - the rx dcoc calibration value update, 0 - the rx dcoc calibration value is not update.
 */
unsigned short user_calib_rf_rx_dcoc(user_calib_from_e velfrom, unsigned int addr)
{
    unsigned short flash_iq_code = 0xffff;
    if (velfrom == USER_CALIB_FROM_FLASH) {
#if MCU_RUN_IN_NVM
        read_storage_to_ram(addr, 2, (unsigned char *)&flash_iq_code);
#else
        flash_read_page(addr, 2, (unsigned char *)&flash_iq_code);
#endif
    }

    if ((0xffff != flash_iq_code) &&
        (1 == (flash_iq_code & 0x0001)) &&
        (((flash_iq_code & 0x007e) >> 1) > 0) && (((flash_iq_code & 0x007e) >> 1) < 63) &&
        (((flash_iq_code & 0x1f80) >> 7) > 0) && (((flash_iq_code & 0x1f80) >> 7) < 63)) {
        tlkapi_printf(APP_FLASH_INIT_LOG_EN, "[FLASH][INI] user_calib_rf_rx_dcoc flash_iq_code=0x%04X\r\n", flash_iq_code);
        rf_update_rx_dcoc_calib_code(flash_iq_code);
        return 1;
    }
    tlkapi_printf(APP_FLASH_INIT_LOG_EN, "[FLASH][INI] user_calib_rf_rx_dcoc value error\r\n");
    return 0;
}
#endif //#if ((MCU_CORE_TYPE == MCU_CORE_B91) && (MCU_CORE_TYPE == MCU_CORE_B92))


#if (MCU_CORE_TYPE == MCU_CORE_B91)
/**
 * @brief      This function is used to calibrate ADC 1.2V vref.
 * @param[in]  velfrom - the calibration value from flash or otp.
 * @param[in]  addr - the calibration value address of flash or otp.
 * @return     1 - the calibration value update, 0 - the calibration value is not update.
 */
unsigned char user_calib_adc_vref(user_calib_from_e velfrom, unsigned int addr)
{
    /********************************************************************************************
    There have two kind of calibration value of GPIO sampling of ADC 1.2V vref in flash,and one calibration value of GPIO sampling in Efuse.
    Two kind of ADC calibration value in flash are one-point calibration and two-point calibration.
    The kind of ADC calibration value in efuse only is two-point calibration.
    The two-point calibration method will store two values, one is called gain and the other is offset.
    Priority of ADC calibration: two-point calibrate in flash > two-point calibrate  in efuse > one-point calibrate in flash > default of value(1175 mv)
    deviation of two-point calibrate  in flash:-11~7mv.
    deviation of two-point calibrate  in efuse:-9~24mv.
    deviation of one-point calibrate  in flash:-20~20mv.
    The above statistical results are obtained by testing only 19 9213A chips.
********************************************************************************************/
    unsigned char  adc_vref_calib_value[7] = {0};
    unsigned short gpio_calib_value        = 0;
    signed char    gpio_calib_value_offset = 0;
    tlkapi_printf(APP_FLASH_INIT_LOG_EN, "[FLASH][INI]user_calib_adc_vref\r\n");
    if (addr == 0) {
        /****** If flash check mid fail,use the Efuse calibration value ********/
        if (0 != efuse_get_adc_calib_value(&gpio_calib_value, &gpio_calib_value_offset)) {
            if ((gpio_calib_value > 1100) && (gpio_calib_value < 1300) && (gpio_calib_value_offset > -20) && (gpio_calib_value_offset < 43)) {
                adc_set_gpio_calib_vref(gpio_calib_value);
                adc_set_gpio_two_point_calib_offset(gpio_calib_value_offset);
                return 1;
            }
        }
    } else {
        if (velfrom == USER_CALIB_FROM_FLASH) {
#if MCU_RUN_IN_NVM
            read_storage_to_ram(addr, 7, adc_vref_calib_value);
#else
            flash_read_page(addr, 7, adc_vref_calib_value);
#endif
        }
        /****** Check the two-point gpio calibration value whether is exist ********/
        if ((adc_vref_calib_value[4] != 0xff) && (adc_vref_calib_value[4] <= 0x7f) && (((adc_vref_calib_value[6] << 8) + adc_vref_calib_value[5]) != 0xffff)) {
            /****** Method of calculating two-point gpio calibration Flash_gain and Flash_offset value: ********/
            /****** Vref = [(Seven_Byte << 8) + Six_Byte + 1000]mv ********/
            /****** offset = [Five_Byte - 20] mv ********/
            gpio_calib_value        = (adc_vref_calib_value[6] << 8) + adc_vref_calib_value[5] + 1000;
            gpio_calib_value_offset = adc_vref_calib_value[4] - 20;
            if ((gpio_calib_value > 1047) && (gpio_calib_value < 1300) && (gpio_calib_value_offset > -20) && (gpio_calib_value_offset < 107)) {
                adc_set_gpio_calib_vref(gpio_calib_value);
                adc_set_gpio_two_point_calib_offset(gpio_calib_value_offset);
                return 1;
            }
        } else {
            if (0 != efuse_get_adc_calib_value(&gpio_calib_value, &gpio_calib_value_offset)) {
                if ((gpio_calib_value > 1100) && (gpio_calib_value < 1300) && (gpio_calib_value_offset > -20) && (gpio_calib_value_offset < 43)) {
                    adc_set_gpio_calib_vref(gpio_calib_value);
                    adc_set_gpio_two_point_calib_offset(gpio_calib_value_offset);
                    return 1;
                }
            } else {
                /****** Method of calculating one-point calibration Flash_gpio_Vref value: ********/
                /****** Vref = [1175 +First_Byte-255+Second_Byte] mV = [920 + First_Byte + Second_Byte] mV ********/
                gpio_calib_value = 920 + adc_vref_calib_value[0] + adc_vref_calib_value[1];
                /****** Check the calibration value whether is correct ********/
                if ((gpio_calib_value > 1047) && (gpio_calib_value < 1300)) {
                    adc_set_gpio_calib_vref(gpio_calib_value);
                    return 1;
                }
            }
        }
    }
    return 0;
}
#endif // MCU_CORE_TYPE == MCU_CORE_B91

#if (MCU_CORE_TYPE == MCU_CORE_TL521X)

extern drv_api_status_e efuse_calib_sd_adc_vref(unsigned char calib_single_gpio_flag, unsigned char calib_vbat_flag, unsigned char calib_diff_gpio_flag);

/**
 * @brief      This function serves to set the calibration value of the the adc vref with valid range.
 * @param[in]  gain       - the gain value (valid range: [8000, 12000]).
 * @param[in]  offset     - the offset value (valid range: [-1000, 1000]).
 * @param[in]  calib_func - the calibration function to be called if values are valid.
 * @return     0 - calibration value set successfully, -1 - calibration value is invalid.
 */
int user_set_sd_adc_calib_value(unsigned short gain, signed short offset, void (*calib_func)(unsigned short, signed short))
{
    /**
     * The legal range of gain for both gpio and vbat in efuse is [8000,12000],
     * and the legal range of offset for both gpio and vbat is [-1000,1000].
     */
    if ((gain >= 8000) && (gain <= 12000) && (offset >= -1000) && (offset <= 1000)) {
        (*calib_func)(gain, offset);
        return 0;
    }
    return -1;
}


/**
 * @brief      This function serves to calibrate the sd adc vref from flash or efuse.
 *             If flash address is 0, calibrate all groups from efuse directly.
 *             Otherwise, read calibration values from flash first; for any group
 *             whose flash values are invalid, fall back to efuse values.
 * @param[in]  flash_addr - flash address of calibration values, or 0 to use efuse only.
 * @return     none.
 */
void user_calib_adc_vref(unsigned int flash_addr)
{
    /* 3 groups to calibrate: single-gpio / vbat / diff-gpio. */
    unsigned char need_efuse_single_gpio = 0;
    unsigned char need_efuse_vbat        = 0;
    unsigned char need_efuse_diff_gpio   = 0;

    if (flash_addr == 0) {
        /* No valid flash address: calibrate all 3 groups from efuse. */
        efuse_calib_sd_adc_vref(1, 1, 1);
        return;
    }

    /*
     * Flash layout (12 bytes = 3 groups x 4 bytes), each group stores:
     *   [gain: unsigned short][offset: signed short]
     *   [0..3]  single-gpio group
     *   [4..7]  vbat group
     *   [8..11] diff-gpio group
     */
    unsigned char flash_calib[12] = {0};
    flash_read_page(flash_addr, sizeof(flash_calib), flash_calib);

    /*
     * Apply each group's flash value only when it is within the legal range
     * (user_set_sd_adc_calib_value returns 0). Otherwise mark that group so
     * it can be recovered from efuse later.
     */
    if (user_set_sd_adc_calib_value(*(unsigned short *)(flash_calib + 0), *(signed short *)(flash_calib + 2), sd_adc_set_single_gpio_calib_vref) != 0) {
        need_efuse_single_gpio = 1;
    }
    if (user_set_sd_adc_calib_value(*(unsigned short *)(flash_calib + 4), *(signed short *)(flash_calib + 6), sd_adc_set_vbat_calib_vref) != 0) {
        need_efuse_vbat = 1;
    }
    if (user_set_sd_adc_calib_value(*(unsigned short *)(flash_calib + 8), *(signed short *)(flash_calib + 10), sd_adc_set_diff_gpio_calib_vref) != 0) {
        need_efuse_diff_gpio = 1;
    }

    /* Only fall back to efuse for the groups whose flash values were invalid. */
    if (need_efuse_single_gpio || need_efuse_vbat || need_efuse_diff_gpio) {
        efuse_calib_sd_adc_vref(need_efuse_single_gpio, need_efuse_vbat, need_efuse_diff_gpio);
    }
}
#endif

/**
 * @brief       load customized parameters (from Flash/EFUSE) when MCU power on or wake_up from deepSleep mode
 * @param[in]   none
 * @return      none
 */
void blc_app_loadCustomizedParameters_normal(void)
{
// Check if flash sector for calibration is valid
#if  (MCU_CORE_TYPE == MCU_CORE_TL721X)
   otp_calib_adc_vref();
#endif

#if  (MCU_CORE_TYPE == MCU_CORE_TL321X)
    efuse_calib_adc_vref();
#endif
#if (MCU_CORE_TYPE == MCU_CORE_TL322X)
    /******get sar adc calibration value from EFUSE********/
    extern drv_api_status_e efuse_calib_sar0_gpio_vref(void);
    extern drv_api_status_e efuse_calib_sar0_vbat_vref(void);
    extern drv_api_status_e efuse_calib_sar1_gpio_vref(void);
    efuse_calib_sar0_gpio_vref();
    efuse_calib_sar0_vbat_vref();
    efuse_calib_sar1_gpio_vref();
    /******get sd_adc calibration value from EFUSE********/
    extern drv_api_status_e efuse_calib_sd_adc_vref(void);
    efuse_calib_sd_adc_vref();

    pm_efuse_calib_ret_ldo_voltage();

#endif

#if (MCU_CORE_TYPE == MCU_CORE_TL323X)
    /******get sd_adc calibration value from EFUSE********/
    extern drv_api_status_e efuse_calib_sd_adc_vref(void);
    efuse_calib_sd_adc_vref();

    pm_efuse_calib_vdd1v8_voltage();
#endif

#if (MCU_CORE_TYPE == MCU_CORE_TL521X)
    user_calib_adc_vref((flash_sector_calibration + CALIB_OFFSET_ADC_VREF));
#endif

    // Check if flash sector for calibration is valid
    if (flash_sector_calibration) {
#if (MCU_CORE_TYPE == MCU_CORE_B91) || (MCU_CORE_TYPE == MCU_CORE_B92) || \
    (MCU_CORE_TYPE == MCU_CORE_TL721X) || (MCU_CORE_TYPE == MCU_CORE_TL321X) || \
    (MCU_CORE_TYPE == CHIP_TYPE_TL322X) || (MCU_CORE_TYPE == CHIP_TYPE_TL323X) || \
    (MCU_CORE_TYPE == MCU_CORE_TL521X)
        // Load RF frequency offset calibration
        user_calib_freq_offset(USER_CALIB_FROM_FLASH, (flash_sector_calibration + CALIB_OFFSET_CAP_INFO));
#endif
#if (MCU_CORE_TYPE == MCU_CORE_B91)
        // Load ADC VREF calibration
        user_calib_adc_vref(USER_CALIB_FROM_FLASH, (flash_sector_calibration + CALIB_OFFSET_ADC_VREF));
        // Load RF RX DCOC calibration
        user_calib_rf_rx_dcoc(USER_CALIB_FROM_FLASH, (flash_sector_calibration + CALIB_OFFSET_RF_RX_DCOC_CALI_VALUE));
#elif (MCU_CORE_TYPE == MCU_CORE_B92)
        // Load RF RX DCOC calibration
        user_calib_rf_rx_dcoc(USER_CALIB_FROM_FLASH, (flash_sector_calibration + CALIB_OFFSET_RF_RX_DCOC_CALI_VALUE));
#endif
    }
}

/**
 * @brief       load customized parameters (from SRAM) MCU wake_up from deepSleep_retention mode
 * @param[in]   none
 * @return      none
 */
_attribute_ram_code_ void blc_app_loadCustomizedParameters_deepRetn(void)
{
    if (blc_nvParam.cap_frqoffset_en) {
        rf_update_internal_cap(blc_nvParam.cap_frqoffset_value);
    }
}

/*
 *B91:  VVWWXX 775FD8 YYZZ
 *B92:  VVWWXX B4CF3C YYZZ

 * public_mac:
 *              B91 : VVWWXX 775FD8
 *              B92 : VVWWXX B4CF3C
 *
 * random_static_mac: VVWWXXYYZZ C0
 */
/**
 * @brief       This function is used to initialize the MAC address
 * @param[in]   flash_addr - flash address for MAC address
 * @param[in]   mac_public - public address
 * @param[in]   mac_random_static - random static MAC address
 * @return      none
 */
_attribute_no_inline_ void blc_initMacAddress(int flash_addr, u8 *mac_public, u8 *mac_random_static)
{
    if (flash_sector_mac_address == 0) {
        return;
    }
#ifdef ENHANCED_RANDOM_STATIC_ADDRESS_SUPPORT_EN
    u8  mac_read[9] = {0};

#if MCU_RUN_IN_NVM
    read_storage_to_ram(flash_addr, 9, mac_read);
#else
    flash_read_page(flash_addr, 9, mac_read);
#endif

    u8 value_rand[6];
    generateRandomNum(6, value_rand);

#if MCU_RUN_IN_NVM
    u8 ff_six_byte[6] = {0};
#else
    u8 ff_six_byte[6] = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff};
#endif
    if (memcmp(mac_read, ff_six_byte, 6)) { //read MAC address on flash success
        memcpy(mac_public, mac_read, 6);    //copy public address from flash
    } else {                                    //no MAC address on flash

#if (BUILT_IN_MAC_ON_DEVICE)
        if (get_device_mac_address(mac_read, 6)) //read device MAC address
        {
            memcpy(mac_public, mac_read, 6);    //copy public address from device
        } else
#endif
        {
            mac_public[0] = value_rand[0];
            mac_public[1] = value_rand[1];
            mac_public[2] = value_rand[2];

            /* company id */
            mac_public[3] = U32_BYTE0(PDA_COMPANY_ID);
            mac_public[4] = U32_BYTE1(PDA_COMPANY_ID);
            mac_public[5] = U32_BYTE2(PDA_COMPANY_ID);

#if MCU_RUN_IN_FLASH
            if(flash_prot_op_cb){
                flash_prot_op_cb(FLASH_OP_EVT_APP_WRITE_MAC_ADDR_BEGIN, flash_addr, flash_addr + 6);
            }
#endif

#if MCU_RUN_IN_NVM
            write_storage_from_ram(flash_addr, 6, (unsigned int*)mac_public); //store public address on flash for future use
#else
            flash_write_page(flash_addr, 6, mac_public); //store public address on flash for future use
#endif

#if MCU_RUN_IN_FLASH
            if(flash_prot_op_cb){
                flash_prot_op_cb(FLASH_OP_EVT_APP_WRITE_MAC_ADDR_END, flash_addr, flash_addr + 6);
            }
#endif
        }
    }


    mac_random_static[0] = mac_public[0];
    mac_random_static[1] = mac_public[1];
    mac_random_static[2] = mac_public[2];

    int write_rand_3B_flag = 0;
    if (memcmp(mac_read + 6, ff_six_byte, 3)) {
        memcpy( (u8 *)(mac_random_static + 3), (u8 *)(mac_read + 6), 3);
    } else {
        mac_random_static[3] = value_rand[3];
        mac_random_static[4] = value_rand[4];
        mac_random_static[5] = value_rand[5];
        write_rand_3B_flag = 1;
    }

    /*!
     * Some chips support a 3-byte random part, others only a 2-byte one.
     * For the chips supporting 3 bytes, the two MSBs of the last byte are
     * forced to "11" (static random address requirement) via 0xC0;
     * for the others, the last byte is fixed to 0xC0.
     */
#ifdef ENHANCED_RANDOM_STATIC_ADDRESS_SUPPORT_EN
    mac_random_static[5] |= 0xC0; //for random static
#else
    mac_random_static[5] = 0xC0; //for random static
#endif

    if (write_rand_3B_flag) {

#if MCU_RUN_IN_FLASH
        if(flash_prot_op_cb){
            flash_prot_op_cb(FLASH_OP_EVT_APP_WRITE_MAC_ADDR_BEGIN, flash_addr + 6, flash_addr + 8);
        }
#endif

#if MCU_RUN_IN_NVM
        write_storage_from_ram(flash_addr + 6, 3, (unsigned int*)(mac_random_static + 3)); //store random address on flash for future use
#else
        flash_write_page(flash_addr + 6, 3, (u8 *)(mac_random_static + 3)); //store random address on flash for future use
#endif
        
#if MCU_RUN_IN_FLASH
        if(flash_prot_op_cb){
            flash_prot_op_cb(FLASH_OP_EVT_APP_WRITE_MAC_ADDR_END, flash_addr + 6, flash_addr + 8);
        }
#endif
    }
    #else
    
    int rand_mac_byte3_4_read_OK = 0;

    u8  mac_read[8];

#if MCU_RUN_IN_NVM
    read_storage_to_ram(flash_addr, 8, mac_read);
#else
    flash_read_page(flash_addr, 8, mac_read);
#endif

    u8 value_rand[5];
    generateRandomNum(5, value_rand);

#if MCU_RUN_IN_NVM
    u8 ff_six_byte[6] = {0};
#else
    u8 ff_six_byte[6] = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff};
#endif
    if (memcmp(mac_read, ff_six_byte, 6)) { //read MAC address on flash success
        memcpy(mac_public, mac_read, 6);    //copy public address from flash

        if (mac_read[6] != 0xFF && mac_read[7] != 0xFF) {
            mac_random_static[3]     = mac_read[6];
            mac_random_static[4]     = mac_read[7];
            rand_mac_byte3_4_read_OK = 1;
        }
    } else {                                    //no MAC address on flash

#if (BUILT_IN_MAC_ON_DEVICE)
        if (get_device_mac_address(mac_read, 8)) //read device MAC address
        {
            memcpy(mac_public, mac_read, 6);    //copy public address from device

            mac_random_static[3]     = mac_read[6];
            mac_random_static[4]     = mac_read[7];
            rand_mac_byte3_4_read_OK = 1;
        } else
#endif
        {
            mac_public[0] = value_rand[0];
            mac_public[1] = value_rand[1];
            mac_public[2] = value_rand[2];

            /* company id */
            mac_public[3] = U32_BYTE0(PDA_COMPANY_ID);
            mac_public[4] = U32_BYTE1(PDA_COMPANY_ID);
            mac_public[5] = U32_BYTE2(PDA_COMPANY_ID);

#if MCU_RUN_IN_FLASH
            if(flash_prot_op_cb){
                flash_prot_op_cb(FLASH_OP_EVT_APP_WRITE_MAC_ADDR_BEGIN, flash_addr, flash_addr + 6);
            }
#endif

#if MCU_RUN_IN_NVM
            write_storage_from_ram(flash_addr, 6, (unsigned int*)mac_public); //store public address on flash for future use
#else
            flash_write_page(flash_addr, 6, mac_public); //store public address on flash for future use
#endif

#if MCU_RUN_IN_FLASH
            if(flash_prot_op_cb){
                flash_prot_op_cb(FLASH_OP_EVT_APP_WRITE_MAC_ADDR_END, flash_addr, flash_addr + 6);
            }
#endif
        }
    }


    mac_random_static[0] = mac_public[0];
    mac_random_static[1] = mac_public[1];
    mac_random_static[2] = mac_public[2];
    mac_random_static[5] = 0xC0; //for random static

    if (!rand_mac_byte3_4_read_OK) {
        mac_random_static[3] = value_rand[3];
        mac_random_static[4] = value_rand[4];

#if MCU_RUN_IN_FLASH
        if(flash_prot_op_cb){
            flash_prot_op_cb(FLASH_OP_EVT_APP_WRITE_MAC_ADDR_BEGIN, flash_addr + 6, flash_addr + 8);
        }
#endif

#if MCU_RUN_IN_NVM
        write_storage_from_ram(flash_addr + 6, 2, (unsigned int*)(mac_random_static + 3)); //store random address on flash for future use
#else
        flash_write_page(flash_addr + 6, 2, (u8 *)(mac_random_static + 3)); //store random address on flash for future use
#endif
        
#if MCU_RUN_IN_FLASH
        if(flash_prot_op_cb){
            flash_prot_op_cb(FLASH_OP_EVT_APP_WRITE_MAC_ADDR_END, flash_addr + 6, flash_addr + 8);
        }
#endif
    }

    #endif
}
