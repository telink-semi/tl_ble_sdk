/********************************************************************************************************
 * @file    flash.h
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

/**
 * @attention  The erase/write endurance of both the flash data area and the status registers is 100,000 cycles,
 *             and read operations do not affect the endurance. For applications that frequently update data,
 *             please adopt a wear-leveling strategy to avoid a single area exceeding the endurance limit.
 */
#pragma once

#include "compiler.h"


#define PAGE_SIZE       256
#define PAGE_SIZE_OTP   256

#define RAM_ADDR_BASE       0x840000

#ifndef STACK_SIZE_FOR_FLASH_DATA
    #define STACK_SIZE_FOR_FLASH_DATA       32
#endif

/**
 * @brief     flash mid definition
 */
typedef enum{
    MID114485   =   0x114485,//P25D09U
    MID1151CD   =   0x1151cd,//TH25D10UB
    MID1360C8   =   0x1360c8,//GD25LD40EGEG
    MID1371CD   =   0x1371cd,//TH25D40UC
    MID1471CD   =   0x1471cd,//TH25Q80U
}flash_mid_e;

/**
 * @brief     flash command definition
 */
enum{
    //common cmd
    FLASH_WRITE_CMD                     =   0x02,
    FLASH_READ_CMD                      =   0x03,
    FLASH_WRITE_SECURITY_REGISTERS_CMD  =   0x42,
    FLASH_READ_SECURITY_REGISTERS_CMD   =   0x48,

    FLASH_SECT_ERASE_CMD                =   0x20,
    FLASH_32K_BLOCK_ERASE_CMD           =   0x52,
    FLASH_64K_BLOCK_ERASE_CMD           =   0xD8,
    FLASH_ERASE_SECURITY_REGISTERS_CMD  =   0x44,

    FLASH_READ_UID_CMD_GD_PUYA_ZB_TH    =   0x4B,   //Flash Type = GD/PUYA/ZB/TH
    FLASH_READ_UID_CMD_XTX              =   0x5A,   //Flash Type = XTX

    FLASH_GET_JEDEC_ID                  =   0x9F,

    //special cmd
    FLASH_WRITE_STATUS_CMD_LOWBYTE      =   0x01,
    FLASH_WRITE_STATUS_CMD_HIGHBYTE     =   0x31,    // for write status register-1;
    FLASH_WRITE_CONFIGURE_CMD_1         =   0x31,
    FLASH_WRITE_CONFIGURE_CMD_2         =   0x11,    // for write configure register;

    FLASH_READ_STATUS_CMD_LOWBYTE       =   0x05,
    FLASH_READ_STATUS_CMD_HIGHBYTE      =   0x35,
    FLASH_READ_CONFIGURE_CMD            =   0x15,

    FLASH_WRITE_DISABLE_CMD             =   0x04,
    FLASH_WRITE_ENABLE_CMD              =   0x06,

    FLASH_WRITE_DEEP_CMD                =   0xb9,
    FLASH_WRITE_RELEASE_CMD             =   0xab,
};

/**
 * @brief     flash status type definition
 */
typedef enum{
    FLASH_TYPE_8BIT_STATUS              = 0,
    FLASH_TYPE_16BIT_STATUS_ONE_CMD     = 1,
    FLASH_TYPE_16BIT_STATUS_TWO_CMD     = 2,
}flash_status_typedef_e;

/**
 * @brief     flash vendor and technology definition
 */
typedef enum{
    FLASH_ETOX_ZB       = 0x0100325E,   // 325E     bit[24]:ETOX: Byte Program Time != Page Programming Time
    FLASH_ETOX_GD       = 0x010060C8,   // 60C8/4051
    FLASH_SONOS_PUYA    = 0x02006085,   // 6085     bit[25]:SONOS:Byte Program Time == Page Programming Time
    FLASH_SONOS_TH      = 0x020060EB,   // 60EB
    FLASH_SST_TH        = 0x040060CD,   // 60CD     bit[26]:SST:  Byte Program Time != Page Programming Time
    FLASH_NORD_TH       = 0x100070CD,   // 70CD/71CD/51CD        bit[27]=1:NORD: Byte Program Time != Page Programming Time
}flash_vendor_e;

/**
 * @brief   flash capacity definition
 *          Call flash_read_mid function to get the size of flash capacity.
 *          Example is as follows:
 *          unsigned int mid = flash_read_mid();
 *          The value of (mid&0x00ff0000)>>16 reflects flash capacity.
 */
typedef enum {
    FLASH_SIZE_64K     = 0x10,
    FLASH_SIZE_128K    = 0x11,
    FLASH_SIZE_256K    = 0x12,
    FLASH_SIZE_512K    = 0x13,
    FLASH_SIZE_1M      = 0x14,
    FLASH_SIZE_2M      = 0x15,
    FLASH_SIZE_4M      = 0x16,
    FLASH_SIZE_8M      = 0x17,
} flash_capacity_e;

/**
 * @brief   flash voltage definition(when VDD_F voltage with no load).
 */
typedef enum {
    FLASH_VOLTAGE_2V25     = 0x07,
    FLASH_VOLTAGE_2V2      = 0x06,
    FLASH_VOLTAGE_2V15     = 0x05,
    FLASH_VOLTAGE_2V1      = 0x04,
    FLASH_VOLTAGE_2V05     = 0x03,
    FLASH_VOLTAGE_2V0      = 0x02,
    FLASH_VOLTAGE_1V95     = 0x01,
    FLASH_VOLTAGE_1V9      = 0x00,

} Flash_VoltageDef;

typedef void (*flash_handler_t)(unsigned long, unsigned long, unsigned char*);
typedef unsigned char (*flash_read_check_handler_t)(unsigned long, unsigned long, unsigned char *);
extern _attribute_data_retention_sec_ flash_handler_t flash_read_page;
extern _attribute_data_retention_sec_ flash_handler_t flash_write_page;
extern _attribute_data_retention_sec_ flash_handler_t            flash_write_page_encrypt;
extern _attribute_data_retention_sec_ flash_read_check_handler_t flash_read_page_decrypt_check;
typedef void (*flash_erase_handler_t)(unsigned long);
extern _attribute_data_retention_sec_ flash_erase_handler_t      flash_erase_by_sector;

/*******************************************************************************************************************
 *                                              Primary interface
 ******************************************************************************************************************/

/**
 * @brief       This function serve to change the read function and write function.
 * @param[in]   read    - the read function.
 * @param[in]   write   - the write function.
 * @none
 */
static inline void flash_change_rw_func(flash_handler_t read, flash_handler_t write)
{
    flash_read_page = read;
    flash_write_page = write;
}

/**
 * @brief       This function serves to set priority threshold. When the interrupt priority is greater than
 *              the maximum of the current interrupt threshold and the given interrupt threshold, flash process will disturb by interrupt.
 * @param[in]   preempt_en  - 1 can disturb by interrupt, 0 can disturb by interrupt.
 * @param[in]   threshold   - priority Threshold.
 * @return      none.
 * @note
 *              -# The correlation between flash_plic_preempt_config() and the flash functions that call sub-functions (all declared in flash_base.h) is as follows:
 *                  - When preempt_en = 1 and interrupt nesting is enabled (plic_preempt_feature_en):
 *                      - During the flash functions execution, the threshold of the PLIC is set to the maximum of the threshold before calling the interface and the given threshold value. \n
 *                        This means that when the external interrupt priority is greater than this maximum value, the execution of the flash function is disturbed by this interrupt.
 *                      - machine timer and software interrupt will definitely interrupt the flash functions execution, they are not controlled by the plic interrupt threshold
 *                  - In other cases(preempt_en = 0 or plic_preempt_feature_en = 0), global interrupts (including machine timer and software interrupt) will be turned off during the execution of the flash functions and will be restored when the flash functions exits.
 *              -# If the flash operation may be interrupted by an interrupt, it is necessary to ensure that the interrupt handling function and the function it calls must be in the RAM code. 
 */
void flash_plic_preempt_config(unsigned char preempt_en, unsigned char threshold);

/**
 * @brief       This function serves to erase a sector.
 * @param[in]   addr    - the start address of the sector needs to erase.
 * @return      none.
 * @note        Attention: The block erase takes a long time, please pay attention to feeding the dog in advance.
 *              The maximum block erase time is listed at the beginning of this document and is available for viewing.
 *
 *              Attention: Before calling the FLASH function, please check the power supply voltage of the chip.
 *              Only if the detected voltage is greater than the safe voltage value, the FLASH function can be called.
 *              Taking into account the factors such as power supply fluctuations, the safe voltage value needs to be greater
 *              than the minimum chip operating voltage. For the specific value, please make a reasonable setting according
 *              to the specific application and hardware circuit.
 *
 *              Risk description: When the chip power supply voltage is relatively low, due to the unstable power supply,
 *              there may be a risk of error in the operation of the flash (especially for the write and erase operations.
 *              If an abnormality occurs, the firmware and user data may be rewritten, resulting in the final Product failure)
 *
 *              Attention: The erase/write endurance of the flash data area is 100,000 cycles, and read operations do not affect the endurance.
 *              For applications that frequently update data, please adopt a wear-leveling strategy to avoid a single area exceeding the endurance limit.
 */
_attribute_text_sec_ void flash_erase_sector(unsigned long addr);

/**
 * @brief       This function serves to erase a block of 32k.
 * @param[in]   addr    - must be 0 or a multiple of 0x8000.
 * @return      none.
 * @note        Attention: The block erase takes a long time, please pay attention to feeding the dog in advance.
 *              The maximum block erase time is listed at the beginning of this document and is available for viewing.
 *
 *              Attention: Before calling the FLASH function, please check the power supply voltage of the chip.
 *              Only if the detected voltage is greater than the safe voltage value, the FLASH function can be called.
 *              Taking into account the factors such as power supply fluctuations, the safe voltage value needs to be greater
 *              than the minimum chip operating voltage. For the specific value, please make a reasonable setting according
 *              to the specific application and hardware circuit.
 *
 *              Risk description: When the chip power supply voltage is relatively low, due to the unstable power supply,
 *              there may be a risk of error in the operation of the flash (especially for the write and erase operations.
 *              If an abnormality occurs, the firmware and user data may be rewritten, resulting in the final Product failure)
 *
 *              Attention: The erase/write endurance of the flash data area is 100,000 cycles, and read operations do not affect the endurance.
 *              For applications that frequently update data, please adopt a wear-leveling strategy to avoid a single area exceeding the endurance limit.
 */
_attribute_text_sec_ void flash_erase_block_32k(unsigned long addr);

/**
 * @brief       This function serves to erase a block of 64k.
 * @param[in]   addr    - must be 0 or a multiple of 0x10000.
 * @return      none.
 * @note        Attention: The block erase takes a long time, please pay attention to feeding the dog in advance.
 *              The maximum block erase time is listed at the beginning of this document and is available for viewing.
 *
 *              Attention: Before calling the FLASH function, please check the power supply voltage of the chip.
 *              Only if the detected voltage is greater than the safe voltage value, the FLASH function can be called.
 *              Taking into account the factors such as power supply fluctuations, the safe voltage value needs to be greater
 *              than the minimum chip operating voltage. For the specific value, please make a reasonable setting according
 *              to the specific application and hardware circuit.
 *
 *              Risk description: When the chip power supply voltage is relatively low, due to the unstable power supply,
 *              there may be a risk of error in the operation of the flash (especially for the write and erase operations.
 *              If an abnormality occurs, the firmware and user data may be rewritten, resulting in the final Product failure)
 *
 *              Attention: The erase/write endurance of the flash data area is 100,000 cycles, and read operations do not affect the endurance.
 *              For applications that frequently update data, please adopt a wear-leveling strategy to avoid a single area exceeding the endurance limit.
 */
_attribute_text_sec_ void flash_erase_block_64k(unsigned long addr);

/**
 * @brief       This function reads the content from a page to the buf.
 * @param[in]   addr    - the start address of the page.
 * @param[in]   len     - the length(in byte) of content needs to read out from the page.
 * @param[out]  buf     - the start address of the buffer.
 * @return      none.
 * @note        Attention: Before calling the FLASH function, please check the power supply voltage of the chip.
 *              Only if the detected voltage is greater than the safe voltage value, the FLASH function can be called.
 *              Taking into account the factors such as power supply fluctuations, the safe voltage value needs to be greater
 *              than the minimum chip operating voltage. For the specific value, please make a reasonable setting according
 *              to the specific application and hardware circuit.
 *
 *              Risk description: When the chip power supply voltage is relatively low, due to the unstable power supply,
 *              there may be a risk of error in the operation of the flash (especially for the write and erase operations.
 *              If an abnormality occurs, the firmware and user data may be rewritten, resulting in the final Product failure)
 */
_attribute_text_sec_ void flash_read_data(unsigned long addr, unsigned long len, unsigned char *buf);

/**
 * @brief       This function serves to decrypt the read data from the flash at the specified address and compare it with the plain text in dual read mode.
 * @param[in]   addr        - slave base address + the access address of flash.The base address of device0 is 0.
 *                          If there are multiple devices, the base address of other devices is determined by the mspi_slave_device_addr_space_config() function.
 * @param[in]   plain_len   - the length(in byte, must be above 0) of content needs to read out from the page.
 * @param[out]  plain_buf   - the start address of the plain buffer(ram address).
 * @return      0: check pass; 1: check fail.
 * @note        cmd:1x, addr:1x, data:2x, dummy:8
 *              Attention: Before calling the FLASH function, please check the power supply voltage of the chip.
 *              Only if the detected voltage is greater than the safe voltage value, the FLASH function can be called.
 *              Taking into account the factors such as power supply fluctuations, the safe voltage value needs to be greater
 *              than the minimum chip operating voltage. For the specific value, please make a reasonable setting according
 *              to the specific application and hardware circuit.
 *
 *              Risk description: When the chip power supply voltage is relatively low, due to the unstable power supply,
 *              there may be a risk of error in the operation of the flash (especially for the write and erase operations.
 *              If an abnormality occurs, the firmware and user data may be rewritten, resulting in the final Product failure)
 */
_attribute_text_sec_ unsigned char flash_read_decrypt_check(unsigned long addr, unsigned long plain_len, unsigned char *plain_buf);

/**
 * @brief       This function writes the buffer's content to the flash.
 * @param[in]   addr    - the start address of the area.
 * @param[in]   len     - the length(in byte) of content needs to write into the flash.
 * @param[in]   buf     - the start address of the content needs to write into.
 * @return      none.
 * @note        the function support cross-page writing,which means the len of buf can bigger than 256.
 *
 *              Attention: Before calling the FLASH function, please check the power supply voltage of the chip.
 *              Only if the detected voltage is greater than the safe voltage value, the FLASH function can be called.
 *              Taking into account the factors such as power supply fluctuations, the safe voltage value needs to be greater
 *              than the minimum chip operating voltage. For the specific value, please make a reasonable setting according
 *              to the specific application and hardware circuit.
 *
 *              Risk description: When the chip power supply voltage is relatively low, due to the unstable power supply,
 *              there may be a risk of error in the operation of the flash (especially for the write and erase operations.
 *              If an abnormality occurs, the firmware and user data may be rewritten, resulting in the final Product failure)
 *
 *              Attention: The erase/write endurance of the flash data area is 100,000 cycles, and read operations do not affect the endurance.
 *              For applications that frequently update data, please adopt a wear-leveling strategy to avoid a single area exceeding the endurance limit.
 */
_attribute_text_sec_ void flash_page_program(unsigned long addr, unsigned long len, unsigned char *buf);

/**
 * @brief       This function writes the buffer's content to the flash with single mode in encrypt mode.It is necessary to confirm whether this area
 *              has been erased before writing. If not, you need to erase and then write, otherwise the write may be unsuccessful
 *              and the data will become the wrong value. Note that when erasing, the minimum is erased by sector (4k bytes).
 *              Do not erase the useful information in other locations of the sector during erasing.
 * @param[in]   addr    - slave base address + the access address of flash.The base address of device0 is 0.
 *                      If there are multiple devices, the base address of other devices is determined by the mspi_slave_device_addr_space_config() function.
 * @param[in]   len     - the length(in byte, must be above 0) of content needs to write into the flash.
 * @param[in]   buf     - the start address of the content needs to write into(ram address).
 * @return      none.
 * @note        cmd:1x, addr:1x, data:1x
 *              the function support cross-page writing,which means the len of buf can bigger than 256.
 *
 *              Attention: Before calling the FLASH function, please check the power supply voltage of the chip.
 *              Only if the detected voltage is greater than the safe voltage value, the FLASH function can be called.
 *              Taking into account the factors such as power supply fluctuations, the safe voltage value needs to be greater
 *              than the minimum chip operating voltage. For the specific value, please make a reasonable setting according
 *              to the specific application and hardware circuit.
 *
 *              Risk description: When the chip power supply voltage is relatively low, due to the unstable power supply,
 *              there may be a risk of error in the operation of the flash (especially for the write and erase operations.
 *              If an abnormality occurs, the firmware and user data may be rewritten, resulting in the final Product failure)
 */
_attribute_text_sec_ void flash_page_program_encrypt(unsigned long addr, unsigned long len, unsigned char *buf);
/**
 * @brief       This function serves to read UID of flash.Before reading UID of flash, you must read MID of flash.
 *              and then you can look up the related table to select the idcmd and read UID of flash.
 * @param[in]   idcmd   - different flash vendor have different read-uid command. E.g: GD/PUYA:0x4B; XTX: 0x5A
 * @param[in]   buf     - store UID of flash.
 * @return      none.
 * @note        Attention: Before calling the FLASH function, please check the power supply voltage of the chip.
 *              Only if the detected voltage is greater than the safe voltage value, the FLASH function can be called.
 *              Taking into account the factors such as power supply fluctuations, the safe voltage value needs to be greater
 *              than the minimum chip operating voltage. For the specific value, please make a reasonable setting according
 *              to the specific application and hardware circuit.
 *
 *              Risk description: When the chip power supply voltage is relatively low, due to the unstable power supply,
 *              there may be a risk of error in the operation of the flash (especially for the write and erase operations.
 *              If an abnormality occurs, the firmware and user data may be rewritten, resulting in the final Product failure)
 */
_attribute_text_sec_ void flash_read_uid(unsigned char idcmd, unsigned char *buf);

/*******************************************************************************************************************
 *                                              Secondary interface
 ******************************************************************************************************************/
/**
 * @brief       This function serves to get flash vendor.
 * @param[in]   none.
 * @return      0 - err, other - flash vendor.
 */
unsigned int flash_get_vendor(unsigned int flash_mid);

/**
 * @brief       This function serves to get flash capacity.
 * @param[in]   flash_mid - MID of the flash(4 bytes).
 * @return      flash capacity.
 */
flash_capacity_e flash_get_capacity(unsigned int flash_mid);
