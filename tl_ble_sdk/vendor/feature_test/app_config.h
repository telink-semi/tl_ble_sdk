/********************************************************************************************************
 * @file    app_config.h
 *
 * @brief   This is the header file for BLE SDK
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
#pragma once


#include "feature_config.h"


#if (FEATURE_TEST_MODE == TEST_LL_MD)
    #include "feature_ll_more_data/app_config.h"
#elif (FEATURE_TEST_MODE == TEST_2M_CODED_PHY_CONNECTION)
    #include "feature_2M_coded_phy/app_config.h"
#elif (FEATURE_TEST_MODE == TEST_LL_DLE)
    #include "feature_dle/app_config.h"
#elif (FEATURE_TEST_MODE == TEST_WHITELIST)
    #include "feature_whitelist/app_config.h"
#elif (FEATURE_TEST_MODE == TEST_GATT_API)
    #include "feature_gatt_api/app_config.h"
#elif (FEATURE_TEST_MODE == TEST_EXT_ADV)
    #include "feature_ext_adv/app_config.h"
#elif (FEATURE_TEST_MODE == TEST_PER_ADV)
    #include "feature_per_adv/app_config.h"
#elif (FEATURE_TEST_MODE == TEST_PER_ADV_SYNC)
    #include "feature_per_adv_sync/app_config.h"
#elif (FEATURE_TEST_MODE == TEST_BLE_PHY)
    #include "feature_PHY_test/app_config.h"
#elif (FEATURE_TEST_MODE == TEST_EXT_SCAN)
    #include "feature_ext_scan/app_config.h"
#elif (FEATURE_TEST_MODE == TEST_OTA)
    #include "feature_ota/app_config.h"
#elif (FEATURE_TEST_MODE == TEST_SOFT_TIMER)
    #include "feature_soft_timer/app_config.h"
#elif (FEATURE_TEST_MODE == TEST_FEATURE_BACKUP)
    #include "feature_backup/app_config.h"
#elif (FEATURE_TEST_MODE == TEST_FEATURE_SCI)
    #include "feature_sci/app_config.h"
#elif (FEATURE_TEST_MODE == TEST_SMP)
    #include "feature_smp/app_config.h"
#elif (FEATURE_TEST_MODE == TEST_L2CAP_COC)
    #include "feature_l2cap_coc/app_config.h"
#else
#endif

/* TL523X only supports one central link and one peripheral link at most in this SDK
 * version, so clamp the application level connection numbers to 1 on this chip. */
#if (MCU_CORE_TYPE == MCU_CORE_TL523X)
    #if (ACL_CENTRAL_MAX_NUM > 1)
        #undef  ACL_CENTRAL_MAX_NUM
        #define ACL_CENTRAL_MAX_NUM 1
    #endif
    #if (ACL_PERIPHR_MAX_NUM > 1)
        #undef  ACL_PERIPHR_MAX_NUM
        #define ACL_PERIPHR_MAX_NUM 1
    #endif
#endif
