/********************************************************************************************************
 * @file    tlkapi_debug.c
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
#include "stack/ble/ble.h"

#include "tlkapi_debug.h"

#include <stdarg.h>

#include "user_config.h"
_attribute_ble_data_retention_ tlk_dbg_t tlkDbgCtl = {
    .usb_id = 0x120,
};

_attribute_ble_data_retention_ my_fifo_t *tlkapi_print_fifo = NULL;
_attribute_ble_data_retention_ u16        g_debug_serial    = 0;

/* Reentrancy guard flag for FIFO operations */
static volatile u8 s_tlkapi_debug_busy = 0;

#if (TLKAPI_DEBUG_ENABLE)


#if !((MCU_CORE_TYPE == MCU_CORE_TL523X) && (TLKAPI_DEBUG_ENABLE) && \
      ((TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_GSUART) || \
       (TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_UART)))
//MYFIFO_INIT_IRAM(print_fifo, TLKAPI_DEBUG_FIFO_SIZE, TLKAPI_DEBUG_FIFO_NUM);
#if (FREERTOS_ENABLE)
u8 print_fifo_b[TLKAPI_DEBUG_FIFO_SIZE * TLKAPI_DEBUG_FIFO_NUM];
#else
_attribute_iram_noinit_data_ u8 print_fifo_b[TLKAPI_DEBUG_FIFO_SIZE * TLKAPI_DEBUG_FIFO_NUM] __attribute__((aligned(4)));
#endif


_attribute_ble_data_retention_ my_fifo_t print_fifo = {
    TLKAPI_DEBUG_FIFO_SIZE,
    TLKAPI_DEBUG_FIFO_NUM,
    0,
    0,
    print_fifo_b};

#endif

/**
 * @brief       customize USB ID for UDB channel
 *              user can open more than one USB debug tool on PC with different USB ID
 * @param[in]   cus_usb_id - customized USB ID
 * @return      none
 */
void tlkapi_debug_customize_usb_id(u16 cus_usb_id)
{
    tlkDbgCtl.usb_id = cus_usb_id;
}


    #if (TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_UDB)


    #elif (TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_GSUART)

#if (MCU_CORE_TYPE != MCU_CORE_TL523X)
_attribute_ble_data_retention_ static uint32 sTlkApiDebugBitIntv;
#endif

#if (MCU_CORE_TYPE == MCU_CORE_TL523X)
/*
 * TL523X bit-bang output, same role as TC321X uart_putb (b85m application/print/putchar.c).
 * Only this function stays in RAM code; printf formatting stays in .text.
 */
_attribute_ram_code_ static void tlkapi_debug_put_bits(const uint16 *bits)
{
    unsigned int i = 0;
    unsigned int j = 0;

    if (sys_clk.cclk == 16 || sys_clk.cclk == 24) {
        unsigned int bit_nop = sys_clk.cclk * 125000 / TLKAPI_DEBUG_GSUART_BAUDRATE;
        if (sys_clk.cclk == 16) {
            bit_nop = (bit_nop > 2) ? (bit_nop - 2) : 0;
        } else {
            bit_nop = (bit_nop > 1) ? (bit_nop - 1) : 0;
        }

        for (j = 0; j < 10; j++) {
            for (i = 0; i < bit_nop; i++) {
                __asm__("nop");
            }
            __asm__("nop");
            __asm__("nop");
            __asm__("nop");
            reg_gpio_out(TLKAPI_DEBUG_GPIO_PIN) = bits[j];
        }
    } else {
        uint32 time1 = clock_time();
        uint32 time2;
        for (j = 0; j < 10; j++) {
            time2 = time1;
            while (time1 - time2 < (SYSTEM_TIMER_TICK_1S / TLKAPI_DEBUG_GSUART_BAUDRATE)) {
                time1 = clock_time();
            }
            reg_gpio_out(TLKAPI_DEBUG_GPIO_PIN) = bits[j];
            time1 = time2 + (SYSTEM_TIMER_TICK_1S / TLKAPI_DEBUG_GSUART_BAUDRATE);
        }
    }
}
#endif

#if (MCU_CORE_TYPE == MCU_CORE_TL523X)
void tlkapi_debug_putchar(uint08 byte)
#else
_attribute_ram_code_sec_optimize_o2_noinline_ void tlkapi_debug_putchar(uint08 byte)
#endif
{
        #if ((MCU_CORE_TYPE == MCU_CORE_B91) || (MCU_CORE_TYPE == MCU_CORE_B92))
    uint08 bits[14]  = {0};
    uint08 out_level = reg_gpio_out(TLKAPI_DEBUG_GPIO_PIN);
    uint08 bit0      = out_level & ~(TLKAPI_DEBUG_GPIO_PIN);
    uint08 bit1      = out_level | TLKAPI_DEBUG_GPIO_PIN;
        #elif (MCU_CORE_TYPE == MCU_CORE_TL721X || MCU_CORE_TYPE == MCU_CORE_TL321X || MCU_CORE_TYPE == MCU_CORE_TL322X \
            || MCU_CORE_TYPE == MCU_CORE_TL323X || MCU_CORE_TYPE == MCU_CORE_TL521X || MCU_CORE_TYPE == MCU_CORE_TL523X\
            )
    uint16 bits[14] = {0};
    uint16 bit0     = (TLKAPI_DEBUG_GPIO_PIN & 0xff) << 8;
    ;
    uint16 bit1 = TLKAPI_DEBUG_GPIO_PIN & 0xff;
        #else
            #error "Confirm api interface (reg_gpio)"
        #endif

    bits[4] = bit0;
    for (int i = 0; i < 8; i++) {
        if (byte & BIT(i)) {
            bits[i + 5] = bit1;
        } else {
            bits[i + 5] = bit0;
        }
    }
    bits[13] = bit1;
    uint32 r = irq_disable();
#if (MCU_CORE_TYPE == MCU_CORE_TL523X)
    tlkapi_debug_put_bits(&bits[4]);
#else
    if (sys_clk.cclk <= 32 && TLKAPI_DEBUG_GSUART_BAUDRATE > 115200) {
        bits[0] = bit1;
        bits[1] = bit1;
        bits[2] = bit1;
        bits[3] = bit1;
        unsigned char i, j = 0;
        /*
         * bit_nop is num of clock to transmit a bit use PRINT_BAUD_RATE.
         * 1 / sys_clk.cclk * (8 + 4 * bit_nop) = 1000000 / PRINT_BAUD_RATE.
         * 8 is clock of nop when bit_nop is 0.
         * 4 is clock of for(i) when bit_nop is not 0.
         */
        unsigned char bit_nop = sys_clk.cclk * 250000 / TLKAPI_DEBUG_GSUART_BAUDRATE - 2;
        for (j = 0; j < 14; j++) {
            for (i = 0; i < bit_nop; i++) //for:4 nop
            {
                __asm__("nop");
            }
            __asm__("nop");
            reg_gpio_out(TLKAPI_DEBUG_GPIO_PIN) = bits[j];
        }
    } else {
        uint32 time1 = clock_time();
        uint32 time2;
        for (int i = 4; i < 14; i++) {
            time2 = time1;
            while (time1 - time2 < sTlkApiDebugBitIntv) {
                time1 = clock_time();
            }
            reg_gpio_out(TLKAPI_DEBUG_GPIO_PIN) = bits[i];

           // Timing calibration. Eliminate cycle extension caused by GPIO operation latency, avoid accumulated timing error.
            time1 = time2 + sTlkApiDebugBitIntv;
        }
    }
#endif
    irq_restore(r);
}

    #elif (TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_UART)
#if (MCU_CORE_TYPE != MCU_CORE_TL523X)
_attribute_ram_code_sec_ void tlkapi_uart_irq_handler(void)
{
    if (UART_DEBUG_CHECK_TX_DONE_IRQ_STATUS) {
        UART_DEBUG_CLEAR_TX_DONE;

        if (tlkDbgCtl.uartSendIsBusy) {
            tlkDbgCtl.uartSendIsBusy = 0;

            if (tlkapi_print_fifo->wptr != tlkapi_print_fifo->rptr) {
                u8 *pData = tlkapi_print_fifo->p + (tlkapi_print_fifo->rptr++ & (tlkapi_print_fifo->num - 1)) * tlkapi_print_fifo->size;
                u16 dataLen = ((u16)pData[1] << 8) | pData[0];
                if (dataLen != 0) {
                    uart_debug_prepare_dma_data(pData + 4, dataLen);
                    tlkDbgCtl.uartSendIsBusy = 1;
                }
            }
        }
    }
}
#if (CHIP_TYPE==CHIP_TYPE_TL322X)
    #if (TLKAPI_DEBUG_UART_PORT   == DBG_UART_PORT0)
        #if(CLIC_ENABLE == 1)
            CLIC_ISR_REGISTER(tlkapi_uart_irq_handler, IRQ_UART0)
        #else
            PLIC_ISR_REGISTER(tlkapi_uart_irq_handler, IRQ_UART0)
        #endif
    #elif (TLKAPI_DEBUG_UART_PORT == DBG_UART_PORT1)
        #if(CLIC_ENABLE == 1)
            CLIC_ISR_REGISTER(tlkapi_uart_irq_handler, IRQ_UART1)
        #else
            PLIC_ISR_REGISTER(tlkapi_uart_irq_handler, IRQ_UART1)
        #endif
    #elif (TLKAPI_DEBUG_UART_PORT == DBG_UART_PORT2)
        #if defined(CLIC_ENABLE) && (CLIC_ENABLE == 1)
            CLIC_ISR_REGISTER(tlkapi_uart_irq_handler, IRQ_UART2)
        #else
            PLIC_ISR_REGISTER(tlkapi_uart_irq_handler, IRQ_UART2)
        #endif
    #elif (TLKAPI_DEBUG_UART_PORT == DBG_UART_PORT3)
        #if(CLIC_ENABLE == 1)
            CLIC_ISR_REGISTER(tlkapi_uart_irq_handler, IRQ_IRQ_UART3)
        #else
            PLIC_ISR_REGISTER(tlkapi_uart_irq_handler, IRQ_IRQ_UART3)
        #endif
    #elif (TLKAPI_DEBUG_UART_PORT == DBG_UART_PORT4)
        #if(CLIC_ENABLE == 1)
            CLIC_ISR_REGISTER(tlkapi_uart_irq_handler, IRQ_UART4)
        #else
            PLIC_ISR_REGISTER(tlkapi_uart_irq_handler, IRQ_UART4)
        #endif
    #endif
#else
        #if (TLKAPI_DEBUG_UART_PORT == DBG_UART_PORT0)
PLIC_ISR_REGISTER(tlkapi_uart_irq_handler, IRQ_UART0)
        #elif (TLKAPI_DEBUG_UART_PORT == DBG_UART_PORT1)
PLIC_ISR_REGISTER(tlkapi_uart_irq_handler, IRQ_UART1)
        #endif
#endif
#endif /* (MCU_CORE_TYPE != MCU_CORE_TL523X) */
    #endif


/**
 * @brief       Debug log initialization when MCU power on or wake_up from deepSleep mode
 * @param[in]   none
 * @return      none
 */
int tlkapi_debug_init(void)
{
    #if (APP_REAL_TIME_PRINTF && TLKAPI_DEBUG_CHANNEL != TLKAPI_DEBUG_CHANNEL_GSUART)
        #error "APP_REAL_TIME_PRINTF only support TLKAPI_DEBUG_CHANNEL_GSUART!!"
    #endif
    tlkDbgCtl.dbg_en = 1;

#if !((MCU_CORE_TYPE == MCU_CORE_TL523X) && (TLKAPI_DEBUG_ENABLE) && \
      ((TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_GSUART) || \
       (TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_UART)))
    if (!tlkapi_print_fifo) {
        tlkapi_print_fifo = &print_fifo;
    }
    tlkapi_print_fifo->wptr = tlkapi_print_fifo->rptr = 0;
#endif


    #if (TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_UDB)
        #if (BLE_APP_PM_ENABLE)
            #error "can not use USB debug when PM enable !!!"
        #endif
    extern my_fifo_t *myudb_print_fifo;
    myudb_print_fifo          = tlkapi_print_fifo;
    tlkDbgCtl.dbg_chn         = TLKAPI_DEBUG_CHANNEL_UDB;
    tlkDbgCtl.fifo_format_len = 9 + 6;// 9 bytes USB head + 6 bytes g_debug_serial, in tlk_printf func
    myudb_usb_init(tlkDbgCtl.usb_id, NULL);
#if (MCU_CORE_TYPE != MCU_CORE_TL322X)
    usb_set_pin_en();
#else
    usb1_set_pin();
#endif
    #else

        #if (TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_GSUART)
            tlkDbgCtl.dbg_chn   = TLKAPI_DEBUG_CHANNEL_GSUART;
#if (MCU_CORE_TYPE != MCU_CORE_TL523X)
            sTlkApiDebugBitIntv = SYSTEM_TIMER_TICK_1S / TLKAPI_DEBUG_GSUART_BAUDRATE;
#endif
            gpio_set_gpio_en(TLKAPI_DEBUG_GPIO_PIN);
            gpio_set_up_down_res(TLKAPI_DEBUG_GPIO_PIN, GPIO_PIN_PULLUP_1M);
            gpio_set_output_en(TLKAPI_DEBUG_GPIO_PIN, 1);
            gpio_write(TLKAPI_DEBUG_GPIO_PIN, 1);
        #elif (TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_UART)
            tlkDbgCtl.dbg_chn = TLKAPI_DEBUG_CHANNEL_UART;

            tlkDbgCtl.uartSendIsBusy = 0;
            uart_debug_init();
        #endif

        #if (TLKAPI_USE_INTERNAL_SPECIAL_UART_TOOL)
    tlkDbgCtl.fifo_format_len = 12;
        #else
    tlkDbgCtl.fifo_format_len = 4 + 6;//DMA len(4) + Serial num(6)
        #endif
    #endif


#if ((MCU_CORE_TYPE == MCU_CORE_TL523X) && (TLKAPI_DEBUG_ENABLE) && \
     ((TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_GSUART) || \
      (TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_UART)))
    tlkDbgCtl.fifo_format_len = 0;
    tlkDbgCtl.fifo_data_len   = 0;
#else
    tlkDbgCtl.fifo_data_len = tlkapi_print_fifo->size - tlkDbgCtl.fifo_format_len;
#endif

    return 0;
}

/**
 * @brief       Debug log initialization when MCU wake_up from deepSleep_retention mode
 * @param[in]   none
 * @return      none
 */
int tlkapi_debug_deepRetn_init(void)
{
    #if (TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_GSUART)
    gpio_set_gpio_en(TLKAPI_DEBUG_GPIO_PIN);
    gpio_write(TLKAPI_DEBUG_GPIO_PIN, 1);
    gpio_set_output_en(TLKAPI_DEBUG_GPIO_PIN, 1);
    #elif (TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_UART)
    uart_debug_init();
    #endif

    return 0;
}

/**
 * @brief       Debug log process in mainloop, output log form log FIFO if FIFO not empty
 * @param[in]   none
 * @return      none
 */
_attribute_ram_code_sec_noinline_ void tlkapi_debug_handler(void)
{
    #if (TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_UDB)
    udb_usb_handle_irq();
    #elif (TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_GSUART)
#if (MCU_CORE_TYPE == MCU_CORE_TL523X)
    /* logs are output directly in tlk_printf, no FIFO to flush */
    return;
#else
    uint08 *pData;
    if (tlkapi_print_fifo->wptr != tlkapi_print_fifo->rptr) {
        pData = tlkapi_print_fifo->p + (tlkapi_print_fifo->rptr++ & (tlkapi_print_fifo->num - 1)) * tlkapi_print_fifo->size;
    } else {
        return;
    }
    uint16 dataLen = ((uint16)pData[1] << 8) | pData[0];
    for (int i = 0; i < dataLen; i++) {
        tlkapi_debug_putchar(pData[4 + i]);
    }
#endif
    #elif (TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_UART)
#if (MCU_CORE_TYPE == MCU_CORE_TL523X)
    return;
#else
    if (!tlkDbgCtl.uartSendIsBusy && tlkapi_print_fifo->wptr != tlkapi_print_fifo->rptr) {
        u32 r = irq_disable();
        if (!tlkDbgCtl.uartSendIsBusy && tlkapi_print_fifo->wptr != tlkapi_print_fifo->rptr) {
            u8 *pData = tlkapi_print_fifo->p + (tlkapi_print_fifo->rptr & (tlkapi_print_fifo->num - 1)) * tlkapi_print_fifo->size;
            u16 dataLen = ((u16)pData[1] << 8) | pData[0];
            if (dataLen != 0) {
                uart_debug_prepare_dma_data(pData + 4, dataLen);
                tlkDbgCtl.uartSendIsBusy = 1;
            }
            tlkapi_print_fifo->rptr++;
        }
        irq_restore(r);
    }
#endif
    #endif
}


#endif
/**
 * @brief       check if debug log busy
 * @param[in]   none
 * @return      1: debug log busy, some log pending in FIFO, not all finish;
 *              0: debug log empty
 */
bool tlkapi_debug_isBusy(void)
{
    if (tlkapi_print_fifo) {
#if (TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_UART)
        if (tlkDbgCtl.uartSendIsBusy) {
            return TRUE;
        }
#endif

        return (tlkapi_print_fifo->wptr != tlkapi_print_fifo->rptr);
    } else {
        return 0;
    }
}
_attribute_ram_code_sec_noinline_
u8 tlkapi_send_str_isFifoFull(my_fifo_t *fifo) {
    // Calculate the number of used entries using modulo arithmetic
    u8 used = (fifo->wptr - fifo->rptr) & (fifo->num - 1);

    // Check if the number of used entries equals the buffer size
    return (used == fifo->num - 1);
}

#if !((MCU_CORE_TYPE == MCU_CORE_TL523X) && (TLKAPI_DEBUG_ENABLE) && (TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_GSUART))
__attribute__((section(".data"))) unsigned char hex_table[] = "0123456789abcdef"; //improve: can not optimized to rodata
#else
static char tlkapi_hex_digit(u8 v)
{
    return (v < 10) ? (char)('0' + v) : (char)('a' + v - 10);
}
#endif

/**
 * @brief   Send debug log to log FIFO, character string and data mixed mode.
 *          attention: here just send log to FIFO, can not output immediately, wait for "tlkapi debug_handler" to output log.
 * @param   str string data
 * @param   pData hex data
 * @param   data_len the length of the hex data
*/
_attribute_ram_code_sec_noinline_ void tlkapi_send_str_data(char *str, u8 *pData, u32 data_len)
{
#if ((MCU_CORE_TYPE == MCU_CORE_TL523X) && (TLKAPI_DEBUG_ENABLE) && (TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_GSUART))
    if (!tlkDbgCtl.dbg_en) {
        return;
    }

    u32 len = (data_len > 64) ? 64 : data_len;

    if (str) {
        while (*str) {
            tlkapi_debug_putchar((uint08)*str++);
        }
    }
    tlkapi_debug_putchar(':');
    for (u32 i = 0; i < len; i++) {
        tlkapi_debug_putchar(' ');
        tlkapi_debug_putchar(tlkapi_hex_digit(pData[i] >> 4));
        tlkapi_debug_putchar(tlkapi_hex_digit(pData[i] & 0x0f));
    }
    tlkapi_debug_putchar('\r');
    tlkapi_debug_putchar('\n');
#elif ((MCU_CORE_TYPE == MCU_CORE_TL523X) && (TLKAPI_DEBUG_ENABLE) && (TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_UART))
    /* direct UART output: stream the characters, no buffer reserved */
    if (!tlkDbgCtl.dbg_en) {
        return;
    }
    if (s_tlkapi_debug_busy) {
        g_debug_serial++;
        return;
    }
    s_tlkapi_debug_busy = 1;

    u32 len = (data_len > 64) ? 64 : data_len;

    if (str) {
        while (*str) {
            uart_debug_putchar((u8)*str++);
        }
    }
    uart_debug_putchar(':');
    for (u32 i = 0; i < len; i++) {
        uart_debug_putchar(' ');
        uart_debug_putchar(hex_table[pData[i] >> 4]);
        uart_debug_putchar(hex_table[pData[i] & 0x0f]);
    }
    uart_debug_putchar('\r');
    uart_debug_putchar('\n');
    uart_debug_flush();

    s_tlkapi_debug_busy = 0;
#else
    if (!tlkapi_print_fifo) {
        return;
    }

#if (APP_REAL_TIME_PRINTF && TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_GSUART)
    #define TLKAPI_DEBUG_DATA_MAX_LEN 64

    unsigned char temp_str[TLKAPI_DEBUG_DATA_MAX_LEN * 3 + 4];
    u8            i;

    u8  len         = min(data_len, TLKAPI_DEBUG_DATA_MAX_LEN);
    int ind         = 0;
    temp_str[ind++] = ':';
    for (i = 0; i < len; i++) {
        temp_str[ind++] = ' ';
        temp_str[ind++] = hex_table[pData[i] >> 4];
        temp_str[ind++] = hex_table[pData[i] & 0xf];
    }
    temp_str[ind++] = '\r';
    temp_str[ind++] = '\n';
    temp_str[ind]   = '\0';
    printf("%s%s", str, temp_str);

#elif (TLKAPI_DEBUG_ENABLE)
    #if (0)
        /* No need. The following already has length truncation. */
        if (data_len > TLKAPI_DEBUG_FIFO_SIZE) {
            return;
        }
    #endif


    extern int tlk_strlen(const char *str);
    int        ns = str ? tlk_strlen(str) : 0;
    if (ns > tlkDbgCtl.fifo_data_len) {
        ns       = tlkDbgCtl.fifo_data_len;
        data_len = 0;
    } else if (data_len + ns > tlkDbgCtl.fifo_data_len) {
        data_len = tlkDbgCtl.fifo_data_len - ns;
    }

    u32 r = irq_disable();

    if (s_tlkapi_debug_busy) {
       g_debug_serial++;
       irq_restore(r);
       return ;
    }
    s_tlkapi_debug_busy = 1;

   if(tlkapi_send_str_isFifoFull(tlkapi_print_fifo))
    {
       g_debug_serial++;
       s_tlkapi_debug_busy = 0;
       irq_restore(r);
       return ;
    }


    u8 *pd = tlkapi_print_fifo->p + (tlkapi_print_fifo->wptr & (tlkapi_print_fifo->num - 1)) * tlkapi_print_fifo->size;

    if (tlkDbgCtl.dbg_chn == TLKAPI_DEBUG_CHANNEL_UDB) {
        /**
         * @note UDB_frame_struct {
         *          u8 header[3];
         *          u8 data_len[2]; // equals to hex data len
         *          u8 data[];
         *          u8 strings[];
         *          };
         *
         * @note if len == 64, an empty packet needs to be added to
         *       indicate the end of transmission
         */
        int len = data_len + ns + 5 + 6;
        *pd++   = len;
        *pd++   = len >> 8;
        *pd++   = 0;
        *pd++   = 0;

        *pd++ = 0x82;
        *pd++ = 8;
        *pd++ = 0x22;
        *pd++ = data_len;
        *pd++ = data_len >> 8;

        while (data_len--) {
            *pd++ = *pData++;
        }

        g_debug_serial++;
        *pd++ = '[';
        *pd++ = hex_table[g_debug_serial >> 12]; //0x0000 ~ 0xFFFF, high 4 bit no need "& 0x0F"
        *pd++ = hex_table[(g_debug_serial >> 8) & 0x0F];
        *pd++ = hex_table[(g_debug_serial >> 4) & 0x0F];
        *pd++ = hex_table[g_debug_serial & 0x0F];
        *pd++ = ']';

        while (ns--) {
            *pd++ = *str++;
        }
    } else // TLKAPI_DEBUG_CHANNEL_GSUART or TLKAPI_DEBUG_CHANNEL_UART
    {

    #if (TLKAPI_USE_INTERNAL_SPECIAL_UART_TOOL)
        int len = ns + data_len + 5;
        *pd++   = len;
        *pd++   = len >> 8;
        *pd++   = 0;
        *pd++   = 0;

        *pd++ = 0x95;     //special mark: 0xA695
        *pd++ = 0xA6;
        *pd++ = ns;       // string length, 1byte
        *pd++ = data_len; // data length, 2 byte
        *pd++ = data_len >> 8;

        while (ns--) {
            *pd++ = *str++;
        }
        while (data_len--) {
            *pd++ = *pData++;
        }
            //add a '\n' by UART tool
    #else
        u16 max_len = ((tlkDbgCtl.fifo_data_len - ns) - 3 - 4 - 6) / 3;
        if (data_len > max_len) {
            data_len = max_len;
        }
        int len = ns + data_len * 3 + 3 + 6;
        *pd++   = len;
        *pd++   = len >> 8;
        *pd++   = 0;
        *pd++   = 0;

        g_debug_serial++;
        *pd++ = '[';
        *pd++ = hex_table[g_debug_serial >> 12]; //0x0000 ~ 0xFFFF, high 4 bit no need "& 0x0F"
        *pd++ = hex_table[(g_debug_serial >> 8) & 0x0F];
        *pd++ = hex_table[(g_debug_serial >> 4) & 0x0F];
        *pd++ = hex_table[g_debug_serial & 0x0F];
        *pd++ = ']';

        while (ns--) {
            *pd++ = *str++;
        }

        *pd++ = ':';
        for (unsigned int i = 0; i < data_len; i++) {
            *pd++ = ' ';
            *pd++ = hex_table[*pData >> 4];
            *pd++ = hex_table[*pData & 0xf];
            pData++;
        }
        *pd++ = '\r';
        *pd   = '\n';
    #endif
    }

    tlkapi_print_fifo->wptr++;

    s_tlkapi_debug_busy = 0;

    irq_restore(r);

#if (TLKAPI_DEBUG_FORCE_FLUSH_ENABLE)
    tlkapi_debug_handler();
#endif


#else
    (void)str;
    (void)pData;
    (void)data_len;
#endif
#endif
}

#define SEND_U8S_MAX_NUM 16

_attribute_ram_code_sec_noinline_ void tlkapi_send_str_u8s(char *str, int size, ...)
{
    u8 d[SEND_U8S_MAX_NUM];
    size = min(SEND_U8S_MAX_NUM, size);
    va_list args;
    va_start(args, size);
    for (int i = 0; i < size; i++) {
        d[i] = va_arg(args, unsigned int);
    }
    tlkapi_send_str_data(str, d, size);
    va_end(args);
}

#define SEND_U32S_MAX_NUM 8

_attribute_ram_code_sec_noinline_ void tlkapi_send_str_u32s(char *str, int size, ...)
{
    u32 d[SEND_U32S_MAX_NUM];
    size = min(SEND_U32S_MAX_NUM, size);
    va_list args;
    va_start(args, size);
    for (int i = 0; i < size; i++) {
        d[i] = va_arg(args, unsigned int);
    }
    tlkapi_send_str_data(str, (u8 *)d, size * 4);
    va_end(args);
}

//keep safe, if user call printf func, smp will be wrong, if no printf is used, below can be removed.

__attribute__((used)) int _write(int fd, const unsigned char *buf, int size)
{
    (void)fd;
#if ((MCU_CORE_TYPE == MCU_CORE_TL523X) && (TLKAPI_DEBUG_ENABLE) && (TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_GSUART))
    int i;
    for (i = 0; i < size; i++) {
        tlkapi_debug_putchar(buf[i]);
    }
    return i;
#else
#if (APP_REAL_TIME_PRINTF && (TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_GSUART) && TLKAPI_DEBUG_ENABLE)
    int i;
    for (i = 0; i < size; i++) {
        tlkapi_debug_putchar(buf[i]);
    }
    return i;
#else
    if (!tlkapi_print_fifo) {
        return 0;
    }

    u32 _r = irq_disable();
    if (s_tlkapi_debug_busy) {
        irq_restore(_r);
        g_debug_serial++;
        return 0;
    }
    s_tlkapi_debug_busy = 1;
    irq_restore(_r);

    if(tlkapi_send_str_isFifoFull(tlkapi_print_fifo))
    {
        g_debug_serial++;
        s_tlkapi_debug_busy = 0;
        return 0;
    }

    u8 *pd = tlkapi_print_fifo->p + (tlkapi_print_fifo->wptr & (tlkapi_print_fifo->num - 1)) * tlkapi_print_fifo->size;
    if (tlkDbgCtl.dbg_chn == TLKAPI_DEBUG_CHANNEL_UDB) {
        memcpy((char *)(pd + 9), buf, size);
        int len = size + 5;

        *pd++ = len;
        *pd++ = len >> 8;
        *pd++ = 0;
        *pd++ = 0;

        *pd++ = 0x82;
        *pd++ = 8;
        *pd++ = 0x22;
        *pd++ = 0;
        *pd++ = 0;
    } else {
        memcpy((char *)(pd + 4), buf, size);
        int len = size;

        *pd++ = len;
        *pd++ = len >> 8;
        *pd++ = 0;
        *pd++ = 0;
    }
    tlkapi_print_fifo->wptr++;

#if (TLKAPI_DEBUG_FORCE_FLUSH_ENABLE)
    tlkapi_debug_handler();
#endif

    s_tlkapi_debug_busy = 0;

    return size;
#endif
#endif
}

#if (MCU_CORE_TYPE == MCU_CORE_TL523X) && (TLKAPI_DEBUG_ENABLE)
/********************************************************************************************************
 * TL523X uses a self-contained printf formatter instead of the toolchain's vsnprintf/printf,
 * referring to the TL523X printf implementation in tl_platform_src.
 * Supported: %d %i %u %x %X %o %c %s %p %f %%, flags '-', '0', '+', ' ',
 *            field width, precision and length modifiers (l / ll / h / z / t).
 ********************************************************************************************************/
#define TLK_PRINTF_PAD_RIGHT    1
#define TLK_PRINTF_PAD_ZERO     2

typedef struct {
    char        *buf;
    unsigned int size;
    unsigned int len;   /* number of characters that should be written */
} tlk_printf_out_t;

static void tlk_printf_char(tlk_printf_out_t *out, char c)
{
    if (out->buf) {
        if (out->size && out->len < (out->size - 1)) {
            out->buf[out->len] = c;
        }
    }
#if (TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_GSUART)
    else {
        tlkapi_debug_putchar((uint08)c);
    }
#elif (TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_UART)
    else {
        uart_debug_putchar((uint08)c);
    }
#endif
    out->len++;
}

static int tlk_printf_str(tlk_printf_out_t *out, const char *str, int width, int pad, int prec)
{
    const char *s = str ? str : "(null)";
    int         len = 0;
    int         pc  = 0;

    while (s[len] && (prec < 0 || len < prec)) {
        len++;
    }

    if (!(pad & TLK_PRINTF_PAD_RIGHT)) {
        for (; width > len; width--) {
            tlk_printf_char(out, (pad & TLK_PRINTF_PAD_ZERO) ? '0' : ' ');
            pc++;
        }
    }
    for (int i = 0; i < len; i++) {
        tlk_printf_char(out, s[i]);
        pc++;
    }
    if (pad & TLK_PRINTF_PAD_RIGHT) {
        for (; width > len; width--) {
            tlk_printf_char(out, ' ');
            pc++;
        }
    }

    return pc;
}

static int tlk_printf_number(tlk_printf_out_t *out, unsigned long long u, unsigned int base,
                             int upper, int width, int pad, int prec, char sign)
{
    char tmp[24];
    int  n     = 0;
    int  zeros;
    int  total;
    int  pc    = 0;

    if (u == 0) {
        tmp[n++] = '0';
    } else {
        while (u) {
            unsigned int d = (unsigned int)(u % base);
            tmp[n++] = (d < 10) ? (char)('0' + d) : (char)((upper ? 'A' : 'a') + d - 10);
            u /= base;
        }
    }

    zeros = (prec > n) ? (prec - n) : 0;
    total = n + zeros + (sign ? 1 : 0);

    if (!(pad & TLK_PRINTF_PAD_RIGHT)) {
        if (pad & TLK_PRINTF_PAD_ZERO) {
            if (sign) {
                tlk_printf_char(out, sign);
                pc++;
            }
            for (; width > total; width--) {
                tlk_printf_char(out, '0');
                pc++;
            }
        } else {
            for (; width > total; width--) {
                tlk_printf_char(out, ' ');
                pc++;
            }
            if (sign) {
                tlk_printf_char(out, sign);
                pc++;
            }
        }
    } else if (sign) {
        tlk_printf_char(out, sign);
        pc++;
    }

    for (int i = 0; i < zeros; i++) {
        tlk_printf_char(out, '0');
        pc++;
    }
    while (n > 0) {
        tlk_printf_char(out, tmp[--n]);
        pc++;
    }
    if (pad & TLK_PRINTF_PAD_RIGHT) {
        for (; width > total; width--) {
            tlk_printf_char(out, ' ');
            pc++;
        }
    }

    return pc;
}

static int tlk_printf_double(tlk_printf_out_t *out, double val, int prec, int width, int pad, char sign)
{
    char               buf[48];
    char               tmp[24];
    int                n = 0;
    int                m = 0;
    unsigned long long ipart;
    unsigned long long fpart = 0;
    unsigned long long scale = 1;

    if (prec < 0) {
        prec = 6;
    } else if (prec > 9) {
        prec = 9;
    }

    if (val != val) {   /* NaN */
        return tlk_printf_str(out, "nan", width, pad, -1);
    }

    if (val < 0.0) {
        sign = '-';
        val  = -val;
    }
    if (sign) {
        buf[n++] = sign;
    }

    ipart = (unsigned long long)val;
    if (prec > 0) {
        double frac = val - (double)ipart;
        for (int i = 0; i < prec; i++) {
            scale *= 10;
        }
        fpart = (unsigned long long)(frac * (double)scale + 0.5);
        if (fpart >= scale) {
            fpart -= scale;
            ipart++;
        }
    }

    if (ipart == 0) {
        tmp[m++] = '0';
    } else {
        while (ipart) {
            tmp[m++] = (char)('0' + (unsigned int)(ipart % 10));
            ipart /= 10;
        }
    }
    while (m > 0) {
        buf[n++] = tmp[--m];
    }

    if (prec > 0) {
        buf[n++] = '.';
        for (int i = prec - 1; i >= 0; i--) {
            tmp[i] = (char)('0' + (unsigned int)(fpart % 10));
            fpart /= 10;
        }
        for (int i = 0; i < prec; i++) {
            buf[n++] = tmp[i];
        }
    }
    buf[n] = '\0';

    return tlk_printf_str(out, buf, width, pad, -1);
}

static int tlk_vsnprintf(char *buf, unsigned int size, const char *format, va_list args)
{
    tlk_printf_out_t out;

    out.buf  = buf;
    out.size = size;
    out.len  = 0;

    while (*format) {
        if (*format != '%') {
            tlk_printf_char(&out, *format++);
            continue;
        }

        format++;
        if (*format == '%') {
            tlk_printf_char(&out, '%');
            format++;
            continue;
        }

        int left  = 0;
        int zero  = 0;
        int plus  = 0;
        int space = 0;
        int lmod  = 0;

        for (;;) {
            if (*format == '-') {
                left = 1;
            } else if (*format == '0') {
                zero = 1;
            } else if (*format == '+') {
                plus = 1;
            } else if (*format == ' ') {
                space = 1;
            } else {
                break;
            }
            format++;
        }

        int width = 0;
        if (*format == '*') {
            width = va_arg(args, int);
            if (width < 0) {
                left  = 1;
                width = -width;
            }
            format++;
        } else {
            while (*format >= '0' && *format <= '9') {
                width = width * 10 + (*format - '0');
                format++;
            }
        }

        int prec = -1;
        if (*format == '.') {
            format++;
            prec = 0;
            if (*format == '*') {
                prec = va_arg(args, int);
                if (prec < 0) {
                    prec = -1;
                }
                format++;
            } else {
                while (*format >= '0' && *format <= '9') {
                    prec = prec * 10 + (*format - '0');
                    format++;
                }
            }
        }

        for (;;) {
            if (*format == 'l') {
                lmod++;
                if (lmod > 2) {
                    lmod = 2;
                }
            } else if (*format == 'h') {
                lmod = 3;   /* short: argument is promoted to int */
            } else if (*format != 'z' && *format != 't' && *format != 'j') {
                break;
            }
            format++;
        }

        int  pad  = (left ? TLK_PRINTF_PAD_RIGHT : 0) | ((zero && !left) ? TLK_PRINTF_PAD_ZERO : 0);
        char conv = *format;

        if (conv == '\0') {
            break;
        }
        format++;

        switch (conv) {
        case 'd':
        case 'i': {
            long long v;
            if (lmod == 2) {
                v = va_arg(args, long long);
            } else if (lmod == 1) {
                v = va_arg(args, long);
            } else {
                v = va_arg(args, int);
            }
            char               sign = (v < 0) ? '-' : (plus ? '+' : (space ? ' ' : 0));
            unsigned long long u    = (v < 0) ? ((unsigned long long)(-(v + 1)) + 1) : (unsigned long long)v;
            tlk_printf_number(&out, u, 10, 0, width, pad, prec, sign);
            break;
        }
        case 'u':
        case 'x':
        case 'X':
        case 'o': {
            unsigned long long u;
            if (lmod == 2) {
                u = va_arg(args, unsigned long long);
            } else if (lmod == 1) {
                u = va_arg(args, unsigned long);
            } else {
                u = va_arg(args, unsigned int);
            }
            unsigned int base = (conv == 'o') ? 8 : ((conv == 'u') ? 10 : 16);
            tlk_printf_number(&out, u, base, (conv == 'X'), width, pad, prec, 0);
            break;
        }
        case 'c': {
            char ch = (char)va_arg(args, int);
            tlk_printf_str(&out, &ch, width, pad, 1);
            break;
        }
        case 's': {
            char *s = va_arg(args, char *);
            tlk_printf_str(&out, s, width, pad, prec);
            break;
        }
        case 'p': {
            unsigned long u = (unsigned long)va_arg(args, void *);
            tlk_printf_char(&out, '0');
            tlk_printf_char(&out, 'x');
            tlk_printf_number(&out, (unsigned long long)u, 16, 0,
                              (width > 2) ? (width - 2) : 0, pad, prec, 0);
            break;
        }
        case 'f':
        case 'F': {
            double d = va_arg(args, double);
            tlk_printf_double(&out, d, prec, width, pad, plus ? '+' : (space ? ' ' : 0));
            break;
        }
        default:
            tlk_printf_char(&out, '%');
            tlk_printf_char(&out, conv);
            break;
        }
    }

    if (out.buf && out.size) {
        unsigned int end = (out.len < out.size) ? out.len : (out.size - 1);
        out.buf[end] = '\0';
    }

    return (int)out.len;
}
#endif

/**
 * @brief       Send debug log to log FIFO, printf mode
 *              attention: here just send log to FIFO, can not output immediately, wait for "tlkapi debug_handler" to output log.
 * @param[in]   format -
 * @return
 */
int tlk_printf(const char *format, ...)
{
#if ((MCU_CORE_TYPE == MCU_CORE_TL523X) && (TLKAPI_DEBUG_ENABLE) && (TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_GSUART))
    if (!tlkDbgCtl.dbg_en) {
        return 0;
    }

    va_list args;
    va_start(args, format);
    int ret = tlk_vsnprintf(NULL, 0, format, args);
    va_end(args);
    return ret;

#elif ((MCU_CORE_TYPE == MCU_CORE_TL523X) && (TLKAPI_DEBUG_ENABLE) && (TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_UART))
    if (!tlkDbgCtl.dbg_en) {
        return 0;
    }
    if (s_tlkapi_debug_busy) {
        g_debug_serial++;
        return 0;
    }
    s_tlkapi_debug_busy = 1;

    va_list args;
    va_start(args, format);
    int ret = tlk_vsnprintf(NULL, 0, format, args);
    va_end(args);

    uart_debug_flush();

    s_tlkapi_debug_busy = 0;
    return ret;

#elif (APP_REAL_TIME_PRINTF && TLKAPI_DEBUG_CHANNEL == TLKAPI_DEBUG_CHANNEL_GSUART)
    va_list args;
    va_start(args, format);
    int ret = vprintf(format, args);
    va_end(args);
    return ret;

#elif (TLKAPI_DEBUG_ENABLE)
    if (!tlkapi_print_fifo) {
        return 0;
    }

    u32 _r = irq_disable();
    if (s_tlkapi_debug_busy) {
        irq_restore(_r);
        g_debug_serial++;
        return 0;
    }
    s_tlkapi_debug_busy = 1;
    irq_restore(_r);

    if(tlkapi_send_str_isFifoFull(tlkapi_print_fifo))
    {
        g_debug_serial++;
        s_tlkapi_debug_busy = 0;
        return 0;
    }



    u8 *pd = tlkapi_print_fifo->p + (tlkapi_print_fifo->wptr & (tlkapi_print_fifo->num - 1)) * tlkapi_print_fifo->size;
    int ret;

    #if ((MCU_CORE_TYPE == MCU_CORE_B91) || (MCU_CORE_TYPE == MCU_CORE_B92)  || (MCU_CORE_TYPE == MCU_CORE_TL721X) ||  (MCU_CORE_TYPE == MCU_CORE_TL321X) || (MCU_CORE_TYPE == MCU_CORE_TL322X)\
            || (MCU_CORE_TYPE == MCU_CORE_TL323X) || (MCU_CORE_TYPE == MCU_CORE_TL521X))
    va_list args;
    va_start(args, format);

#if (MCU_CORE_TYPE == MCU_CORE_TL523X)
    /* TL523X: use the self-contained formatter, do not call the toolchain's vsnprintf */
    ret = tlk_vsnprintf((char *)(pd + tlkDbgCtl.fifo_format_len), tlkDbgCtl.fifo_data_len, format, args);
#else
    if (tlkDbgCtl.dbg_chn == TLKAPI_DEBUG_CHANNEL_UDB) {
        ret = vsnprintf((char *)(pd + tlkDbgCtl.fifo_format_len), tlkDbgCtl.fifo_data_len, format, args);
    } else {
        ret = vsnprintf((char *)(pd + tlkDbgCtl.fifo_format_len), tlkDbgCtl.fifo_data_len, format, args);
    }
#endif
    if (ret > tlkDbgCtl.fifo_data_len) {
        // Log message truncated! Need at least [ret + 1] bytes.
        ret = tlkDbgCtl.fifo_data_len;
        // Ensure a newline at the end to separate consecutive logs.
        pd[tlkDbgCtl.fifo_format_len + tlkDbgCtl.fifo_data_len - 1] = '\n';
    }

    va_end(args);
    #else
        #error "print_f process for other MCU !!!"
    #endif


    if (tlkDbgCtl.dbg_chn == TLKAPI_DEBUG_CHANNEL_UDB) {
        int len = ret + 5 + 6;
        *pd++   = len;
        *pd++   = len >> 8;
        *pd++   = 0;
        *pd++   = 0;

        *pd++ = 0x82;
        *pd++ = 8;
        *pd++ = 0x22;
        *pd++ = 0;
        *pd++ = 0;

        g_debug_serial++;
        *pd++ = '[';
        *pd++ = hex_table[g_debug_serial >> 12]; //0x0000 ~ 0xFFFF, high 4 bit no need "& 0x0F"
        *pd++ = hex_table[(g_debug_serial >> 8) & 0x0F];
        *pd++ = hex_table[(g_debug_serial >> 4) & 0x0F];
        *pd++ = hex_table[g_debug_serial & 0x0F];
        *pd++ = ']';
    } else {
        int len = ret + 6;
        *pd++   = len;
        *pd++   = len >> 8;
        *pd++   = 0;
        *pd++   = 0;

        g_debug_serial++;
        *pd++ = '[';
        *pd++ = hex_table[g_debug_serial >> 12]; //0x0000 ~ 0xFFFF, high 4 bit no need "& 0x0F"
        *pd++ = hex_table[(g_debug_serial >> 8) & 0x0F];
        *pd++ = hex_table[(g_debug_serial >> 4) & 0x0F];
        *pd++ = hex_table[g_debug_serial & 0x0F];
        *pd++ = ']';
        //pd += ret;
        //*pd++ = '\n';
    }

    tlkapi_print_fifo->wptr++;

#if (TLKAPI_DEBUG_FORCE_FLUSH_ENABLE)
    tlkapi_debug_handler();
#endif

    s_tlkapi_debug_busy = 0;

    return ret;
#else
    (void)format;

    return 0;
#endif
}
