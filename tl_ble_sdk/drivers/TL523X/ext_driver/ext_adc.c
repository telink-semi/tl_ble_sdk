/********************************************************************************************************
 * @file    ext_adc.c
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
#include "../driver.h"
#include "ext_adc.h"

/*
 * Battery voltage detection implementation for TL523X.
 * The sample flow refers to the TC321X low battery detection:
 *   power on -> wait for the reference/VBAT divider to stabilize -> sample several codes
 *   -> sort, drop 1/4 smallest and 1/4 largest codes, average the rest -> convert to mV
 *   -> power off.
 */

#define EXT_ADC_SAMPLE_NUM          16      //must be a multiple of 4, used by the 1/4 trimming average
#define EXT_ADC_SAMPLE_CHN          ADC_M_CHANNEL
#define EXT_ADC_SETTLE_TIME_US      200     //wait for Vref/VBAT divider to stabilize after power on

static adc_chn_cfg_t  ext_adc_chn_cfg;
static hal_adc_mode_e ext_adc_mode = HAL_ADC_MODE_VBAT;
static signed short   ext_adc_sample_buffer[EXT_ADC_SAMPLE_NUM] __attribute__((aligned(4)));

/**
 * @brief       Sort the sample codes and get the average value.
 * @param[in]   sample_buffer - pointer to the sample code buffer
 * @return      average sample code
 * @note        Abandon 1/4 smallest and 1/4 largest codes before averaging.
 */
static signed short ext_adc_sort_and_get_average_code(signed short *sample_buffer)
{
    int i, j;
    int code_average = 0;
    signed short temp;

    /**** insert sort ****/
    for (i = 1; i < EXT_ADC_SAMPLE_NUM; i++) {
        if (sample_buffer[i] < sample_buffer[i - 1]) {
            temp = sample_buffer[i];
            sample_buffer[i] = sample_buffer[i - 1];
            for (j = i - 1; j >= 0 && sample_buffer[j] > temp; j--) {
                sample_buffer[j + 1] = sample_buffer[j];
            }
            sample_buffer[j + 1] = temp;
        }
    }

    /**** get average value from raw data (abandon 1/4 small and 1/4 big data) ****/
    for (i = EXT_ADC_SAMPLE_NUM >> 2; i < (EXT_ADC_SAMPLE_NUM - (EXT_ADC_SAMPLE_NUM >> 2)); i++) {
        code_average += sample_buffer[i];
    }

    return (signed short)(code_average / (EXT_ADC_SAMPLE_NUM >> 1));
}

/**
 * @brief ADC HAL layer initialization (external interface)
 * @param adc_cfg [in] Pointer to ADC main configuration struct
 * @return hal_adc_status_e Initialization result (HAL_SD_ADC_OK if successful)
 */
hal_adc_status_e ext_adc_init(const hal_adc_cfg_t *adc_cfg)
{
    if (adc_cfg == NULL) {
        return HAL_SD_ADC_ERR_PARAM;
    }

    /* DMA mode is not implemented, NDMA polling mode uses 0xFF for "no DMA" */
    if (adc_cfg->adc_mode == HAL_ADC_MODE_GPIO && adc_cfg->dma_chn != 0xFF) {
        return HAL_SD_ADC_ERR_MODE;
    }

    ext_adc_mode = adc_cfg->adc_mode;

    /*
     * Same as the TL523X ADC demo in tl_platform_src: 1/4 pre-scale so that a pin
     * driven to VBAT (up to ~3.6V) does not saturate the 1.2V reference.
     * In VBAT mode adc_channel_sample_init() forces pre_scale back to ADC_PRESCALE_1
     * together with the internal 1/4 divider.
     */
    ext_adc_chn_cfg.pre_scale   = ADC_PRESCALE_1F4;
    ext_adc_chn_cfg.sample_freq = ADC_SAMPLE_FREQ_96K;

    switch (adc_cfg->adc_mode) {
        case HAL_ADC_MODE_GPIO:
            ext_adc_chn_cfg.input_p = adc_cfg->gpio_cfg.input_p;
            ext_adc_chn_cfg.input_n = adc_cfg->gpio_cfg.input_n;
            break;

        case HAL_ADC_MODE_VBAT:
            /* adc_channel_sample_init() will force input_p/input_n/pre_scale in VBAT mode */
            ext_adc_chn_cfg.input_p = ADC_VBAT_P;
            ext_adc_chn_cfg.input_n = ADC_GND_N;
            break;

        default:
            return HAL_SD_ADC_ERR_MODE;
    }

    adc_init(ADC0, NDMA_M_CHN);
    adc_channel_sample_init(ADC0,
                            (adc_cfg->adc_mode == HAL_ADC_MODE_VBAT) ? ADC_VBAT_MODE : ADC_GPIO_MODE,
                            EXT_ADC_SAMPLE_CHN,
                            &ext_adc_chn_cfg);

    if (adc_cfg->adc_mode == HAL_ADC_MODE_GPIO) {
        /*
         * GPIO mode: the pin must be driven high externally/inside the chip so that its
         * voltage equals VBAT, then ADC measures this high level.
         */
        gpio_pin_e pin = (gpio_pin_e)(ext_adc_chn_cfg.input_p & 0xFFF);
        gpio_function_en(pin);
        gpio_input_dis(pin);
        gpio_output_en(pin);
        gpio_set_high_level(pin);
    }

    return HAL_SD_ADC_OK;
}

/**
 * @brief Read ADC sampling data (external interface)
 * @return signed int battery voltage, unit: mV
 */
signed int ext_adc_read_data(void)
{
    int cnt = 0;
    signed short code_average;

    /* power on and wait for the ADC reference and VBAT divider to be stable */
    adc_power_on(ADC0);
    delay_us(EXT_ADC_SETTLE_TIME_US);

    /* clear rx fifo and start sampling, the unstable first codes are discarded */
    adc_start_sample_nodma(ADC0);

    while (cnt < EXT_ADC_SAMPLE_NUM) {
        if (adc_get_rxfifo_cnt(ADC0) > 0) {
            /* bit[15:12] of the TL523X raw code are channel extension bits, mask them */
            ext_adc_sample_buffer[cnt++] = adc_get_raw_code(ADC0) & 0x3FF;
        }
    }

    code_average = ext_adc_sort_and_get_average_code(ext_adc_sample_buffer);

    adc_stop_sample_nodma(ADC0);
    adc_power_off(ADC0);

    if (ext_adc_mode == HAL_ADC_MODE_VBAT) {
        return adc_calculate_voltage(ADC0, ADC_VBAT_MODE, EXT_ADC_SAMPLE_CHN, code_average);
    }

    return adc_calculate_voltage(ADC0, ADC_GPIO_MODE, EXT_ADC_SAMPLE_CHN, code_average);
}
