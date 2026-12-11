/********************************************************************************************************
 * @file    flash_common.c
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
#include "flash_common.h"

/**
 *  If you add a new flash, you need to check the following location and add the corresponding flash model:
    #1 need to add flash_midxxx.c and flash_midxxx.h to the driver/flash directory, and introduce the header file flash_midxxx.h into flash_type.h.
    #2 need to add the corresponding mid to flash_mid_e in flash.h to check if Flash_CapacityDef contains the size of the added flash.
    #3 Check that flash_get_vendor() in flash.c and flash_vendor_e in flash.h already contain the added flash model.
    #4 need to add the corresponding mid in flash_support_mid[], and the Flash Type/uid CMD/MID/Company/Sector Erase Time(MAX) in the following table.
    #5 need to add a flash test area of corresponding size in Test_Demo/app_flash_test.c.
    #6 need to add the corresponding new flash to Flash_Deno/app.c in flash_lock()/flash_unlock(), as well as add the implementation of flash_midxxx_test()
    and add the case of flash_midxxx_test() in user_init().
    #7 If you add new flash (especially ZB), you need to confirm the new model, whether there is a problem that the lower the flash voltage, the longer the flash write time (BLE need to write 16bytes time is less than 200us),
       if there is a problem, you need to modify the user_read_flash_value_calib function.(added by xiaobin.huang 20240802)
    #8 When adding new flash, you need to confirm the maximum operating current, not greater than 10mA. the larger the load on the LDO of the flash of the TC321X, the lower the VDD_F voltage will be,
       the present voltage settings are in accordance with the maximum operating current of the flash is evaluated at 10mA, if the maximum operating current is greater than 10mA, you need to re-assessment.(added by xiaobin.huang 20240802)
    #9 Due to the high power supply voltage of VDDF(greater than 2.0V), the TC321X can only use wide-voltage Flash. Issue:RAP-3.

    If add flash type, need pay attention to the read uid command and the bit number of status register
    Flash Type    uid CMD      MID       Company    Sector Erase Time(MAX)
    P25D09U       0x4b       0x114485     PUYA          20ms
    TH25D10UB     0x4b       0x1151cd     TSINGTENG     20ms
    TH25D40UC     0x4b       0x1371cd     TSINGTENG     20ms
    TH25Q80U      0x4b       0x1471cd     TSINGTENG     12ms

 */
const flash_hal_handler_t flash_list[] = {
    //128K
    {0x114485,flash_get_lock_block_mid114485, flash_unlock_mid114485, flash_lock_mid114485,FLASH_LOCK_LOW_64K_MID114485},
    {0x1151cd,flash_get_lock_block_mid1151cd, flash_unlock_mid1151cd, flash_lock_mid1151cd,FLASH_LOCK_LOW_64K_MID1151CD},
    //512K
    {0x1371cd,flash_get_lock_block_mid1371cd, flash_unlock_mid1371cd, flash_lock_mid1371cd,FLASH_LOCK_LOW_256K_MID1371CD},
    //1M
    {0x1471cd,flash_get_lock_block_mid1471cd, flash_unlock_mid1471cd, flash_lock_mid1471cd,FLASH_LOCK_LOW_512K_MID1471CD},
};

const unsigned int FLASH_CNT = sizeof(flash_list)/sizeof(flash_hal_handler_t);

/**
 * @brief       This function serves to read flash mid and uid,and check the correctness of mid and uid.
 * @param[out]  flash_mid   - Flash Manufacturer ID.
 * @param[out]  flash_uid   - Flash Unique ID.
 * @return      0: flash no uid or not a known flash model   1:the flash model is known and the uid is read.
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
int flash_read_mid_uid_with_check(unsigned int *flash_mid, unsigned char *flash_uid)
{
    unsigned char no_uid[16]={0x51,0x01,0x51,0x01,0x51,0x01,0x51,0x01,0x51,0x01,0x51,0x01,0x51,0x01,0x51,0x01};
    unsigned int i,f_cnt=0;
    *flash_mid = flash_read_mid();

    for(i=0; i<FLASH_CNT; i++){
        if(flash_list[i].mid == *flash_mid){
            flash_read_uid(FLASH_READ_UID_CMD_GD_PUYA_ZB_TH, (unsigned char *)flash_uid);
            break;
        }
    }
    if(i == FLASH_CNT){
        return 0;
    }

    for(i=0; i<16; i++){
        if(flash_uid[i] == no_uid[i]){
            f_cnt++;
        }
    }

    if(f_cnt == 16){    //no uid flash
        return 0;
    }else{
        return 1;
    }
}
