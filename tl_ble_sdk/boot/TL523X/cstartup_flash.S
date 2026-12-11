/********************************************************************************************************
 * @file    cstartup_flash.S
 *
 * @brief   This is the boot file for tl523x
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
#include "compiler.h"


#define HTOL_SRAM_CRC_CHECK_EN          0       // only enable for htol test


#define  FLL_STK_EN                     0
#define  ZERO_IC_TAG_EN                 1
#define  IC_TAG_CACHE_ADDR_EQU_EN       0
#define  COPY_DATA_EN                   1


#define WD_SET_AND_START_EN             0 /* default 0; 1: Set and Start the watchdog in advance. */


    .equ __LOAD_FLASH,  1
    .equ __LOAD_DUT,    0
    .equ __LOAD_RAM,    0

    .section .vectors, "ax"

    .global     __LOAD_RAM
    .global     __LOAD_DUT
    .global     __LOAD_FLASH
    .global     _HEAP_SIZE

    .option push
    .option norelax
    .org 0x0
    .global _RESET_ENTRY
    .type _RESET_ENTRY,@function
    .align 2
_RESET_ENTRY:
    j        _START
#ifdef DUT_TEST
    .word   (0x0004)
#endif
    .org 0x08
    .word   (0x544c4e4b)

    .word   (0x00880000 + _ramcode_size_div_16_align_256_)

    .word   (_retention_data_start_)

/* used to check flash protection function consistency between the old and new  firmware when OTA upgrading */
#if APP_FLASH_PROTECTION_ENABLE
    .org 0x15    //correspond to "FIRMWARE_FLASH_PROTECTION_FLAG_ADDR" in mcu_boot.h
    .byte (0x5A)
#endif

    .org 0x18
    .word   (_bin_size_)
#ifdef RF_CERTIFICATION_CGF_EN
    .org 0x1c
    .word   (_RF_CERTIFICATION_CFG_ADDR_OFFSET)
#endif
    .extern  main

    .option pop

#if HTOL_SRAM_CRC_CHECK_EN
    .org 0x24       // 0x20 ~ 0x23 was used for sram crc check
#endif

_START:
    /* Initialize global pointer */
    .option push
    .option norelax
    la     gp, __global_pointer$
    .option pop

    /* Initialize stack pointer */
    .option push
    .option norelax
    la     t0, _stack_top_
    .option pop
    mv     sp, t0

#if 0
    // add debug, PB4 output 1
    lui     t0, 0x800
    addi    t0, t0, 0x500
    li      t1, 0xef
    li      t2, 0x10
    sb      t1, 0x12(t0)       //0x800512  PB oen     =  0xef
    sb      t2, 0x18(t0)       //0x800518  PB output  =  0x10
#endif

    /* Initial machine non-vectored trap Base */
    la     t0, trap_entry
    csrw   mtvec, t0

    lui    t5, 0x860
    mv     t4, t5
    addi   t4, t4, 0xa0
    addi   t5, t5, 4
plic_loop_start:
    bleu   t4, t5, plic_loop_end
    li     t0, 1
    sw     t0, 0(t5)
    addi   t5, t5, 4
    j      plic_loop_start
plic_loop_end:

#if BLC_PM_DEEP_RETENTION_MODE_EN
FLASH_WAKEUP_BEGIN:
    lui     t0,0x800
    addi    t0, t0, 0x0c
    li      t1, 0x0
    sb      t1, 0x1(t0)
    li      t1, 0xab
    sb      t1, 0x0(t0)           /*Flash deep cmd: 0xAB*/
    li      t2, 0x0
    li      t3, 0x10

TNOP:
    addi    t2, t2, 0x1
    bleu    t2, t3, TNOP
    li      t1, 0x1
    sb      t1, 0x1(t0)
FLASH_WAKEUP_END:
#endif


/********************************************************************************************************/
/*                                       FILL .DATA AND .BSS WITH 0x55                                  */
/********************************************************************************************************/

#if FLL_STK_EN
    lui    t0, 0x55555
    addi   t0, t0, 0x555
    la     t2, _start_data_    //_start_data_  must be 4-byte aligned
    la     t3, _stack_top_      //_stack_top_    must be 4-byte aligned
FLL_STK:
    bleu   t3, t2, FLL_STK_END
    sw     t0, 0(t2)
    addi   t2, t2, 4
    j      FLL_STK
FLL_STK_END:
#endif

/********************************************************************************************************/
/*                                    IC TAG INITIALIZATION                                             */
/********************************************************************************************************/
#if ZERO_IC_TAG_EN
ZERO_TAG:
    lui    t0, 0
    la     t2, _ictag_start_
    la     t3, _ictag_end_
ZERO_TAG_BEGIN:
    bleu   t3, t2,_SET_IC
    sw     t0, 0(t2)
    addi   t2,t2,4
    j      ZERO_TAG_BEGIN
ZERO_TAG_END:
#endif


/********************************************************************************************************/
/*                                    IC CACHE INITIALIZATION                                           */
/********************************************************************************************************/
_SET_IC:
#if IC_TAG_CACHE_ADDR_EQU_EN
    li     t0,  0x00f000
#else
    la     t0, _ramcode_size_align_256_
#endif
    srli   t0,t0,8

    la     t2, 0x80060c
    sb     t0, (t2)
#if IC_TAG_CACHE_ADDR_EQU_EN

#else
    addi   t0, t0, 1        /* t0 = t0 + 1*/
#endif
    la     t2, 0x80060d
    sb     t0, 0(t2)
SET_IC_END:


/********************************************************************************************************/
/*                                    .BSS INITIALIZATION FOR 0                                         */
/********************************************************************************************************/
    /* Zero .bss section in sram */
ZERO_BSS:
    lui    t0, 0
    la     t2, _start_bss_
    la     t3, _end_bss_
ZERO_BSS_BEGIN:
    bleu   t3, t2, ZERO_BSS_END
    sw     t0, 0(t2)
    addi   t2, t2, 4
    j      ZERO_BSS_BEGIN
ZERO_BSS_END:

/********************************************************************************************************/
/*                                    DCDC INITIALIZATION FOR FLASH                                     */
/********************************************************************************************************/
#if  BLC_PM_DEEP_RETENTION_MODE_EN
    /* algm enable */
    li      t0, 0x00800040
    li      t1, 0x08
    sb      t1, 0x21(t0)     /**(unsigned int*)0x800061=0x08*/
    sb      t1, 0x24(t0)     /**(unsigned int*)0x800064=0x08*/

    /*check ana_reg_0x7e*/
RANA_REG_BEGIN:
    li          t1, 0x008000b8              /*0x008000b8*/
    li          t2, 0x7f                    /*ana_reg_adr:0x7f*/
    sb          t2, 0x0(t1)                 /**(unsigned int*)0x8000b8=0x7f;*/
    li          t2, 0x40                     /*ana_reg_ctrl:0x40=64*/
    sb          t2, 0x2(t1)                 /**(unsigned int*)0x8000ba=0x40*/

RWAIT_REG_FINISH:
    lb          t2, 0x2(t1)
    slli        t2, t2, 31
    srli        t2, t2, 31
    li          t3, 0x01
    beq         t3, t2, RWAIT_REG_FINISH

    lb          t2, 0x1(t1)
RANA_REG_END:

    slli        t2, t2, 31
    srli        t2, t2, 31
    li          t3, 0x00
    /*if ana_reg_0x7f==0x00 retention data initiate after waking up from deepret */
    bne         t3, t2, POWER_ON_OR_DEEP_BRANCH

#if HTOL_SRAM_CRC_CHECK_EN
    lui         t0, 0x850                  // stack_top of bootrom
    li          t1, 0xdeadbeef             // target magic number 0xdeadbeef
    lw          t2, -4(t0)              // load magic number from stack_top - 4
    beq         t1, t2, DEEP_RETENTION_BRANCH
_SRAM_CRC_CHECK_FAILED:
    j           _SRAM_CRC_CHECK_FAILED     // if magic number not match, it means the sram crc check failed and bootrom was executed, do dead loop
#endif

DEEP_RETENTION_BRANCH:
    li          t0, 0x00800614              //0x00800614
    la          t1, g_pm_multi_addr        //g_pm_multi_addr address to t1
    lw          t2, 0(t1)                  //load t1 to t2(half word load)
    sw          t2, 0x0(t0)               //t2 half word store t0+0x0(0x00800614)
#if COPY_DATA_EN
    j           COPY_DATA                   //deep wakeup with retention
#else
    j          COPY_DATA_END
#endif
POWER_ON_OR_DEEP_BRANCH:
#endif



/********************************************************************************************************/
/*                                    DATA INITIALIZATION                                               */
/********************************************************************************************************/

    /* Move Data from flash to sram */
COPY_DATA:
    la     t1, _dstored_
    la     t2, _start_data_
    la     t3, _end_data_
COPY_DATA_BEGIN:
    bleu   t3, t2, COPY_DATA_END
    lw     t0, 0(t1)
    sw     t0, 0(t2)
    addi   t1, t1, 4
    addi   t2, t2, 4
    j      COPY_DATA_BEGIN
COPY_DATA_END:

/* Jump to the main function */
_MAIN_FUNC:
    nop

    la     t0, main
    jalr   t0

    nop
    nop
    nop
    nop
    nop
_END:
    j    _END

    .text
    .global default_irq_entry
    .align 2
default_irq_entry:
    1:  j 1b

.macro INTERRUPT num
    .weak entry_irq\num
    .set entry_irq\num, default_irq_entry
    .long entry_irq\num
.endm

#define VECTOR_NUMINTRS         39

    .section .ram_code, "ax"
    .global __vectors
    .balign 4
__vectors:
    /* Trap vector */
    .long trap_entry

    /* PLIC interrupt vector */
    .altmacro
        .set irqno, 1
        .rept VECTOR_NUMINTRS
        INTERRUPT %irqno
        .set irqno, irqno+1
    .endr

