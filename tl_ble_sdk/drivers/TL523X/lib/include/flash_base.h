/********************************************************************************************************
 * @file    flash_base.h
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
#ifndef FLASH_BASE_H_
#define FLASH_BASE_H_

#include "compiler.h"
#include "flash.h"
#include "spi_i.h"
/**
 * @brief       This function reads or write the content from a page to the buf.
 * @param[in]   cmd         - the data fmt and cmd.
 * @param[in]   addr        - the access address of flash.
 * @param[in]   addr_en     - whether need to send an address.
 * @param[in]   dummy_cnt   - the length(in byte) of dummy.
 * @param[out]  data        - the start address of the buffer.
 * @param[in]   data_len    - the length(in byte, must be above 0) of content needs to read out from the page.
 * @param[in]   is_encrypt  - Encryption/decryption control
 *                              - 1: encrypt when write, decrypt when read
 *                              - 0: no encrypt when write, no decrypt when read
 * @param[in]   mspi_wr     - Reading and writing to choose.
 * @return      none.
 * @note       _always_inline : make it harder to crack encrypted data, so this interface is not allowed to be modified.
 */
_attribute_ram_code_sec_ void flash_mspi_wr_ram(unsigned char cmd, unsigned long addr, unsigned char addr_en, unsigned char dummy_cnt, unsigned char *data, unsigned long data_len, unsigned char is_encrypt, mspi_func_e mspi_wr);

/**
 * @brief       This function reads the content from a page to the buf.
 * @param[in]   cmd         - the data fmt and cmd.
 * @param[in]   addr        - the access address of flash.
 * @param[in]   addr_en     - whether need to send an address.
 * @param[in]   dummy_cnt   - the length(in byte) of dummy.
 * @param[out]  data        - the start address of the buffer.
 * @param[in]   data_len    - the length(in byte, must be above 0) of content needs to read out from the page.
 * @return      none.
 */
_attribute_ram_code_sec_noinline_ void flash_mspi_read_ram(unsigned char cmd, unsigned long addr, unsigned char addr_en, unsigned char dummy_cnt, unsigned char *data, unsigned long data_len);

/**
 * @brief       This function serves to read and decrypt data from the flash at the specified address in dual read mode.
 * @param[in]   addr            - the start address of the page.
 * @param[out]  data            - the start address of the buffer.
 * @param[in]   data_len        - the length(in byte) of content needs to read out from the page.
 * @return      none.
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
_attribute_text_sec_ void flash_read_data_decrypt(unsigned long addr, unsigned long len, unsigned char *buf);
/**
 * @brief       This function serves to write write data to flash(include erase,write status).
 * @param[in]   cmd     - the flash cmd and mspi control.
 * @param[in]   addr    - slave base address + the access address of flash.The base address of device0 is 0.
 *                      If there are multiple devices, the base address of other devices is determined by the mspi_slave_device_addr_space_config() function.
 * @param[in]   addr_en     - whether need to send an address.
 * @param[in]   data    - the buffer which stored the data you want to write to flash.
 * @param[in]   data_len- the byte length you want to write.
 * @return      none.
 */
_attribute_ram_code_sec_noinline_ void flash_mspi_write_ram(unsigned char cmd, unsigned long addr, unsigned char addr_en, unsigned char *data, unsigned long data_len);

/**
 * @brief       This function serves to write write data to flash(include erase,write status) in encrypt mode.
 * @param[in]   cmd     - the flash cmd and mspi control.
 * @param[in]   addr    - slave base address + the access address of flash.The base address of device0 is 0.
 *                      If there are multiple devices, the base address of other devices is determined by the mspi_slave_device_addr_space_config() function.
 * @param[in]   addr_en     - whether need to send an address.
 * @param[in]   data    - the buffer which stored the data you want to write to flash.
 * @param[in]   data_len- the byte length you want to write.
 * @return      none.
 */
_attribute_ram_code_sec_noinline_ void flash_mspi_write_encrypt_ram(unsigned char cmd, unsigned long addr, unsigned char addr_en, unsigned char *data, unsigned long data_len);

/**
 * @brief       This function serves to decrypt the read data from the flash at the specified address and compare it with the plain text in dual read mode.
 * @param[in]   cmd     - the data fmt and cmd.
 * @param[in]   addr    - slave base address + the access address of flash.The base address of device0 is 0.
 *                      If there are multiple devices, the base address of other devices is determined by the mspi_slave_device_addr_space_config() function.
 * @param[out]  data    - the start address of the plain buffer.
 * @param[in]   data_len- the length(in byte) of content needs to read out from the page.
 * @return      0: check pass; 1: check fail.
 * @note        the purpose the interface is all in ramcode : make it harder to crack encrypted data, so this interface is not allowed to be modified.
 */
_attribute_ram_code_sec_noinline_ unsigned char flash_mspi_read_decrypt_check_ram(unsigned int cmd, unsigned long addr, unsigned char *data, unsigned long data_len);
#endif
