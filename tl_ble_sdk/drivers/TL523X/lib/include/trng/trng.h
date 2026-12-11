/********************************************************************************************************
 * @file    trng.h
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
#ifndef TRNG_H
#define TRNG_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "reg_include/register.h"

#define TRNG_SUCCESS        (0U)
#define TRNG_BUFFER_NULL    (1U)
#define TRNG_INVALID_INPUT  (2U)
#define TRNG_INVALID_CONFIG (3U)
#define TRNG_HT_ERROR       (4U)
#define TRNG_TIMEOUT_ERROR  (5U)
#define TRNG_ERROR          (6U)

/**
 * @brief      This function serves to get some random bytes.
 * @param[in]  rand byte buffer rand
 * @param[in]  bytes byte length of rand
 * @return
 *             - TRNG_SUCCESS(success)
 *             - other(error)
*/
unsigned int get_rand(unsigned char *rand, unsigned int bytes);

#ifdef __cplusplus
}
#endif

#endif
