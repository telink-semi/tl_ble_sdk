/********************************************************************************************************
 * @file    lpc_flash_prot.h
 *
 * @brief   This is the header file for tl322x, shared by the C driver(lpc.h/lpc.c) and the boot cstartup
 *          .S files(cstartup_flash.S/cstartup_nvm.S/cstartup_ram.S/cstartup_flash_multi_bin_sdk.S). It only
 *          contains preprocessor macros so that it can be included by both the C and the assembly sources
 *          (lpc.h itself cannot be included by the .S files, because it contains C declarations that the
 *          assembler cannot parse).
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
#ifndef _LPC_FLASH_PROT_H_
#define _LPC_FLASH_PROT_H_

/* The fixed RAM address and the value of the LPC flash-protect feature, shared by the .S side(the ".org"/
 * ".word" of the reserved data) and the C side(lpc.c passes the address to the DMA as the source address):
 * - The DMA triggered by LPC/PEM reads the value at LPC_FLASH_PROT_VALUE_ADDR at the time of the trigger and
 *   writes it to reg_rst(SC_BASE_ADDR+0x20) to hold MSPI/MCU during power-down(see lpc.c
 *   lpc_pem_flash_prot_config()).
 * - 4 bytes are reserved at LPC_FLASH_PROT_VALUE_ADDR in the boot cstartup .S files, dedicated to the Driver,
 *   other SDKs MUST NOT reuse them.
 * - Constraints for choosing the address: it must be word(4-byte) aligned(DMA requirement), and the window is
 *   0x10~0x13. 
 */
#define LPC_FLASH_PROT_VALUE_ADDR       0x10

/* The value written by the DMA to reg_rst(SC_BASE_ADDR+0x20): each "1" keeps the corresponding module out
 * of reset after the LPC trigger, each "0" holds it in reset. The set bits of 0x80810880 are:
 * - reg_rst0 bit[7] SWIRE: keep SWS working, so the swire communication is still available after the trigger.
 * - reg_rst1 bit[3] ALGM: keep ALGM working, so the analog registers can still be read after the trigger
 *   (they are unreadable if ALGM is held in reset).
 * - reg_rst2 bit[0] TIMER: keep the timer working, so the timer watchdog still works during power-down and
 *   can reset the chip.
 * - reg_rst2 bit[7] RRAM_IP: keep the RRAM IP working.
 * - reg_rst3 bit[7] ALG: keep the analog registers are not reset.
 * All the other modules are held in reset after the trigger. Note: the trace module(reg_rst3 bit[1]) is not
 * kept, it is held in reset by default after the trigger and cannot be opened any more, so the PC value
 * cannot be read correctly(what is read is a fake value). */
#define LPC_FLASH_PROT_REG_RST_VALUE    0x80810880

#endif
