/********************************************************************************************************
 * @file    ext_adc.h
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

#ifndef DRIVERS_TL523X_EXT_DRIVER_EXT_ADC_H_
#define DRIVERS_TL523X_EXT_DRIVER_EXT_ADC_H_

#include "../driver.h"

/**********************************************************************************************************************
 *                                         Users can modify macros                                                   
 *********************************************************************************************************************/

#define EXT_ADC_DMA_FUNC_EN                 0   //only NDMA polling mode is implemented for TL523X

/**
 * @brief ADC working modes used by battery detection
 */
typedef enum {
    HAL_ADC_MODE_GPIO = 0,
    HAL_ADC_MODE_VBAT,
} hal_adc_mode_e;

typedef struct {
    adc_input_pch_e input_p;
    adc_input_nch_e input_n;
} ext_adc_gpio_pin_cfg_t;

/**
 * @brief Main configuration struct for ADC HAL layer initialization
 */
typedef struct {
    hal_adc_mode_e          adc_mode;    //ADC working mode (GPIO/VBAT)
    unsigned char           dma_chn;     //0xFF means no DMA, which is the only supported value
    ext_adc_gpio_pin_cfg_t  gpio_cfg;    //GPIO configuration, only used in HAL_ADC_MODE_GPIO
    void                    *hw_priv;    //not used, for compatibility with the common ADC HAL
} hal_adc_cfg_t;

/**
 * @brief Return status for ADC HAL layer functions
 */
typedef enum {
    HAL_SD_ADC_OK = 0,         //Operation successful
    HAL_SD_ADC_ERR_PARAM,      //Parameter error (null pointer/invalid mode/missing required config)
    HAL_SD_ADC_ERR_HW_INIT,    //Hardware initialization failed
    HAL_SD_ADC_ERR_MODE        //Mode not supported
} hal_adc_status_e;

/**
 * @brief Initialize ADC HAL layer (external)
 * @param adc_cfg [in] Pointer to ADC config struct
 * @return hal_adc_status_e Result (HAL_SD_ADC_OK on success)
 */
hal_adc_status_e ext_adc_init(const hal_adc_cfg_t *adc_cfg);

/**
 * @brief Power on ADC
 */
#define ext_adc_power_on()     {adc_power_on(ADC0);}

/**
 * @brief Start ADC sampling
 */
#define ext_adc_start()        {adc_start_sample_nodma(ADC0);}

/**
 * @brief Stop ADC sampling
 */
#define ext_adc_stop()         {adc_stop_sample_nodma(ADC0);}

/**
 * @brief Read ADC battery voltage
 * @return signed int battery voltage, unit: mV
 */
signed int ext_adc_read_data(void);


#endif /* DRIVERS_TL523X_EXT_DRIVER_EXT_ADC_H_ */
