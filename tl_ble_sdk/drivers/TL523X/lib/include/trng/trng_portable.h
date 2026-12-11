/********************************************************************************************************
 * @file    trng_portable.h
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
#ifndef TRNG_PORTABLE_H
#define TRNG_PORTABLE_H
#include "driver.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /**
 * @brief     This function initialize trng.
 * @return    DRV_API_SUCCESS: operation successful;
 *            DRV_API_TIMEOUT: timeout exit(g_trng_error_timeout_us refer to the note for trng_set_error_timeout,the solution processing is already done in trng_timeout_handler, so just re-invoke the interface);
 */
    int trng_init(void);

    /**
 * @brief     This function performs to get one random number.
 * @return    the value of one random number.
 */
    unsigned int trng_rand(void);

#ifdef __cplusplus
}
#endif

#endif
