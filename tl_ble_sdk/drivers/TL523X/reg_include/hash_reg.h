/********************************************************************************************************
 * @file    hash_reg.h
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
#ifndef HASH_REG_H
#define HASH_REG_H
#include "soc.h"
#include "dma_reg.h"

#define HASH_BASE_ADDR  (0x804800)

#define reg_hash_fifo   (0x805100 + 0x14)
#define reg_hash_dma_en REG_ADDR8(0x805100 + 0x10)
#define reg_hash_thres  REG_ADDR8(0x805100 + 0x11)

#endif
