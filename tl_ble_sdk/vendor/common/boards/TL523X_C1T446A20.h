/********************************************************************************************************
 * @file    TL523X_C1T446A20.h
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
#ifndef TL523X_C1T446A20_H_
#define TL523X_C1T446A20_H_



/**
 *  @brief  Keyboard Configuration
 */
#if (UI_KEYBOARD_ENABLE)   // if test pure power, kyeScan GPIO setting all disabled
    #define MATRIX_ROW_PULL                 GPIO_PIN_PULLDOWN_100K
    #define MATRIX_COL_PULL                 GPIO_PIN_PULLUP_20K
    #define KB_LINE_HIGH_VALID              0   //Drive pin output 0 when keyscan, scanpin read 0 is valid

    #define BTN_PAIR           0x1e
    #define BTN_UNPAIR         0x1f

    #define CR_VOL_UP          0xf0
    #define CR_VOL_DN          0xf1

    /**
     *  @brief  Normal keyboard map
     */
    #define KB_MAP_NORMAL {     \
        {BTN_UNPAIR, BTN_PAIR }, \
        {CR_VOL_UP,  CR_VOL_DN}, \
    }

    //////////////////// KEY CONFIG (EVK board) ///////////////////////////
    //---------------  KeyMatrix PC0/PC1/PC2/PC3 -----------------------------
    #define  KB_DRIVE_PINS  {GPIO_PC0, GPIO_PC1}
    #define  KB_SCAN_PINS   {GPIO_PC2, GPIO_PC3}

    //drive pin as gpio
    #define PC0_FUNC                AS_GPIO
    #define PC1_FUNC                AS_GPIO

    //drive pin need 100K pulldown
    #define PULL_WAKEUP_SRC_PC0     MATRIX_ROW_PULL
    #define PULL_WAKEUP_SRC_PC1     MATRIX_ROW_PULL

    //drive pin open input to read gpio wakeup level
    #define PC0_INPUT_ENABLE        1
    #define PC1_INPUT_ENABLE        1

    //scan pin as gpio
    #define PC2_FUNC                AS_GPIO
    #define PC3_FUNC                AS_GPIO

    //scan  pin need 10K pullup
    #ifndef PULL_WAKEUP_SRC_PC2
        #define PULL_WAKEUP_SRC_PC2     MATRIX_COL_PULL
    #endif
    #ifndef PULL_WAKEUP_SRC_PC3
        #define PULL_WAKEUP_SRC_PC3     MATRIX_COL_PULL
    #endif

    //scan pin open input to read gpio level
    #define PC2_INPUT_ENABLE        1
    #define PC3_INPUT_ENABLE        1

    /**
     *  @brief  Normal keyboard map
     */
    #ifndef KB_MAP_NORMAL
        #define     KB_MAP_NORMAL   {   {CR_VOL_DN,     VK_1},   \
                                    {CR_VOL_UP,     VK_2}, }
    #endif

    #ifndef KB_MAP_NUM
        #define     KB_MAP_NUM      KB_MAP_NORMAL
    #endif

    #ifndef KB_MAP_FN
        #define     KB_MAP_FN       KB_MAP_NORMAL
    #endif
#endif


/**
 *  @brief  Button Configuration
 */
#if (UI_BUTTON_ENABLE)
    /* 825X Dongle and 827X Dongle use Button */
//  #error "add button definition by yourself !"
#endif

/**
 *  @brief  LED Configuration
 */
#if (UI_LED_ENABLE)
    /* TC321X EVK use GPIO for LED: PB2/PB4/PB3/PB5 */
    #define GPIO_LED_WHITE          GPIO_PB2
    #define GPIO_LED_RED            GPIO_PB4
    #define GPIO_LED_GREEN          GPIO_PB3
    #define GPIO_LED_BLUE           GPIO_PB5

    #define PB2_FUNC                AS_GPIO
    #define PB4_FUNC                AS_GPIO
    #define PB3_FUNC                AS_GPIO
    #define PB5_FUNC                AS_GPIO

    #define PB2_OUTPUT_ENABLE       1
    #define PB4_OUTPUT_ENABLE       1
    #define PB3_OUTPUT_ENABLE       1
    #define PB5_OUTPUT_ENABLE       1

    #define LED_ON_LEVEL            1       //gpio output high voltage to turn on led
#endif

#if (DEBUG_GPIO_ENABLE)
    #define GPIO_CHN0                         GPIO_PA0
    #define GPIO_CHN1                         GPIO_PA1
    #define GPIO_CHN2                         GPIO_PA2
    #define GPIO_CHN3                         GPIO_PA4
    #define GPIO_CHN4                         GPIO_PB6
    #define GPIO_CHN5                         GPIO_PB7
    #define GPIO_CHN6                         GPIO_PD0
    #define GPIO_CHN7                         GPIO_PD1
    #define GPIO_CHN8                         GPIO_PD2
    #define GPIO_CHN9                         GPIO_PD3
    #define GPIO_CHN10                        GPIO_PD4
    #define GPIO_CHN11                        GPIO_PD5
    #define GPIO_CHN12                        GPIO_PC4
    #define GPIO_CHN13                        GPIO_PC5
    #define GPIO_CHN14                        GPIO_PC6
    #define GPIO_CHN15                        GPIO_PC7

    #define PA0_OUTPUT_ENABLE                 1
    #define PA1_OUTPUT_ENABLE                 1
    #define PA2_OUTPUT_ENABLE                 1
    #define PA4_OUTPUT_ENABLE                 1
    #define PB6_OUTPUT_ENABLE                 1
    #define PB7_OUTPUT_ENABLE                 1
    #define PD0_OUTPUT_ENABLE                 1
    #define PD1_OUTPUT_ENABLE                 1
    #define PD2_OUTPUT_ENABLE                 1
    #define PD3_OUTPUT_ENABLE                 1
    #define PD4_OUTPUT_ENABLE                 1
    #define PD5_OUTPUT_ENABLE                 1
    #define PC4_OUTPUT_ENABLE                 1
    #define PC5_OUTPUT_ENABLE                 1
    #define PC6_OUTPUT_ENABLE                 1
    #define PC7_OUTPUT_ENABLE                 1
#endif

#define TLKAPI_DEBUG_GPIO_PIN               GPIO_PA7

/* Debug log TX pin (bit-banged UART) default pad state.
 * TL523X re-runs gpio_shutdown(GPIO_ALL) + gpio_init() on every deep-retention wake (which happens
 * continuously while advertising with PM enabled). Without these settings PC7 is left as a floating
 * input during that window, so the PC UART receives continuous garbage (blank lines) between logs.
 * Keep the pin driven high (UART idle level) and give it a pull-up so it also idles high while the
 * pad is shut down. */
#define PA7_FUNC                            AS_GPIO
#define PA7_INPUT_ENABLE                    0
#define PA7_OUTPUT_ENABLE                   1
#define PA7_DATA_OUT                        1
#define PULL_WAKEUP_SRC_PA7                 GPIO_PIN_PULLUP_1M


/**
 *  @brief  Battery_check Configuration
 */
#if (BATT_CHECK_ENABLE)
    /* TL523X SAR-ADC supports sampling VBAT directly through the internal 1/4 divider */
    #define VBAT_CHANNEL_EN                 1

    #if VBAT_CHANNEL_EN
        /**     The battery voltage sample range is 1.8~3.5V    **/
    #else
        /**     if the battery voltage > 3.6V, should take some external voltage divider    **/
        #define ADC_INPUT_PIN_CHN_P             ADC0_GPIO_PB6P
        #define ADC_INPUT_PIN_CHN_N             ADC_GND_N
    #endif
#endif



#endif /* TL523X_C1T446A20_H_ */
