## V4.2.0

### Version

* SDK Version: tl_platform_sdk V4.2.0
* Chip Version
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2/A3),TL321X(A1/A2/A3/A4),TL322X(A1/A2),TL323X(A0/A1),TL752X(A0),TL521X(A0),TL753X(A1),TL523X(A0)
* Hardware EVK Version
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20
  * TL721X: C1T315A20 In the C1T315A20_V1_5 and earlier versions, the PD4 pin used for KEY1 is not available for any functional use.
  * TL321X: C1T335A20
  * TL322X: C1T371A20
  * TL323X: C1T388A20
  * TL752X: C1T387A20
  * TL521X: C1T416A20
  * TL753X: C1T440A20
  * TL523X: C1T447A20
* Hardware AIOT_DK1 Version
  * C1TXA104
* Demo Platform Requirements

  | Demo Name       | Main Board | Sub-Board            |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC1/AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |

* Toolchain Version
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc))
  - TLSR922x/TLSR952x(B92), TL322x, TL323x, TL521x, TL721x, TL751x, TL752x, TL753x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc))
  - TL523X: gcc14(xPack GNU RISC-V GCC14.2 (riscv-none-elf)) [Only Telink VS Code Extension]

* IDE
  - [Telink IoT Studio](https://www.telink-semi.com/development-tools)
  - [Telink VS Code Extension](https://marketplace.visualstudio.com/items?itemName=Telink.tlk)

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### Note
* The key words **MUST**, **MUST NOT**, **SHOULD**, and **MAY** in this release note are to be interpreted as described in [RFC 2119](https://www.rfc-editor.org/rfc/rfc2119).

### Features
* **lpd**
  * (TL323X): Add interrupt mode for lpd power-down protection.(merge_requests/@3064)
* **adc**
  * (TL753X): add adc demo and calibration logic.(merge_requests/@2748)
* **pm**
  * (B92/TL321x/TL322x/TL323x/TL521x/TL721x/TL751x/TL753x): Added a pad filter wake source, When using the timer or the pad filter for wake-up, the filtering function will be enabled. (merge_requests/@3161)
  * (TL753X): Add pad wake-up 10K pull up Mistake Proofing. (merge_requests/@3070/@3120)
* **audio**
  * (TL753X):Audio DAC select DRV_CODEC_DAC_NG_ENABLE macro, which has best DAC SNR performance. (merge_requests/@3073)
  * (TL753X):The Audio DAC enables the DSS and NG related registers by default; Set I2S clk enalbe at audio_i2s_config_init interface. (merge_requests/@3095)
  * (TL753X):When PLL0 is configured to 240M Hz, the audio aclk can be configured to 40M Hz.(merge_requests/@3139)
  * (TL753X):Added audio_hac_set_out_data_rate interface and update audio_hac_set_in_data_rate inteface. (merge_requests/@3167)
* **rf**
  * (TL321X): Added PTA-related drivers and adapted the demo accordingly. (merge_requests/@3086)
  * (TL322X): Added the rf_set_pri_4M_mode/rf_set_pri_6M_mode interfaces for setting private 4M/6M mode. (merge_requests/@3138)
* **can**
  * (TL322X): Optimize the CAN timing configuration interface. (merge_requests/@3098)
* **spi**
  * (TL322X): Add spi_get_baudrate interface, which returns the SPI clock actually configured in hardware. (merge_requests/@3145)
* **flash**
  * (B91/B92/TL721X/TL751X/TL321X/TL322X/TL323X/TL753X/TL521X): Add the `flash_erase_handler_t` type and the `flash_erase_by_sector` function pointer to the flash driver, so the sector erase implementation can be switched at runtime, The pointer is initialized to `flash_erase_sector`.(merge_requests/@3223)
* **uart**
  * (B91/B92/TL721X/TL751X/TL321X/TL322X/TL323X/TL752X/TL752X/TL521X): Add API to read actual hardware baud rate. (merge_requests/@3140)
* **i2c**
  * (B91/B92/TL321X/TL721X/TL322X/TL323X/TL521X/TL751X/TL753X): Add the `i2c_master_trigger_stop()` interface, which launches a STOP cycle immediately so that the application can terminate the current transfer (for example when a NACK is received) without writing `reg_i2c_sct1` directly. The I2C demos (V1.0/V1.1) are updated to use this interface. (merge_requests/@3212)
* **link**
  * (TL321X)：Update link file and startup file to support different sram size quickly configure.(merge_requests/@3165)
* **flash**
  * (TL322X) Added erase suspend/resume support: `flash_erase_suspend()`, `flash_erase_resume()` and `flash_is_suspend()`, so that an interrupt can read flash while a sector/block erase is in progress. It is optional and only useful when the erase latency must be bounded; only GD25LQ16E and GD25LQ80E are supported, and a project that uses it must re-evaluate it when the flash model changes. It is compiled out by default and enabled per project with `FLASH_ERASE_SUSPEND_ENABLE`. In the suspend window only the read interfaces are supported: a program/erase call made there waits for the erase to finish and therefore hangs, buffer the data in RAM and write it after the resume. On a handshake timeout `flash_erase_suspend()`/`flash_erase_resume()` return `DRV_API_TIMEOUT` instead of `DRV_API_FAILURE`: SUCCESS/FAILURE means XIP is available, while TIMEOUT means the erase is still running with XIP disabled, flash must not be touched until a later retry. Two suspend requests must also be at least 100us apart. (merge_requests/@2534)
  * (TL322X) Added a timeout to every program/erase operation. It is counted in status polling loops, so the driver needs no clock and works before the clock is configured: `FLASH_BUSY_TIMEOUT_LOOPS` for the operation itself, `FLASH_SUSPEND_TIMEOUT_LOOPS` for the suspend/resume handshake. (merge_requests/@2534)
  * (TL322X) Added the weak function `flash_timeout_handler()` to choose the recovery policy after a timeout. The library default returns `FLASH_TIMEOUT_RECOVER_WAIT`, which keeps polling until the device is idle and never resets the chip by itself, the watchdog is the upper bound; reimplement it and return `FLASH_TIMEOUT_RECOVER_RESET` to reset through `drv_timeout_handler()`. The command, address and MSPI error flags of the timed-out operation are kept in `g_flash_timeout_info`. A reset done this way is reported as `DRV_API_ERROR_TIMEOUT_FLASH`, readable after reboot with `drv_get_error_code()`. (merge_requests/@2534)
  * (TL322X) Added `flash_get_mspi_error()`, which returns the MSPI error flags left by an XIP / manual command conflict. It only reads registers and never accesses flash, so it is safe to call with XIP disabled, including from an exception handler. (merge_requests/@2534)
  * (TL322X) Added `flash_erase_sector_ex()` and `flash_page_program_ex()`, which return `drv_api_status_e`. The existing interfaces keep their names and parameters. (merge_requests/@2534)
  * (TL322X) Added the `flash_write_ac.link` link script, the `FLASH_WRITE_AC` (RAM image) and `FLASH_WRITE_AC_Demo` (firmware) project configurations, and the `flash_boot.link` window assertions, for scenarios where flash erase and program are separated from the bootloader. (merge_requests/@3257)
* **ctb**
  * (TL322X): Optimize the CTB interface. Refactor the code by splitting ctb_init into separate interfaces: ctb_init, ctb_enable, and ctb_irq_enable, making it more flexible to use.(merge_requests/@3159)
* **sd adc**
  * (TL323X): Added temperature sensor calibration. The calibration value is read from flash (priority) or efuse and applied to the temperature conversion.(merge_requests/@3102) 
* **lpd**
  * (TL753X) Add LPD Flash power‑down protection feature to improve system robustness.(merge_requests/@2904) 

### Bug Fixes
* **rf**
  * (TL322X/TL321X/TL323X/TL721X/TL751X/TL721X/TL521X): Fixed the issue where CRC-related configurations are reset during rate switching among BLE/Private/Zigbee modes. (merge_requests/@3069)(merge_requests/@3110)(merge_requests/@3130)(merge_requests/@3198)
    * Detailed description: After the mode initialization is completed and relevant CRC configurations including CRC length, initial value, and polynomial are modified, switching the RF mode and calling the initialization function again (such as rf_set_ble_1M_mode under BLE mode)will reset the customized CRC-related configurations.
    * Fixing effect: After the modification, the CRC-related parameters configured by the upper layer are not overwritten.
    * Update suggestion: Must update to this release.

  * (TL322X)Fixed the issue where communication anomalies occurred in 4M/6M modes after modifying the MI value by calling rf_set_rx_modulation_index/rf_set_tx_modulation_index.(merge_requests/@3114)
    * Detailed description:After setting the modulation index (MI) to 0.32 via rf_set_rx_modulation_index / rf_set_tx_modulation_index in 4M/6M mode, a communication failure occurs.
    * Fixing effect: After the modification, in 4M/6M mode, setting the MI value via rf_set_rx_modulation_index / rf_set_tx_modulation_index no longer causes communication failures.
    * Update suggestion: Customers who use 4M/6M mode and modify the MI value MUST update to this release.

  * (TL521X): Fixed the abnormal old path channel issue in BLE S2/S8 mode.(merge_requests/@3182)
    * Detailed description: In BLE S2/S8 mode, using the old path channel causes communication abnormalities.
    * Fixing effect: After the modification, enabling the old path channel in BLE S2/S8 mode will not cause communication abnormalities.
    * Update suggestion: Customers who use BLE S2/S8 mode and enable the old path channel must update to this version.

  * (TL321X/TL323X)Fix the issue that PLL frequency locking anomaly may occur in subsequent manual tx calls.(merge_requests/@3138)
    * Detailed description:An RF frequency anomaly issue may occur when calling rf_set_txmode() directly to transmit packets after initialization is completed.
    * Fixing effect: After the fix, calling rf_set_txmode() to transmit packets after initialization is completed works normally.
    * Update suggestion: Must be updated.

  * (TL751X)Fix RF_Demo compile error.(merge_requests/@3270)
    * Detailed description:RF_Demo fails to compile because the function rf_set_crc_config() is undefined. The function definition has now been added to rf_common.h.
    * Fixing effect: After the fix, RF_demo compiles successfully.
    * Update suggestion: Must be updated.
    
* **flash**
  * (TL322X) Fixed the issue where flash reads may be abnormal after calling the suspend interface.(merge_requests/@3232)
    * Detailed description: After calling flash_erase_suspend() during a flash erase, flash may not be in the IDLE state, which causes abnormal flash data reads.
    * Fixing effect: After the fix, the flash_erase_suspend interface waits until flash is in the IDLE state before returning, ensuring normal flash reads.
    * Update suggestion: Customers who use the flash suspend/resume feature MUST update to this release.

* **i2c**
  * (B91/B92/TL321X/TL721X/TL322X/TL323X/TL521X/TL751X/TL753X): Fix the issue where `i2c_get_master_wr_status()` returned the raw register value instead of the `i2c_master_wr_e` enumeration. (merge_requests/@3212)
    * Detailed description: The interface returned `reg_i2c_sct1 & FLD_I2C_LS_ID_R` directly. When the read bit (0x40) was set, it returned 0x40, which is not equal to `I2C_MASTER_READ` (1), so the read-direction branch of the master NACK interrupt handler could never be entered and the NACK handling of a read transfer was never executed.
    * Fixing effect: The interface now returns I2C_MASTER_WRITE/I2C_MASTER_READ, so the master NACK interrupt can correctly distinguish the read and write direction and handle the NACK accordingly.
    * Update suggestion: Customers who call `i2c_get_master_wr_status()` or rely on the master NACK interrupt handler MUST update to this release.
  * (TL751X/TL753X): Unify the master and slave RX DMA channel into a single `i2c_dma_rx_chn` variable. (merge_requests/@3212)
    * Detailed description: The driver kept the master and slave RX DMA channel in two separate variables (`i2c_master_dma_rx_chn` and `i2c_slave_dma_rx_chn`). On TL751X/TL753X, `i2c_set_rx_dma_config()` only assigned the master variable; the slave variable was never initialized and kept the default value 0, so the slave RX DMA always used DMA channel 0 instead of the channel configured by the application.
    * Fixing effect: After the fix, master and slave RX share `i2c_dma_rx_chn`; the channel set by `i2c_set_rx_dma_config()` takes effect for both master and slave, and the slave no longer unexpectedly occupies DMA channel 0.
    * Update suggestion: Customers who use the I2C slave RX DMA on TL751X/TL753X MUST update to this release.
* **audio**
  * (TL753X)Fix audio distortion for small signals after enabling the DAC DSS function.(merge_requests/@3167)
    * Detailed description:Adjusted the DSS threshold from 56 to 70 in audio_codec_output_init interface to resolve audio distortion under small signals.
    * Fixing effect: After the fix, audio output is normal for small signals.
    * Update suggestion: Must be updated.
* **sd adc**
  * (TL323X): Fixed the ADC calibration variable definitions so they are not lost after deep retention wake-up.
    * Detailed description: The ADC calibration flags in efuse.c were defined as normal global variables, so they were lost after deep retention wake-up and reverted to their default values, leading to incorrect calibration decisions.
    * Fixing effect: The ADC calibration variables are now placed in the retention RAM (`_attribute_data_retention_sec_`) and are preserved across deep retention wake-up.
    * Update suggestion: Customers who use deep retention sleep together with ADC calibration MUST update to this release.
* **flash**
  * (TL323X): Added the missing 256K flash support in the calibration address definitions (cap value and IEEE address ).
    * Detailed description: The calibration address table in calibration.h/calibration.c did not define the 256K flash entries, so on 256K flash devices the cap value and IEEE addresscould not be read.
    * Fixing effect: The 256K flash addresses are now defined and the FLASH_SIZE_256K case is handled, so calibration values are read correctly on 256K flash.
    * Update suggestion: Customers using 256K flash MUST update to this release.
* **sar adc**
  * (TL321X/TL721X/TL322X/TL751X/TL521X/TL522X/TL523X/TL753X)Enabling the ADC function, running it, and then disabling it results in approximately 80μA of extra current consumption compared to the scenario where the ADC was never enabled.(merge_requests/@3185)
    * Detailed description: Since the VBATDIV voltage divider circuit operates independently of the ADC power supply, it must be disabled after sampling to prevent static current loss. The optimized adc_power_off interface now shuts down VBATDIV, and there is no need to reconfigure the ADC the next time it is used.
    * Fixing effect: After the fix, there is no extra current consumption when the ADC is disabled after being enabled and run, compared to the scenario where the ADC was never enabled.
    * Update suggestion: Must be updated.

* **audio demo**
  * (TL753X): Fix the compile errors of AUDIO_Demo V1.4.(merge_requests/@3225)
    * Detailed description: app_anc.c referenced the undefined debug variable AAAAA_DEBUG1, and app_codec.c/app_mix.c called pm_audio_pll_power_down() without a declaration when the PLL0 audio clock source is selected, so these audio demos failed to compile.
    * Fixing effect: The debug code is removed and the missing declaration is added, so AUDIO_Demo V1.4 builds and runs normally.
    * Update suggestion: Customers who use AUDIO_Demo V1.4 MUST update to this release.

* **USB0**
  * (TL753X) Remove the configuration of PA3 and PA4 during USB0 initialization. (merge_requests/@3258)
    * Detailed description: During USB0 initialization, PA3 and PA4 were configured as floating; when using USB0 on the TL753X, no configuration of PA3 and PA4 is required.
    * Fix effect: Remove the configuration of PA3 and PA4 during USB0 initialization.
    * Update recommendation: Customers using PA3/PA4 and USB0 simultaneously must update.

* **USB0/USB1**
  * (TL753X) Update the status check before USB power-on. (merge_requests/@3088)
    * Detailed description: When turning on USB power, there was no check whether the power was already on, causing the USB that was initialized first to be reset when USB0 and USB1 are used simultaneously.
    * Fix effect: Check whether the power is already on before turning it on; if already on, do nothing.
    * Update recommendation: Customers using USB0 and USB1 simultaneously must update.

* **trng**
  * (TL323X) Fix an issue where, when TRNG_MODE is set to TRUE_RANDOM_MODE, the first 32 bytes are always the same after each reset. (merge_requests/@3283)
    * Detailed description: When TRNG_MODE is set to TRUE_RANDOM_MODE, the value returned by trng_rand after each reset is the same as the one generated after the previous reset.
    * Fix effect: After the fix, the first 32 bytes are also random after each reset.
    * Update recommendation: Customers using trng must update.

### Refactoring
* **pm**
  * (B91/B92/TL321x/TL322x/TL323x/TL521x/TL721x/TL751x/TL753x): Renamed sys_reboot to tlk_sys_reboot. This is a code adjustment made to prevent the function name sys_reboot from colliding with a customer's function; it does not affect upper-layer usage. (merge_requests/@3199)
* **rf**
  * (TL321X/TL323X/TL721X): Refactored and optimized all Fast Settle-related APIs; for consecutively addressed RF registers, read/write operations are coalesced into burst accesses. (merge_requests/@3111)
  * (TL322X/TL321X/TL323X/TL721X/TL751X/TL721X/TL521X): Updated the comments of the rf_set_tx_wait_time/rf_set_rx_wait_time interfaces; added the __attribute__((optimize("-fno-tree-switch-conversion"))) attribute to the rf_set_ble_chn and rf_set_chn interfaces, and added the _attribute_ram_code_sec_noinline_ attribute to the rf_set_ble_chn interface.(merge_requests/@3198)
  * (TL322X): Refactored rf_fast_settle_get_val API in RF_FAST_SETTLE_TEST case. (merge_requests/@3256)
* **audio**
  * (TL753X): Optimize the internal timing of the audio initialization interface. (merge_requests/@3204,merge_requests/@3264)
* **exception**
  * (B91/B92/TL321X/TL721X/TL751X/TL521X/TL322X/TL323X/TL752X/TL753X): Moved exception.c/exception_n22.c from demo/vendor/common/<chip> to chip/<chip>/drivers (chip/tl752x/driver for TL752X), so that the exception handling code belongs to the driver layer. The Eclipse project linked resources are updated to the new paths; projects that reference the old paths in custom build scripts MUST update them as well. The trap CSR snapshot is now taken at the beginning of trap_entry() instead of in except_handler(), so the mtval/mepc/mstatus/mcause/mdcause values are captured for every trap, including interrupts.(merge_requests/@3174)
* **rf**
  * (B91/B92/TL321X/TL721X/TL751X/TL521X/TL322X/TL323X/TL752X/TL753X): Enabled __always_inline force-inlining for several functions to reduce call overhead. No API or behavioral changes. (merge_requests/@3198)
* **lpd**
  * (TL521X):Adjust LPD level to 1.703 V to prevent the minimum operating voltage of a few chips from going above 1.8 V with LPD enabled, and preserve Flash low-voltage protection.(merge_requests/@3234)
* **flash**
  * (B91/B92/TL751X/TL721X/TL321X/TL322X/TL323X/TL752X/TL521X/TL753X): Added the flash erase/write endurance remarks to the flash driver interfaces. The data-area erase/program interfaces (flash_erase_sector/flash_erase_block_32k/flash_erase_block_64k/flash_page_program/flash_quad_page_program and the internal flash_write helper) now note that the erase/write endurance of the flash data area is 100,000 cycles and that read operations do not affect the endurance, and suggest wear-leveling for applications that frequently update data; the status-register interfaces (flash_write_status and the flash_write_status_mid*/flash_lock_mid*/flash_unlock_mid* series under the drivers/flash folder) now note that the erase/write endurance of the status registers is also 100,000 cycles and that exceeding this limit may cause the status register data to be stored incorrectly. A file-level endurance statement is also added to flash.h (hal_flash.h for TL752X).(merge_requests/@3248)

### BREAKING CHANGES
* **can** 
    * (TL322X/TL521X) canfd_cal_timing_config/can_cal_timing_config: Since the sampling point is provided as a range, remove the `sampling_rate` parameter. Pass parameters via the `rate_cfg` member of the structure.(merge_requests/@3024)
* **system** 
  * (TL323X/TL321X/TL721X) Delete interface clock_mspi_clk_config/clock_cclk_hclk_pclk_config/pm_set_power_mode。(merge_requests/@3058)(merge_requests/@3193)
* **rf** 
  * (TL322X/TL321X/TL323X/TL721X/TL751X/TL721X/TL521X): Removed the rf_crc_config struct array; CRC configuration is now done via RF_CRC_CONFIG_DEFAULT_PTR(idx) or customized. (merge_requests/@3198)
* **lpc**
  * (TL322X) Fixed the issue that the DMA source data of `lpc_pem_flash_prot_config()` was a local stack variable, and changed the usage of this function. (merge_requests/@3214)
    * Detailed description: The DMA source data was a local stack variable of `lpc_pem_flash_prot_config()`. The DMA reads the source address at the time of the LPC/PEM trigger, but the stack had been freed after the function returned, so an unpredictable value was written to reg_rst(SC+0x20) during power-down and the flash protection did not work as expected. In addition, lpc_pem_flash_prot_config() no longer calls pem_init() internally, so pem_init() MUST be called once before lpc_pem_flash_prot_config(), and MUST NOT be called again after the LPC protection is enabled(such as when using other PEM channels), otherwise the whole PEM module will be reset and the power-down protection will fail.
    * Fixing effect: The DMA source is now the fixed RAM address 0x10 reserved by the cstartup (the address and value are defined by the `LPC_FLASH_PROT_VALUE_ADDR`/`LPC_FLASH_PROT_REG_RST_VALUE` macros in `lpc_flash_prot.h`, shared by cstartup_flash.S/cstartup_nvm.S/cstartup_ram.S), which is initialized at every cold boot/image download, so the value written to reg_rst is always 0x80810880.
    * Update suggestion: Customers using LPC power down protection feature MUST update to this release, and MUST call pem_init() once before lpc_pem_flash_prot_config(). In multi-boot projects, all firmwares in the boot chain MUST reserve the same RAM address; customers with custom cstartup copies MUST update them as well.
* **sd adc** 
  * (TL323X) `sd_adc_calculate_temperature()` adds a new parameter `type` (`sd_adc_result_type_e`) to support both TEMP_VALUE and TEMP_VALUE_10X result types. Callers MUST change `sd_adc_calculate_temperature(code)` to `sd_adc_calculate_temperature(code, type)`.
* **qdec**
  * (TL322X): Add support for a second QDEC module (QDEC1), selected via the new `qdec_num_e` parameter.(merge_requests/@3275)
  * Detailed description: A second QDEC channel has been added, so the qdec_set_pin/qdec_set_mode/qdec_clk_en/qdec_get_count_value/qdec_reset/qdec_set_debouncing interfaces have a new num (qdec_num_e, QDEC0/QDEC1) parameter for selecting the QDEC module. Callers must update their existing calls, e.g. changing qdec_set_mode(mode) to qdec_set_mode(num, mode).
  * Update suggestion: If using the second QDEC, it must be updated.
### Performance Improvements
* **ir**
  * (TL321X/TL721X/TL322X): Optimize the IR learning distance to improve the performance of infrared signal reception and enhance the reliability of remote control learning functionality.(merge_requests/@2577)
* **sys**
  * (TL521X/TL323X): Optimized the RF performance and added a setting interface for the peak current range in pm.h. (merge_requests/@3106)(merge_requests/@3143)
* **rf**
  * (TL321X): Optimize the RX PER performance for Zigbee and 2M modes when the transmit power is low. (merge_requests/@3179)
* **mspi**
  * (TL753X): Enable the XIP timeout function by default in the D25F startup file to save power.(merge_requests/@3296)

## V4.2.0

### 版本

* SDK 版本: tl_platform_sdk V4.2.0
* 芯片版本
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2/A3),TL321X(A1/A2/A3/A4),TL322X(A1/A2),TL323X(A0/A1),TL521X(A0),TL753X(A1)
* 硬件评估板版本
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20
  * TL721X: C1T315A20 在C1T315A20_V1_5及之前版本中，KEY1所使用的PD4引脚无法作为任何功能使用。
  * TL321X: C1T335A20
  * TL322X: C1T371A20
  * TL323X: C1T388A20
  * TL323X: C1T387A20
  * TL521X: C1T416A20
  * TL753X: C1T440A20
  * TL523X: C1T447A20
* 硬件AIOT_DK1版本
  * C1TXA104
* Demo平台要求

  | 示例名称        | 主板       | 子板                 |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |

* 工具链版本
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc))
  - TLSR922x/TLSR952x(B92), TL322x, TL323x, TL521x, TL721x, TL751x, TL752x, TL753x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc))

* IDE
  - [Telink IoT Studio](https://www.telink-semi.com/development-tools)
  - [Telink VS Code Extension](https://marketplace.visualstudio.com/items?itemName=Telink.tlk)

<hr style="border-bottom:2.5px solid rgba(36, 190, 62, 1)">

### Features
* **lpd**
  * (TL323X): 新增lpd下电保护的中断模式。(merge_requests/@3064)
* **adc**
  * (TL753X): 增加adc demo和校准逻辑。(merge_requests/@2748)
* **pm**
  * (B92/TL321x/TL322x/TL323x/TL521x/TL721x/TL751x/TL753x): 新增PAD滤波唤醒源，当使用timer或者pad滤波唤醒时，会自动开启PAD滤波功能. (merge_requests/@3161)
  * (TL753X): 新增PAD唤醒防呆机制，不允许配置为10K上拉唤醒. (merge_requests/@3070/@3120)
* **audio**
  * (TL753X): Audio DAC选用DRV_CODEC_DAC_NG_ENABLE宏，这种场景下，DAC有最好的SNR性能. (merge_requests/@3073)
  * (TL753X): Audio DAC默认使能DSS和NG相关寄存器; 在audio_i2s_config_init接口中配置I2S时钟使能. (merge_requests/@3095)
  * (TL753X): 支持PLL0配置为240M Hz时钟时，可将audio aclk配置为40M Hz.(merge_requests/@3139)
  * (TL753X): 增加audio_hac_set_out_data_rate接口以及更新了audio_hac_set_in_data_rate接口. (merge_requests/@3167)
* **rf**
  * (TL321X): 新增PTA相关接口及demo适配。 (merge_requests/@3086)
  * (TL322X): 新增rf_set_pri_4M_mode/rf_set_pri_6M_mode接口，用于设置private 4M/6M模式。(merge_requests/@3138)
* **can**
  * (TL322X): 优化CAN时序配置接口。 (merge_requests/@3098)
* **spi**
  * (TL322X): 新增spi_get_baudrate接口，用于返回硬件实际配置的SPI时钟. (merge_requests/@3145)
* **flash**
  * (B91/B92/TL721X/TL751X/TL321X/TL322X/TL323X/TL753X/TL521X)：flash 驱动新增 `flash_erase_handler_t` 类型和 `flash_erase_by_sector` 函数指针，用于在运行期切换扇区擦除实现，该指针默认指向 `flash_erase_sector`。(merge_requests/@3223)
* **uart**
  * (B91/B92/TL721X/TL751X/TL321X/TL322X/TL323X/TL752X/TL752X/TL521X)：新增获取硬件实际波特率的接口。(merge_requests/@3140)
* **i2c**
  * (B91/B92/TL321X/TL721X/TL322X/TL323X/TL521X/TL751X/TL753X)：新增 `i2c_master_trigger_stop()` 接口，用于立即发起 STOP 时序，应用层无需直接配置 `reg_i2c_sct1` 即可在异常（如收到 NACK）时终止当前传输；I2C demo（V1.0/V1.1）同步改用该接口。(merge_requests/@3212)
* **link**
  * (TL321X)：更新link文件和启动文件，支持不同sram size快速适配。(merge_requests/@3165)
* **flash**
  * (TL322X) 新增擦除挂起/恢复接口 `flash_erase_suspend()`、`flash_erase_resume()` 和 `flash_is_suspend()`，擦除过程中中断可以读 flash。该功能为可选项，仅在需要对擦除时间做严格限制时才有意义；目前仅支持 GD25LQ16E、GD25LQ80E，使用该功能的项目在更换 flash 型号时必须重新评估。该功能默认关闭，需要使用它的项目通过 `FLASH_ERASE_SUSPEND_ENABLE` 打开。挂起期间只支持读接口：此时发起编程/擦除会一直等到擦除结束，因此会卡住，需要保留的数据先在 RAM 缓冲，恢复擦除后再写入。挂起/恢复握手超时返回 `DRV_API_TIMEOUT` 而非 `DRV_API_FAILURE`：SUCCESS/FAILURE 表示 XIP 可用，TIMEOUT 表示擦除仍在进行且 XIP 保持关闭，必须等到后续重试，期间不可访问 flash。两次挂起之间还需至少间隔 100us。 (merge_requests/@2534)
  * (TL322X) 所有编程/擦除操作增加了超时保护。超时按状态轮询次数计算，不依赖时钟，时钟初始化前也能用：`FLASH_BUSY_TIMEOUT_LOOPS` 用于操作本身，`FLASH_SUSPEND_TIMEOUT_LOOPS` 用于挂起/恢复握手。(merge_requests/@2534)
  * (TL322X) 新增弱函数 `flash_timeout_handler()`，用于选择超时后的处置策略。库内默认实现返回 `FLASH_TIMEOUT_RECOVER_WAIT`，即一直等到器件空闲、驱动自身不复位，由看门狗兜底；用户重新实现并返回 `FLASH_TIMEOUT_RECOVER_RESET` 可通过 `drv_timeout_handler()` 复位。超时操作的命令、地址和 MSPI 错误标志保存在 `g_flash_timeout_info` 中。该方式复位的错误码为 `DRV_API_ERROR_TIMEOUT_FLASH`，重启后可通过 `drv_get_error_code()` 读取。 (merge_requests/@2534)
  * (TL322X) 新增 `flash_get_mspi_error()`，用于读取 XIP 与手动命令冲突留下的 MSPI 错误标志。该接口只读寄存器、不访问 flash，XIP 关闭时（包括异常处理器中）也可安全调用。 (merge_requests/@2534)
  * (TL322X) 新增 `flash_erase_sector_ex()` 和 `flash_page_program_ex()`，返回 `drv_api_status_e`。原有接口的名称和参数不变。 (merge_requests/@2534)
  * (TL322X) 新增`flash_write_ac.link`链接脚本、`FLASH_WRITE_AC`（RAM 镜像）和`FLASH_WRITE_AC_Demo`（固件）工程配置，以及`flash_boot.link`中的窗口断言，用于将flash擦写代码从bootloader中剥离的场景。 (merge_requests/@3257)
* **ctb**
  * (TL322X): 优化代码，将ctb_init分离成ctb_init、ctb_enable、ctb_irq_enable接口，使用更加灵活。 (merge_requests/@3159)
* **sd adc**
  * (TL323X): 新增温度传感器校准，校准值从 flash（优先）或 efuse 读取，并应用到温度换算。(merge_requests/@3102) 
* **lpd**
  * (TL753X) 添加lpd flash下电保护功能，提高鲁棒性。(merge_requests/@2904)

### Bug Fixes
* **rf**
  * (TL322X/TL321X/TL323X/TL721X/TL751X/TL721X/TL521X)：解决了BLE/Private/Zigbee模式下不同速率切换过程中CRC相关配置会被复位。(merge_requests/@3069)(merge_requests/@3110)(merge_requests/@3130)(merge_requests/@3198)
    * 详细描述： 当模式初始化完成之后并对CRC长度/初始值/多项式等相关配置进行修改，切换模式再次调用初始化（如BLE模式下rf_set_ble_1M_mode等）会导致已设置的CRC相关配置被复位。
    * 修复效果： 修改后上层配置的CRC相关参数不会被覆盖。
    * 更新建议： 必须更新。

  * (TL322X)修复了调用rf_set_rx_modulation_index/rf_set_tx_modulation_index修改MI值后4M/6M通信异常的问题。(merge_requests/@3114)
    * 详细描述：在4M/6M模式下，通过调用rf_set_rx_modulation_index / rf_set_tx_modulation_index设置MI值为0.32后，会导致通信异常。
    * 修复效果：修改后在4M/6M模式下，通过调用rf_set_rx_modulation_index / rf_set_tx_modulation_index设置MI值不会导致通信异常。
    * 更新建议：使用到4M/6M模式并修改MI值的客户必须更新到该版本。

  * (TL521X)修复了BLE S2/S8模式下old path通路异常问题。(merge_requests/@3182)
    * 详细描述：在BLE S2/S8模式下，使用old path通路会导致通信异常。
    * 修复效果：修改后在BLE S2/S8模式下，old path通路启用不会导致通信异常。
    * 更新建议：使用到BLE S2/S8模式并启用old path通路的客户必须更新到该版本。

  * (TL321X/TL323X)修复后续调用 manual tx 可能出现的 PLL 锁频异常的问题。(merge_requests/@3138)
    * 详细描述：在调用完初始化后直接调用rf_set_txmode();进行发包会出现RF频率异常的问题。
    * 修复效果：修复后在初始化完成后调用rf_set_txmode();进行发包功能正常。
    * 更新建议：必须更新。

  * (TL751X)修复了 RF_Demo 编译报错.(merge_requests/@3270)
    * 详细描述：因为 rf_set_crc_config() 函数未定义，编译 RF_DEMO 时会报错。该函数定义现在已添加在 rf_common.h 中。
    * 修复效果：修复后 RF_Demo 编译正常。
    * 更新建议：必须更新。

* **flash**
  * (TL322X)修复调用suspend接口后flash可能出现读取异常的问题。(merge_requests/@3232)
    * 详细描述：在flash擦除期间调用flash_erase_suspend()后，flash可能处于非IDLE状态，会导致flash数据读取异常;。
    * 修复效果：修复后调用flash_erase_suspend接口会等待flash处于IDLE状态再进行返回，保证flash读取正常。
    * 更新建议：使用flash suspend/resume功能的客户必须更新。
    
* **i2c**
  * (B92/TL321X/TL721X/TL322X/TL323X/TL521X/TL751X/TL753X)：修复 `i2c_get_master_wr_status()` 返回寄存器原始值而非 `i2c_master_wr_e` 枚举的问题。(merge_requests/@3212)
    * 详细描述：原接口直接返回 `reg_i2c_sct1 & FLD_I2C_LS_ID_R`。当读标志位（0x40）置位时返回值为 0x40，与 `I2C_MASTER_READ`（1）不相等，导致主机 NACK 中断处理中的“读方向”分支永远无法进入，读传输收到 NACK 时的处理逻辑不会被执行。
    * 修复效果：接口现返回 I2C_MASTER_WRITE/I2C_MASTER_READ，主机 NACK 中断可正确区分读、写方向并作相应处理。
    * 更新建议：调用 `i2c_get_master_wr_status()` 或依赖主机 NACK 中断处理的客户必须更新。
  * (TL751X/TL753X)：主机与从机接收 DMA 通道统一为 `i2c_dma_rx_chn` 变量。(merge_requests/@3212)
    * 详细描述：驱动原先用 `i2c_master_dma_rx_chn` 和 `i2c_slave_dma_rx_chn` 两个变量分别保存主机、从机接收 DMA 通道。TL751X/TL753X 的 `i2c_set_rx_dma_config()` 只给主机变量赋值，从机变量从未初始化，保持默认值 0，导致从机接收 DMA 实际始终使用 DMA channel 0，而不是应用配置的通道。
    * 修复效果：修改后主从接收统一使用 `i2c_dma_rx_chn`，`i2c_set_rx_dma_config()` 配置的通道对主机和从机同时生效，从机不会再意外占用 DMA channel 0。
    * 更新建议：在 TL751X/TL753X 上使用从机接收 DMA 的客户必须更新。
* **audio**
  * (TL753X)修复使能DAC DSS功能后，对于小信号声音失真问题。(merge_requests/@3167)
    * 详细描述：在in audio_codec_output_init interface接口中调整DSS的门限值，从56改动70，解决小信号下的声音失真问题。
    * 修复效果：修复后对于小信号声音正常。
    * 更新建议：必须更新。
* **sd adc**
  * (TL323X): 修复 ADC 相关变量的定义，防止 deep retention 唤醒后相关变量丢失。
    * 详细描述：efuse.c 中的 ADC 校准标志原先定义为普通全局变量，deep retention 唤醒后会丢失并回退到默认值，导致校准判断错误。
    * 修复效果：ADC 校准变量现放入保留 RAM（`_attribute_data_retention_sec_`），deep retention 唤醒后仍能保持。
    * 更新建议：使用 deep retention 睡眠且依赖 ADC 校准的客户必须更新。
* **flash**
  * (TL323X): 补上校准地址表中缺失的 256K flash 支持（cap 值、IEEE 地址）。
    * 详细描述：calibration.h/calibration.c 中的校准地址表未定义 256K flash 条目，导致 256K flash 设备上 cap 值、IEEE 地址无法读取。
    * 修复效果：现补充了 256K flash 地址并处理了 FLASH_SIZE_256K 分支，256K flash 上校准值可正确读取。
    * 更新建议：使用 256K flash 的客户必须更新。
* **sar adc**
  * (TL321X/TL721X/TL322X/TL751X/TL521X/TL522X/TL523X/TL753X)使能ADC功能并运行结束后关闭ADC，相比未开启ADC的场景，存在约80μA的额外电流消耗。(merge_requests/@3185)
    * 详细描述：由于 VBATDIV 分压电路独立于 ADC 供电，为防止静态电流损耗，采样后须将其关闭，优化adc_power_off接口后可以将VBATDIV关闭，且下次使用adc时无需重新配置。
    * 修复效果：修复后，使能ADC功能并运行结束后关闭，相比未开启ADC的场景无多余电流。
    * 更新建议：必须更新。
* **audio demo**
  * (TL753X)：修复AUDIO_Demo V1.4的编译错误。(merge_requests/@3225)
    * 详细描述：app_anc.c 中引用了未定义的调试变量 AAAAA_DEBUG1；app_codec.c/app_mix.c 在选择PLL0音频时钟源时调用了未声明的 pm_audio_pll_power_down()，导致这些audio demo编译失败。
    * 修复效果：删除调试代码并补充函数声明，AUDIO_Demo V1.4可正常编译运行。
    * 更新建议：使用AUDIO_Demo V1.4的客户必须更新。

* **USB0**
  * (TL753X) 移除USB0初始化时对PA3, PA4的配置。(merge_requests/@3258)
    * 详细描述：USB0初始化时将PA3、PA4配置为了浮空，TL753X使用USB0时不需要对PA3,PA4做任何配置。
    * 修复效果：移除USB0初始化时对PA3, PA4的配置。
    * 更新建议：同时使用PA3/PA4和USB0的客户必须更新。
    
* **USB0/USB1**
  * (TL753X) 更新USB打开供电前的状态检查。(merge_requests/@3088)
    * 详细描述：USB打开供电时，未检查是否已经打开供电，导致USB0和USB1同时使用时先初始化的usb被复位了。
    * 修复效果：开启供电前先检查供电是否已开启，已开启则不做操作。
    * 更新建议：同时使用USB0和USB1的客户必须更新。

* **trng**
  * (TL323X) 修复当TRNG_MODE选择TRUE_RANDOM_MODE模式后，每次复位后的前32Byte总是一样的。(merge_requests/@3283)
    * 详细描述：当TRNG_MODE模式选择TRUE_RANDOM_MODE，每次复位后调用接口trng_rand获取随机数，他的数值和前一次复位所产生的随机数数值是一样的。
    * 修复效果：修复后，每次复位后的前32个byte也是随机的。
    * 更新建议：使用trng的客户必须更新。
    
### Refactoring
* **pm**
  * (B91/B92/TL321x/TL322x/TL323x/TL521x/TL721x/TL751x/TL753x)：重命名 sys_reboot 为 tlk_sys_reboot。为了防止 sys_reboot 和客户的函数重名做出的代码调整，不影响上层使用。(merge_requests/@3199)
* **rf**
  * (TL321X/TL323X/TL721X): 重构优化了 fast_settle 相关接口；对地址连续的RF寄存器，合并读写操作。 (merge_requests/@3111)
  * (TL322X/TL321X/TL323X/TL721X/TL751X/TL721X/TL521X)：更新rf_set_tx_wait_time/rf_set_rx_wait_time接口注释；rf_set_ble_chn，rf_set_chn接口增加__attribute__((optimize("-fno-tree-switch-conversion")))属性,rf_set_ble_chn接口增加_attribute_ram_code_sec_noinline_属性。(merge_requests/@3198)
  * (TL322X): 重构了 RF_FAST_SETTLE_TEST 测试 case 中的 rf_fast_settle_get_val 接口。 (merge_requests/@3256)
* **audio**
  * (TL753X): 优化audio初始化接口内部时序。 (merge_requests/@3204、merge_requests/@3264)
* **exception**
  * (B91/B92/TL321X/TL721X/TL751X/TL521X/TL522X/TL322X/TL323X/TL752X/TL753X)：将 exception.c/exception_n22.c 从 demo/vendor/common/<chip> 移动到 chip/<chip>/drivers（TL752X 为 chip/tl752x/driver），异常处理代码归属 driver 层。各工程的 Eclipse 链接资源已同步更新到新路径；如自定义编译脚本中引用了旧路径，必须一并更新。将 trap CSR 快照从 except_handler() 移动到 trap_entry() 开头，所有 trap（包括中断）都会记录进入 trap 时的 mtval/mepc/mstatus/mcause/mdcause 值。(merge_requests/@3174)
* **rf**
  * (B91/B92/TL321X/TL721X/TL751X/TL521X/TL322X/TL323X/TL752X/TL753X)：对若干函数启用 __always_inline 强制内联，减少调用开销，无 API 与行为变更。(merge_requests/@3198)
* **lpd**
  * (TL521X)：为避免少数芯片开启LPD功能后, 最低工作电压超过1.8V, 同时兼顾低压保护flash功能，修改lpd 挡位为1.703V(merge_requests/@3234)
* **flash**
  * (B91/B92/TL751X/TL721X/TL321X/TL322X/TL323X/TL752X/TL521X/TL753X)：在flash驱动接口上补充擦写寿命说明。数据区擦写接口（flash_erase_sector/flash_erase_block_32k/flash_erase_block_64k/flash_page_program/flash_quad_page_program以及内部的flash_write函数）注明flash数据区擦写寿命为10万次、读操作不影响寿命，并建议频繁更新数据的应用采用磨损均衡策略；状态寄存器接口（flash_write_status，以及drivers/flash目录下的flash_write_status_mid*/flash_lock_mid*/flash_unlock_mid*系列）注明状态寄存器擦写寿命同为10万次，超限可能导致状态寄存器数据存储错误。同时在flash.h（TL752X为hal_flash.h）文件头部增加文件级寿命说明。(merge_requests/@3248)
### BREAKING CHANGES

* **can** 
  * (TL322X/TL521X) canfd_cal_timing_config/can_cal_timing_config:由于采样点给出的是一个范围，删除sampling_rate参数，通过结构体rate_cfg成员进行传参给出。(merge_requests/@3024)
* **system** 
  * (TL323X/TL321X/TL721X) 删除接口clock_mspi_clk_config/clock_cclk_hclk_pclk_config/pm_set_power_mode。(merge_requests/@3058)(merge_requests/@3193)
* **rf** 
  * (TL322X/TL321X/TL323X/TL721X/TL751X/TL721X/TL521X): 移除了rf_crc_config结构体数组，crc配置现在通过RF_CRC_CONFIG_DEFAULT_PTR(idx)获取默认或自定义。(merge_requests/@3198)
* **lpc**
  * (TL322X) 修复lpc_pem_flash_prot_config()的DMA源数据为栈上局部变量的问题，并变更了该函数的用法。(merge_requests/@3214)
    * 详细描述：lpc_pem_flash_prot_config()的DMA源数据为栈上局部变量，DMA是在LPC/PEM真正触发时才读源地址，此时函数早已返回、栈已被复用，掉电时DMA将不可预测的值写入reg_rst(SC+0x20)，下电保护功能异常。此外，lpc_pem_flash_prot_config()不再内部调用pem_init()，必须先调用一次pem_init()再调用lpc_pem_flash_prot_config()；启用LPC下电保护后不得再调用pem_init()（如为使用其他PEM通道），否则整个PEM模块被复位、下电保护功能失效。
    * 修复效果：DMA源改为cstartup预留的固定RAM地址0x10（地址和值通过lpc_flash_prot.h的LPC_FLASH_PROT_VALUE_ADDR/LPC_FLASH_PROT_REG_RST_VALUE宏定义，由cstartup_flash.S/cstartup_nvm.S/cstartup_ram.S共用），每次冷启动自动初始化，写入reg_rst的值恒为0x80810880。
    * 更新建议：使用LPC下电保护功能的客户必须更新到本版本，且必须先调用一次pem_init()再调用lpc_pem_flash_prot_config()；多级boot项目中，boot链上所有固件必须预留相同的RAM地址，使用自定义cstartup拷贝的客户必须同步更新。
* **sd adc** 
  * (TL323X) `sd_adc_calculate_temperature()` 新增参数 `type`（`sd_adc_result_type_e`），用于支持 TEMP_VALUE 和 TEMP_VALUE_10X 两种结果类型。调用方必须将 `sd_adc_calculate_temperature(code)` 改为 `sd_adc_calculate_temperature(code, type)`。
 
* **qdec**
  * (TL322X): 新增第二路 QDEC（QDEC1）支持，通过新增的 `qdec_num_e` 参数选择 QDEC0/QDEC1 模块。(merge_requests/@3275)
  * 详细描述：新增第二路 QDEC,所以`qdec_set_pin`/`qdec_set_mode`/`qdec_clk_en`/`qdec_get_count_value`/`qdec_reset`/`qdec_set_debouncing` 接口新增 `num`（`qdec_num_e`，QDEC0/QDEC1）参数，用于选择 QDEC 模块。调用方必须修改原有调用，例如将 `qdec_set_mode(mode)` 改为 `qdec_set_mode(num, mode)`。
   * 更新建议：如果使用第二路qdec必须更新。

### Performance Improvements
* **ir**
  * (TL321X/TL721X/TL322X): 优化红外学习距离，提升红外信号接收性能，增强遥控器学习功能的可靠性。(merge_requests/@2577)
* **sys**
  * (TL521X/TL323X): 优化rf性能，并在pm.h中增加了peak电流挡位的设置接口. (merge_requests/@3106)(merge_requests/@3143)
* **rf**
  * (TL321X): 优化发送能量较低时zigbee和2M模式的rx per(packet error rate)性能。(merge_requests/@3179)
* **mspi**
  * (TL753X): 在D25F的启动文件中默认使能XIP timeout功能以节省功耗。(merge_requests/@3296)
## V4.1.0

### Version

* SDK Version: tl_platform_sdk V4.1.0
* Chip Version
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2/A3),TL321X(A1/A2/A3/A4),TL322X(A1),TL323X(A0/A1),TL752X(A0),TL521X(A0),TL753X(A1)
* Hardware EVK Version
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20
  * TL721X: C1T315A20 In the C1T315A20_V1_5 and earlier versions, the PD4 pin used for KEY1 is not available for any functional use.
  * TL321X: C1T335A20
  * TL322X: C1T371A20
  * TL323X: C1T388A20
  * TL752X: C1T387A20
  * TL521X: C1T416A20
  * TL753X: C1T440A20
* Hardware AIOT_DK1 Version
  * C1TXA104
* Demo Platform Requirements

  | Demo Name       | Main Board | Sub-Board            |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC1/AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |

* Toolchain Version
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc))
  - TLSR922x/TLSR952x(B92), TL322x, TL323x, TL521x, TL721x, TL751x, TL752x, TL753x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc))
  - TL523X: gcc14(xPack GNU RISC-V GCC14.2 (riscv-none-elf)) [Only Telink VS Code Extension]

* IDE
  - [Telink IoT Studio](https://www.telink-semi.com/development-tools)
  - [Telink VS Code Extension](https://marketplace.visualstudio.com/items?itemName=Telink.tlk)

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### Note
* The key words **MUST**, **MUST NOT**, **SHOULD**, and **MAY** in this release note are to be interpreted as described in [RFC 2119](https://www.rfc-editor.org/rfc/rfc2119).
### Features
* **pm**
  * (TL751X): Added a mistake-proofing mechanism for pad wake-up: configuring the 10 kΩ internal pull-up as a wake-up source is no longer permitted. (merge_requests/@2999)
* **rf**
  * (TL323X): Added PTA-related drivers and adapted the demo accordingly. (merge_requests/@3003)
* **gpio**
  * (B91/B92/TL321X/TL322X/TL323X/TL521X/TL522X/TL523X/TL721X/TL751X/TL753X/TL711X/W92/TL7518): Added `_attribute_no_inline_` to `gpio_analog_resistance_init` to prevent the compiler from inlining it into `gpio_init` (which resides in `.ram_code`), thereby reducing `.ram_code` usage. (merge_requests/@3005)
* **efuse**
  * (TL322X/TL521X/TL523X/TL752X): Added the `efuse_get_chip_id` interface to obtain the chip ID. (merge_requests/@2752)
* **otp**
  * (TL721X): Added the `otp_get_chip_id` interface to obtain the chip ID. (merge_requests/@2752)
### Bug Fixes
* **flash**
  * (TL323X): Fixed incorrect enumeration values for TH25Q16U flash protection. (merge_requests/@2991)
* **rf**
  * (TL323X): Fixed performance degradation caused by register misalignment when switching between Zigbee mode and other modes. (merge_requests/@3021)
    * Detailed description: The registers configured for Zigbee mode differ in number and location from those configured for other modes. During mode switching, some registers are configured unexpectedly under specific modes, which in turn degrades performance.
    * Fixing effect: Functionality and performance remain normal after mode switching.
    * Update suggestion: Customers who use mode switching MUST update to this release.
* **trng**
  * (TL752X): Fixed an issue where `trng_rand` failed to return random numbers when a high AHB clock was used. (merge_requests/@3039)
    * Detailed description: The maximum TRNG clock frequency is 20 MHz. When the AHB clock exceeds 80 MHz (e.g., 96 MHz), the TRNG clock exceeds 20 MHz if `trng_clk_div` is set to `TRNG_SAMPLE_CLOCK_IS_INPUT_DIV_4`, causing the module to malfunction. The `trng_init` interface has therefore been modified to adapt to the AHB clock frequency.
    * Fixing effect: The TRNG module operates normally with high AHB clock frequencies.
    * Update suggestion: All customers MUST update to this release.
### Refactoring
* N/A
### BREAKING CHANGES
* **sar adc**
  * (TL322X): Fixed an issue where a single invalid set of ADC calibration values in eFuse rendered the remaining sets unusable. (merge_requests/@2951)
    * Detailed description: Under the previous logic, if any one of the three eFuse calibration sets (`sar0 gpio`, `sar0 vbat`, and `sar1 gpio`) was invalid, the other two sets were not applied, and default values were used for calibration instead.
    * Fixing effect: The three calibration sets are now applied independently and no longer affect one another.
    * Update suggestion: Customers using the ADC MUST update to this release.
### Performance Improvements
* **rf**
  * (TL323X): Modified the synchronization threshold to optimize Zigbee RX sensitivity. (merge_requests/@3014)
* **lpd**
  * (TL521X): Modified the LPD threshold levels to enhance system robustness. (merge_requests/@3022)

## V4.1.0

### 版本

* SDK 版本: tl_platform_sdk V4.1.0
* 芯片版本
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2/A3),TL321X(A1/A2/A3/A4),TL322X(A1),TL323X(A0/A1),TL521X(A0),TL753X(A1)
* 硬件评估板版本
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20
  * TL721X: C1T315A20 在C1T315A20_V1_5及之前版本中，KEY1所使用的PD4引脚无法作为任何功能使用。
  * TL321X: C1T335A20
  * TL322X: C1T371A20
  * TL323X: C1T388A20
  * TL323X: C1T387A20
  * TL521X: C1T416A20
  * TL753X: C1T440A20
* 硬件AIOT_DK1版本
  * C1TXA104
* Demo平台要求

  | 示例名称        | 主板       | 子板                 |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |

* 工具链版本
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc))
  - TLSR922x/TLSR952x(B92), TL322x, TL323x, TL521x, TL721x, TL751x, TL752x, TL753x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc))

* IDE
  - [Telink IoT Studio](https://www.telink-semi.com/development-tools)
  - [Telink VS Code Extension](https://marketplace.visualstudio.com/items?itemName=Telink.tlk)

<hr style="border-bottom:2.5px solid rgba(36, 190, 62, 1)">

* N/A
### Features
* **pm**
  * (TL751X): 新增PAD唤醒防呆机制，不允许配置为10K上拉唤醒. (merge_requests/@2999)
* **rf**
  * (TL323X): 新增PTA相关接口及demo适配。(merge_requests/@3003)
* **gpio**
  * (B91/B92/TL321X/TL322X/TL323X/TL521X/TL522X/TL523X/TL721X/TL751X/TL753X/TL711X/W92/TL7518): 给 `gpio_analog_resistance_init` 添加 `_attribute_no_inline_`，避免其被内联进 `.ram_code` 段的 `gpio_init`，以减小 `.ram_code` 占用。(merge_requests/@3005)
### Bug Fixes
* **flash**
  * (TL323X):修复TH25Q16U flash保护枚举值错误问题。(merge_requests/@2991)
* **rf**
  * (TL323X)：解决了 zigbee 和其他模式切换时寄存器未对齐对性能造成影响的问题。(merge_requests/@3021)
    * 详细描述： zigbee 和其他模式配置的寄存器数量和位置不一致，导致在模式切换的过程部分寄存器在特定的模式下配置不符合预期，进而影响性能指标。
    * 修复效果： 修改后模式切换后功能和性能正常。
    * 更新建议：使用到模式切换时必须更新。
* **trng**
  * (TL752X)：解决了使用高ahb clk时，芯片使用trng_rand接口获取不到随机数问题。(merge_requests/@3039)
    * 详细描述：设计的最大trng_clk为20MHz，当ahb_clk大于80Mhz（例如96MHz）时，如果使用trng_SAMPLE_CLOCK_is_INPUT_div_4的trng_clk_div，trng_clk就会大于20MHz，该模块工作异常，因此修改了trng_init接口以适应ahb时钟频率。
    * 修复效果：使用高ahb clk时，trng模块工作正常。
    * 更新建议：必须更新。
### Refactoring
* N/A
### BREAKING CHANGES
* **sar adc**
  * (TL322X): 修复 efuse 中 adc 校准值有一组不合法导致其他组校准值也不能用的问题。(merge_requests/@2951)
    * 详细描述：旧的逻辑下，efuse中sar0 gpio、sar0 vbat、sar1 gpio 三组校准值有一组不合法，其他 2 组都不会被使用,并且会使用默认值进行校准。
    * 修复效果：新的逻辑里三组校准值独立更新，互不影响。
    * 更新建议：使用adc时，必须更新。
### Performance Improvements
* **rf**
  * (TL323X): 修改同步门限值以优化 zigbee 的 rx sensitivity 性能. (merge_requests/@3014)
* **lpd**
  * (TL521X): 修改LPD挡位以增强系统的鲁棒性. (merge_requests/@3022)

## V4.0.1

### Version

* SDK Version: tl_platform_sdk V4.0.1
* Chip Version
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2/A3),TL321X(A1/A2/A3/A4),TL322X(A1),TL323X(A0/A1), TL752X(A0)
* Hardware EVK Version
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20
  * TL721X: C1T315A20 In the C1T315A20_V1_5 and earlier versions, the PD4 pin used for KEY1 is not available for any functional use.
  * TL321X: C1T335A20
  * TL322X: C1T371A20
  * TL323X: C1T388A20
  * TL752X: C1T387A20
  * TL521X: C1T416A20
* Hardware AIOT_DK1 Version
  * C1TXA104
* Demo Platform Requirements

  | Demo Name       | Main Board | Sub-Board            |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC1/AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |

* Toolchain Version
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL751x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL322x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL323x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL752x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL521x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### Note
* N/A
### Features
* **lpd**
  * (TL521X) Add LPD Flash power‑down protection feature to improve system robustness.(merge_requests/@2828) 
* **jtag**
  * (TL751X) Add jtag configuration interface jtag_sdp_set_pin(), two-wire and four-wire enable interfaces jtag_set_pin_en() and sdp_set_pin_en().(merge_requests/@2577)
* **rf**
  * (TL521X) Rename the file `emi_internal` to `emi_cert`.(merge_requests/@2897)
* **sd adc**
  * (TL521X) Add ADC calibration logic implementation.(merge_requests/@2935) 
* **gpio**
  * (TL323X) PA5/PA6 add pin re-mapping function.(merge_requests/@2956) 
* **audio**
  * (TL751X) Add `audio_codec1_set_input_filter_mode` interface to set codec1 dmic filter mode.(merge_requests/@2962) 
### Bug Fixes
* **gpio**
    * (TL521X): Fix the issue where the second‑level and third‑level GPIO drive‑strength configurations are swapped.(merge_requests/@2889)
    * Detailed description: Fix swapped DRV_STRENGTH_14P1MA and DRV_STRENGTH_9P4MA GPIO drive‑strength configurations, add gpio_set_data_strength prototype in gpio.h file.
    * Fixing effect: Implement correct configuration for the GPIO drive‑strength setting API.
    * Update suggestion: Requires update when using the GPIO drive‑strength setting API.

    * (TL521X): Fixed abnormal IO functionality issues on PC2 and PC3. (merge_requests/@2908) 
    * Detailed description: crystal_manual_settle enables the 32K XTAL, which forces PC3 to function as a crystal oscillator pin, making its GPIO functionality unavailable. This affects version 4.0.0.
    * Fixing effect: PC2 and PC3 function normally after the fix.
    * Update suggestion: Update when using PC2 and PC3.
  
* **rf**
  * (TL521X): Fix the bad RX performance on BLE 2M at 2424, 2448, and 2472 MHz.(merge_requests/@2897)
    * Detailed description: Some chips show bad RX sensitivity (about -40 dBm) on BLE 2M at 2424, 2448, and 2472 MHz.
    * Fixing effect: Improve reception sensitivity to normal levels.
    * Update suggestion: An update is required when using RF BLE2M.
    
  * (TL321X): Fixed the failure where the 99‑percentile of BLE‑1M delta‑f2 was on the low side for some chips at ‑40 °C.(merge_requests/@2958)
    * Detailed description:After modification, the TX delta‑f metrics are normal at both room temperature and low‑temperature conditions.
    * Fixing effect: Improve reception sensitivity to normal levels.
    * Update suggestion: must be updated.

  * (TL322X): Fixed an abnormal waveform occurring on channel 2464 at 15 μs for TX Fast‑Settle.(merge_requests/@2952)
    * Detailed description: After modification, the 15‑μs fast‑settle function will not cause a spike on the 2464 MHz frequency point.
    * Fixing effect: Improve TX performance.
    * Update suggestion: Must update.

  * (TL752X/TL751X/TL711X/TL522X/TL521X/TL323X/TL322X/TL321X): Align the number of RF interrupt masks with the register table; fix errors in some interrupt sources for the RF interrupt mask set/clear interfaces. (merge_requests/@2934)
    * Detailed Description: In the previous version, some interrupt sources were incorrect in the RF interrupt mask set and clear interfaces. This issue has been fixed in this version, and the number of RF interrupt masks is aligned with the register table.
    * Fix Effect: The RF interrupt mask set and clear interfaces can perform correct configuration.
    * Update suggestion: Some RF interrupts may not be triggered correctly, and an update is required.git 
### Refactoring
* **rf**
  * (TL521X)  Update RF Tx Power Table to match actual output power.(merge_requests/@2897)
  * (TL321X/TL322X/TL721X) Modify the implementation scheme of Fast‑Settle at 15 μs (switch FCAL from group‑based configuration to single‑frequency‑point configuration).(merge_requests/@2952)
### BREAKING CHANGES
* N/A
### Performance Improvements
* **clock**
  * (TL521X) Optimized clock driver to reduce code execution time and code size.(merge_requests/@2923)
* **bg**
  * (TL521X) Adjust bandgap trim levels to improve ADC performance under high‑temperature and low‑temperature conditions.(merge_requests/@/2712)
* **sd adc**
  * (TL521X) Optimize sys_init() configuration to mitigate errors caused by SD ADC aging; optimize SD ADC driver to reduce sampling errors under different downsample settings.(merge_requests/@2899)
* **nvm**
  * (TL322X) disable wr_en after transfer for power consumption save.(merge_requests/@2947)

## V4.0.1

### 版本

* SDK 版本: tl_platform_sdk V4.0.1
* 芯片版本
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2/A3),TL321X(A1/A2/A3/A4),TL322X(A1),TL323X(A0/A1), TL752X(A0)
* 硬件评估板版本
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20
  * TL721X: C1T315A20 在C1T315A20_V1_5及之前版本中，KEY1所使用的PD4引脚无法作为任何功能使用。
  * TL321X: C1T335A20
  * TL322X: C1T371A20
  * TL323X: C1T388A20
  * TL323X: C1T387A20
  * TL521X: C1T416A20
* 硬件AIOT_DK1版本
  * C1TXA104
* Demo平台要求

  | 示例名称        | 主板       | 子板                 |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |

* 工具链版本
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL751x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL322x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL323x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL752x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL521x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )

<hr style="border-bottom:2.5px solid rgba(36, 190, 62, 1)">

* N/A
### Features
* **lpd**
  * (TL521X) 添加lpd flash下电保护功能，提高鲁棒性。(merge_requests/@2828)
* **rf**
  * (TL521X) 将文件 `emi_internal` 重命名为 `emi_cert`。(merge_requests/@2897)
* **sd adc**
  * (TL521X)添加sd adc校准逻辑。(merge_requests/@2935)
* **gpio**
  * (TL323X) PA5\PA6 新增管脚复用功能.(merge_requests/@2956) 
* **audio**
  * (TL751X) 增加 `audio_codec1_set_input_filter_mode` 接口用于配置codec1 dmic滤波器模式.(merge_requests/@2962) 
### Bug Fixes
* **gpio**
  * (TL521X): 修复gpio驱动能力设置接口中第二档和第三档配置写反的问题。(merge_requests/@2889)
    * 详细描述：上一版本中，gpio驱动能力DRV_STRENGTH_14P1MA和DRV_STRENGTH_9P4MA配置写反了，这个版本中已修复，并且在gpio.h文件中添加void gpio_set_data_strength(gpio_pin_e pin, gpio_drv_strength_e value)声明。
    * 修复效果：gpio驱动能力设置接口实现正确配置。
    * 更新建议：使用GPIO设置驱动能力接口时，必须更新。

  * (TL521X)：修复pc2和pc3 IO功能异常问题。(merge_requests/@2908) 
    * 详细描述： 因 crystal_manual_settle 中开启了32k XTAL，PC3 强制作为晶振引脚，导致其 GPIO 功能不可用，影响4.0.0版本。
    * 修复效果： 修复后pc2和pc3功能正常。
    * 更新建议： 使用PC2和PC3时必须更新。
  
* **rf**
  * (TL521X): 修复BLE2M在2424/2448/2472MHz频段下，RX性能差问题。(merge_requests/@2897)
    * 详细描述：部分芯片存在在BLE2M在2424/2448/2472MHz频段下，接收灵敏度较差，仅-40dBm左右。
    * 修复效果：提升接收灵敏度到正常水平。
    * 更新建议：使用RF BLE2M时，必须更新。
    
  * (TL321X): 修复了部分芯片低温下-40℃ 下BLE1M delta f2 99%偏低fail。(merge_requests/@2958)
    * 详细描述：部分芯片低温下-40℃ 下BLE1M delta f2 99%偏低fail。。
    * 修复效果：修改后常温低温的 tx delta f 指标均正常。
    * 更新建议：必须更新。

  * (TL322X): 修复了tx fast settle 15us时会在2464频点出现一个异常波形。(merge_requests/@2952)
    * 详细描述：使能tx fast settle 15us后，在2464频点会出现一个异常波形，导致TX性能下降。
    * 修复效果：修改后在2464频点TX性能正常。
    * 更新建议：必须更新。

  * (TL752X/TL751X/TL711X/TL522X/TL521X/TL323X/TL322X/TL321X): RF中断mask个数和寄存器表对齐；设置和清除RF中断mask接口，部分中断源有错误，进行改正。(merge_requests/@2934)
    * 详细描述：上一版本中，设置和清除RF中断mask接口，部分中断源有错误，这个版本中已修复，并且将RF中断mask个数和寄存器表对齐。
    * 修复效果：设置和清除RF中断mask接口实现正确配置。
    * 更新建议：部分RF中断可能不会被正确触发，必须更新。
### Refactoring
* **rf**
  * (TL521X) 更新rf tx power表以保证与实际输出power一致。(merge_requests/@2897)
  * (TL321X/TL322X/TL721X) 修改fast settle 15us的实现方案（fcal从分组设置切换到单频点设置）。(merge_requests/@2952)
### BREAKING CHANGES
* N/A
### Performance Improvements
* **clock**
  * (TL521X) 优化 clock 驱动以节省代码执行时间和代码量。(merge_requests/@2923)
* **bg**
  * (TL521X)修改bandgap挡位以提高高低温条件下的adc性能.(merge_requests/@/2712)
* **sd adc**
  * (TL521X)优化sys_init里配置以减少sd adc老化引起的误差，优化sd adc驱动以减小不同 downsample 下的采样误差(merge_requests/@/2899)
* **nvm**
  * (TL322X) nvm数据传输结束后关闭写使能，以节省功耗.(merge_requests/@2947)

## 4.0.0

### Version

* SDK Version: tl_platform_sdk V4.0.0
* Chip Version
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2/A3),TL321X(A1/A2/A3/A4),TL322X(A1),TL323X(A0/A1), TL752X(A0)
* Hardware EVK Version
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20
  * TL721X: C1T315A20 In the C1T315A20_V1_5 and earlier versions, the PD4 pin used for KEY1 is not available for any functional use.
  * TL321X: C1T335A20
  * TL322X: C1T371A20
  * TL323X: C1T388A20
  * TL752X: C1T387A20
  * TL521X: C1T416A20
* Hardware AIOT_DK1 Version
  * C1TXA104
* Demo Platform Requirements

  | Demo Name       | Main Board | Sub-Board            |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC1/AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |

* Toolchain Version
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL751x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL322x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL323x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL752x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL521x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### Note
* N/A

### Features
* **adc **
    * (TL322X) Added dual SAR synchronous sampling demo, enabled multi-channel function and supported DMA chain transmission and trigger sampling. dc_get_irq_status_dma has added the parameter for selecting SAR ADC number.(merge_requests/@2700)
* **pm**
  * (TL322X) Support multi-address booting。(merge_requests/@2853) 
  * (TL322X) Support 32k xtal。(merge_requests/@2886) 
* **rz**
  * (TL321X) Support rz function.(merge_requests/@2842)

### Bug Fixes
* **sd adc**
  * (TL323X): Fixed the issue where the adaptive switching of the voltage divider in the SD ADC caused the differential mode to exceed the measurement range due to the sd_adc_div_switch_adjust_rescale function.(merge_requests/@2884)
    *  Detailed description: When the voltage at both ends reaches 1.3V in the GPIO differential mode, it exceeds the initial range, resulting in the detected voltage being wrongly judged as less than 50mV and triggering the automatic switch to 1-stage voltage division, which in turn causes an over-range situation. This modification to sd_adc_div_switch_adjust_rescale adds the n_pin parameter to identify the differential mode and disables the adaptive voltage division switch in the differential mode.
    * Fixing effect: When using the differential mode, the voltage division will no longer be automatically switched, and the over-range problem has been resolved.
    * Update suggestion: The differential function of the SD ADC must be updated.
* **sar adc**
    * (TL322X): Fixed the prolonged settling time issue following the adc_power_on operation. (merge_requests/@2624)
    * Detailed description: Previously, to ensure the accuracy and consistency of Analog-to-Digital Converter (ADC) sampling data, a 30μs stabilization period was required after executing the adc_power_on instruction. Insufficient settling time could lead to data deviations or sampling errors.
    * Fixing effect: Application-level software delays are no longer required after calling the adc_power_on interface. The system now supports immediate sampling, with the underlying driver ensuring precise and reliable conversion results.
    * Update suggestion: The adc must be updated.
* **watchdog**
    * (TL323X):Fixed an issue where the 32k watchdog reset time could be shorter than the configured interval due to hardware inaccuracies. (merge_requests/@2829)
    * Detailed description:To ensure that the watchdog reset time never falls below the set interval, software compensation has been introduced by adding a maximum allowable timing error as an offset during interval configuration.  
    * Fixing effect:The 32k watchdog reset time will never be less than the configured interval. 
    * Update suggestion: Using the watchdog must be updated.
* **rz**
    * (TL322X): Fixed the issue that an incorrect offset address configuration in `rz_t0l_t1l_jitter_config` and `rz_t0h_t1h_jitter_config` caused jitter configuration to have no effect. (merge_requests/@2842)
    * Detailed description: Previously, the jitter enable/disable functions mistakenly wrote to `reg_rz_ctrl0` (RZ_CTRL0, offset 0x00), but the jitter control bits `FLD_RZ_JITTER_L_EN` (bit[0]) and `FLD_RZ_JITTER_H_EN` (bit[1]) are actually located in `reg_rz_ctrl1` (RZ_CTRL1, offset 0x01). This caused jitter configuration to have no effect.
    * Fixing effect: The jitter functions now correctly operate on the jitter register address, ensuring that jitter on T0L/T1L and T0H/T1H can be properly enabled or disabled.
    * Update suggestion: The rz driver must be updated.
* **rf**
    * (TL751X): Fixed the abnormal RX performance issue occurring with partial access codes. (merge_requests/@2868)
    * Detailed description: Abnormal RX performance under certain access codes (packet loss rate exceeds 80% at 0 dBm transmit power).
    * Fixing effect: After repair, RX performance of the problematic access codes returns to normal.
    * Update suggestion: must be updated.
* **GPIO**
    * (TL322X): Fixed the issues with abnormal IO functions of PC2 and PC3. (merge_requests/@2886)
    * Detailed description: In crystal_manual_settle, a 32k XTAL was enabled, causing PC2/PC3 to be forcibly used as the crystal oscillator pin. This resulted in the loss of GPIO functionality, affecting 3.11.0-3.11.3 versions.  
    * Fixing effect: After the fix, pc2 and pc3 functions operate normally.  
    * Update suggestion: must be updated when using PC2 and PC3.

### Refactoring
* **rf**
  * (TL323X)  Update RF Tx Power Table to match actual output power.(merge_requests/@2813)

### BREAKING CHANGES
* N/A

### Performance Improvements
* N/A

## 4.0.0

### 版本

* SDK 版本: tl_platform_sdk V4.0.0
* 芯片版本
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2/A3),TL321X(A1/A2/A3/A4),TL322X(A1),TL323X(A0/A1), TL752X(A0)
* 硬件评估板版本
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20
  * TL721X: C1T315A20 在C1T315A20_V1_5及之前版本中，KEY1所使用的PD4引脚无法作为任何功能使用。
  * TL321X: C1T335A20
  * TL322X: C1T371A20
  * TL323X: C1T388A20
  * TL323X: C1T387A20
  * TL521X: C1T416A20
* 硬件AIOT_DK1版本
  * C1TXA104
* Demo平台要求

  | 示例名称        | 主板       | 子板                 |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |

* 工具链版本
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL751x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL322x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL323x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL752x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL521x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )

<hr style="border-bottom:2.5px solid rgba(36, 190, 62, 1)">

### Note
* N/A

### Features
* **adc **
  * (TL322X) 新增双 SAR 同步采样 Demo、开放多通道功能并支持 DMA 链传与触发采样。dc_get_irq_status_dma 增加 sar_adc_num ADC选择参数(merge_requests/@2700)。
* **pm**
  * (TL322X) 支持多地址启动。(merge_requests/@2853) 
  * (TL322X) 支持32k xtal。(merge_requests/@2886) 
* **rz**
  * (TL321X) 支持rz功能。(merge_requests/@2842)

### Bug Fixes 
* **sd adc**
  * (TL323X): 修复了 SD ADC 中 sd_adc_div_switch_adjust_rescale 自适应切换分压导致差分模式超量程的问题。(merge_requests/@2884)
    * 详细描述：GPIO 差分模式下两端电压均达到 1.3V 时超出初始量程，导致检测到的电压被误判为小于 50mV 并触发自动切至 1 分压，进而引发超量程。本次修改为 sd_adc_div_switch_adjust_rescale 增加了 n_pin 参数用于识别差分模式，并在差分模式下关闭自适应分压切换。
    * 修复效果：使用差分模式时不再自动切换分压，超量程问题解决。
    * 更新建议：使用 SD ADC 差分功能必须更新。
* **sar adc**
  * (TL322X): 修复了adc_power_on后建立时间长的问题。(merge_requests/@2624)
  * 详细描述：为了确保模数转换器 (ADC) 采样数据的精确性与一致性，在执行 adc_power_on 指令后，模数转换器需要预留 30us 的稳定时间。未提供充足的建立时间可能导致采样结果出现偏差或错误。
  * 修复效果：调用 adc_power_on 接口后无需在应用层插入任何软件延时，系统支持立即发起采样操作，并由底层确保转换结果的绝对精准。
  * 更新建议：使用adc必须更新。
* **watchdog**
    * (TL323X): 修复了32k watchdog因硬件误差导致复位时间可能小于设置时间的问题(merge_requests/@2829)
    * 详细描述: 为了保证在设置interval时，watchdog的复位时间不会小于设置时间，在设置interval时，软件上增加了最大的时间误差，作为补偿值。
    * 修复效果: 32k watchdog复位时间永远不会小于设置时间。
    * 更新建议：使用watchdog必须更新。
* **rz**
    * (TL322X): 修复了 `rz_t0l_t1l_jitter_config` 和 `rz_t0h_t1h_jitter_config` 两个接口中偏移地址配置错误导致 jitter 配置无效的问题。(merge_requests/@2842)
    * 详细描述：此前 jitter 使能/禁能函数错误地写入了 `reg_rz_ctrl0`（RZ_CTRL0，偏移 0x00），但 jitter 控制位 `FLD_RZ_JITTER_L_EN`（bit[0]）和 `FLD_RZ_JITTER_H_EN`（bit[1]）实际位于 `reg_rz_ctrl1`（RZ_CTRL1，偏移 0x01），导致 jitter 配置无效。
    * 修复效果：jitter 函数现正确操作 jitter 寄存器地址，确保 T0L/T1L 和 T0H/T1H 上的抖动可正常使能或禁能。
    * 更新建议：使用 rz 驱动必须更新。
* **rf**
    * (TL751X)： 修复了部分access code rx 性能异常的问题。 (merge_requests/@2868)
    * 详细描述： 部分 access code 下 rx 性能异常（0dbm 发送下，丢包率超过 80%）。
    * 修复效果： 修复后异常 access code rx 性能恢复正常。
    * 更新建议： 必须更新。
* **GPIO**
    * (TL322X)：修复pc2和pc3 IO功能异常问题。(merge_requests/@2886) 
    * 详细描述： 因 crystal_manual_settle 中开启了32k XTAL，PC2/PC3 强制作为晶振引脚，导致其 GPIO 功能不可用，影响3.11.0-3.11.3版本。
    * 修复效果： 修复后pc2和pc3功能正常。
    * 更新建议： 使用PC2和PC3时必须更新。

### Refactoring
* **rf**
  * (TL323X)  更新rf tx power表以保证与实际输出power一致。(merge_requests/@2813) 

### BREAKING CHANGES
* N/A

### Performance Improvements
* N/A


## 3.11.3

### Version

* SDK Version: tl_platform_sdk V3.11.3
* Chip Version
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2/A3),TL321X(A1/A2/A3/A4),TL322X(A1),TL323X(A0/A1), TL752X(A0)
* Hardware EVK Version
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20
  * TL721X: C1T315A20 In the C1T315A20_V1_5 and earlier versions, the PD4 pin used for KEY1 is not available for any functional use.
  * TL321X: C1T335A20
  * TL322X: C1T371A20
  * TL323X: C1T388A20
  * TL752X: C1T387A20
* Hardware AIOT_DK1 Version
  * C1TXA104
* Demo Platform Requirements

  | Demo Name       | Main Board | Sub-Board            |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC1/AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |

* Toolchain Version
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL751x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL322x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL323x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL752x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### Note
* N/A

### Features
* **pem**
  * (TL721X/TL321X/TL322X/TL323X)Add PEM DEMO.(merge_requests/@2730)
* **rf**
  * (TL322X)Added RF PTA related interfaces including rf_2wire_pta_init, rf_3wire_pta_init, rf_set_pta_t1_time, rf_set_pta_t2_time, and completed the demo adaptation.(merge_requests/@2734)
* **PMP_Demo**
  * ((TLSR921x/TLSR951x/TLSR922x/TLSR952x/TL751x/TL721x/TL321x/TL322x/TL323x))Add PMP (Physical Memory Protection) Demo.(merge_requests/@2657)
* **sys**
  * (TL321x) A4 version adaptation and deepret sleep power consumption optimization through calibration. (merge_requests/@2773)
* **flash**
  * (TL752X): Add the flash support about TH25Q16U. (merge_requests/@2784)
  * (B91): Add the flash support about ZB25WQ80A. (merge_requests/@2677)
* **audio**
  * (B92): Add the I2S support 4line mode. (merge_requests/@2787)
* **nvm**
  * (TL322x): Add calibration adaption for NVM only chip. (merge_requests/@2655)
### Bug Fixes
* **sd adc**
    * (TL323X) Fixed SD ADC aging accuracy degradation issue,. (merge_requests/@2374)
    * Detailed description: The accuracy of SD ADC will be degraded with aging after a long time of use, resulting in the difference between the measured value and the real value.
    * Fix effect: Add anti-aging mechanism to ensure the accuracy of SD ADC remains stable after long time usage.
    * Update suggestion: must be updated.

* **flash**
  * (TL752X):Fix flash ZB25VQ32E 4-wire enable failure issue.(merge_requests/@2807)
    * Detailed description: The drv_nor_enable_quad() interface does not support enabling ZB25VQ32E four-wire mode, causing the program to fail to run.
    * Fix effect: Added support for ZB25VQ32E four-wire mode, allowing programs to run normally on ZB25VQ32E.
    * Update suggestion: Using the ZB25VQ32E flash must be updated.

* **pm**
    * (TL322X) resolves the issue of potential abnormal operation when opening USB/AUDIO/ZB during runtime. (merge_requests/@2782)
    * Detailed Description: When enabling USB/AUDIO/ZB during high-frequency operation, abnormal behavior may occur. The enablement has been moved to the initialization interface, and a new interface pm_set_active_power_cfg has been added to configure modules that are not used by the entire application, thereby saving power consumption.  
    * Fix Effect: The system will no longer experience operational anomalies due to enabling USB/AUDIO/ZB during runtime, although overall power consumption will slightly increase.  
    * Update suggestion: must be updated.
    
* **rf**
    * (TL323X) Fix the issue that some chips cannot transmit packets normally under low-temperature conditions. (merge_requests/@2802)
    * Detailed description: Some chips fail to transmit packets when the temperature drops below -36°C.
    * Fix effect: After repair, the RF functions work normally under the temperature condition of -40°C.
    * Update suggestion: must be updated.

* **pwm**
  * (TL752X):Fix timer6 clock configuration error and optimize pwm demo configuration.(merge_requests/@2807)
    * Detailed Description: Fix the problem that timer6 clock source is configured as timer5 and optimize the demo configuration.
    * Fix Effect: After the fix timer6 works fine, the pwm demo is easier to use.
    * Update suggestion: must be updated.

* **charger**
  * (TL752X) Add calibration logic for the CC gear, to prevent some chips from being unable to trim to 90~05 mA.(merge_requests/@2711)
    * Detailed description: For some chips that cannot be trimmed within the 90-95mA range, the ATE will increase the cc gear and write the offset value of the cc gear into the efuse. When the driver sets the cc, it will add the offset value and write it into the corresponding register.For some higher CC gears, the theoretical charging current may not be achievable, which is related to the deviation value of the CC gear.
    * After Fix: After the new calibration, chips whose default trimmed current is not within the 90-95 mA range can meet the requirements.
    * Update recommendation: Updates are required when using the charger.
### Refactoring
* **pm**
  * (TL321X)Adapt power-related configurations for A4 chip.(merge_requests/@2735)

* **rf**
  * (TL752X) Refactored the rf internal register write interfaces (wr_reg, sub_wr, sub_wr32, wr_reg32) by adding volatile qualifiers and fence memory barriers to prevent register write failures caused by -O2 compiler optimization. (merge_requests/@2753)
  
### BREAKING CHANGES

* **audio**
  * (TL321X) The digital gain of A4 dmic is modified in audio_set_stream0_dig_gain interface and audio_get_stream0_dig_gain is updated as well.(merge_requests/@2728)
  * Detailed Description: Due to the internal digital update of the DMIC of A4 chip, the DMIC path of A4 has an additional gain of 15.5dB compared to the before (1->6, -1->-6, 20lg6=15.5dB). Therefore,the gain of A4 is modified in audio_set_stream0_dig_gain interface. And make corresponding adjustments to the audio_get_stream0_dig_gain interface as well.
  * After Effect: The same digital macro has the similar effect in A4 and previous chip, the gain of A4 is only 1dB greater than that of before after using updated interface.
  * Update Recommendation: Mandatory update.

* **clock**
  * (TL322X) Remove the interfaces clock_cclk_hclk_pclk_config and clock_mspi_clk_config; separate configuration is no longer supported. To configure clocks, use the clock_init interface to set them up together. (merge_requests/@/2782)

### Performance Improvements
* **sys**
  * (TL322X/TL323X/TL321X/TL751X/TL721X/TL521X) Optimize sys_init clock init: check current clock source first. Only switch and configure divider if not already RC_24M, avoiding redundant operations.(merge_requests/@2631)
* **rf**
  * (TL323X)  Optimize the Δf performance difference among chips with different packages.(merge_requests/@/2802)

## 3.11.3

### 版本

* SDK 版本: tl_platform_sdk V3.11.3
* 芯片版本
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2/A3),TL321X(A1/A2/A3/A4),TL322X(A1),TL323X(A0/A1), TL752X(A0)
* 硬件评估板版本
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20
  * TL721X: C1T315A20 在C1T315A20_V1_5及之前版本中，KEY1所使用的PD4引脚无法作为任何功能使用。
  * TL321X: C1T335A20
  * TL322X: C1T371A20
  * TL323X: C1T388A20
  * TL323X: C1T387A20
* 硬件AIOT_DK1版本
  * C1TXA104
* Demo平台要求

  | 示例名称        | 主板       | 子板                 |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |

* 工具链版本
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL751x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL322x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL323x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL752x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )

<hr style="border-bottom:2.5px solid rgba(36, 190, 62, 1)">

### Note
* N/A
### Features

* **pem**
  * (TL721X/TL321X/TL322X/TL323X)增加 PEM DEMO.(merge_requests/@2730)
* **rf**
  * (TL322X)增加了RF PTA功能相关接口（rf_2wire_pta_init/rf_3wire_pta_init/rf_set_pta_t1_time/rf_set_pta_t2_time），及demo的适配。(merge_requests/@2734)
* **PMP_Demo**
  * ((TLSR921x/TLSR951x/TLSR922x/TLSR952x/TL751x/TL721x/TL321x/TL322x/TL323x))增加PMP(Physical Memory Protection) Demo。(merge_requests/@2657)
* **sys**
  * (TL321x) A4版本适配，并通过校准优化deepret睡眠功耗。(merge_requests/@2773)
* **flash**
  * (TL752X):增加TH25Q16U flash支持。(merge_requests/@2784)
  * (B91): 增加ZB25WQ80A flash支持。 (merge_requests/@2677)
* **audio**
  * (B92): 增加I2S支持4line模式。 (merge_requests/@2787)
* **nvm**
  * (TL322x): 增加纯NVM芯片校准适配。 (merge_requests/@2655)
### Bug Fixes 
* **sd adc**
  * (TL323X) 修复了SD ADC老化精度降低问题，。(merge_requests/@2374)
    * 详细描述：SD ADC长时间使用后，精度会随老化而降低，导致测量值与真实值存在差异。
    * 修复效果：添加防老化机制，确保SD ADC在长时间使用后精度保持稳定。
    * 更新建议：必须更新。
* **pm** 
  * (TL322X)解决了在运行过程中打开USB/AUDIO/ZB时，可能会运行异常的问题。(merge_requests/@2782)
    * 详细描述：高频运行时执行打开USB/AUDIO/ZB时，可能会打开异常。修改打开的位置到初始化接口中，添加接口pm_set_active_power_cfg用于配置不打开整个应用都不会使用的模块，用于节省功耗。
    * 修复效果：不会因为运行过程中打开USB/AUDIO/ZB而导致运行异常，但是整体功耗会略有增加。
    * 更新建议：必须更新。
    
* **rf** 
  * (TL323X)修复部分芯片低温状态下无法正常发送的问题。(merge_requests/@2802)
    * 详细描述：部分芯片当温度低于-36°时会出现发不出包的问题。
    * 修复效果：修复后温度-40°的条件下测试RF功能正常。
    * 更新建议：必须更新。

* **flash**
  * (TL752X):修复flash ZB25VQ32E四线使能失败问题。(merge_requests/@2807)
    * 详细描述：drv_nor_enable_quad()接口不支持使能ZB25VQ32E四线模式，导致程序无法运行。
    * 修复效果：添加对ZB25VQ32E四线模式的支持，程序能在ZB25VQ32E上正常运行。
    * 更新建议：使用ZB25VQ32E flash必须更新。

* **pwm**
  * (TL752X):修复timer6 clock配置错误和优化demo配置。(merge_requests/@2807)
    * 详细描述：修复timer6时钟源配置成timer5的问题和优化demo配置。
    * 修复效果：修复后timer6可以正常使用，demo更简单易用。
    * 更新建议：必须更新。
    
* **charger**
  * (TL752X): 增加cc挡位校准逻辑，防止部分芯片无法达到90-95mA需求。(merge_requests/@2711)
    * 详细描述：对于默认挡位无法校准到90-95mA范围的芯片，ATE会提高电流控制（cc）档位，并将 cc 档位的偏移值（相对于95mA档）写入efuse。当驱动设置cc时，它会加上该偏移值，并将其写入相应的寄存器中。对于部分较高cc挡位可能无法达到理论充电电流，与cc挡位偏移值有关。
    * 修复效果: 经过重新校准后，默认挡位后的电流不在90至95毫安范围内的芯片也能够满足要求。
    * 更新建议：使用charger时必须更新。
### Refactoring
* **pm**
  * (TL321X)适配A4芯片电源相关配置。(merge_requests/@2735)
* **rf**
  * (TL752X)重构了rf内部写寄存器接口（wr_reg、sub_wr、sub_wr32、wr_reg32），添加volatile与fence内存屏障，防止-O2编译优化导致寄存器写入异常。(merge_requests/@2753)
  
### BREAKING CHANGES

* **audio**
  * (TL321X) 在audio_set_stream0_dig_gain接口对A4的dmic数字增益做了调整，也同步更新了audio_get_stream0_dig_gain接口。(merge_requests/@2728)
    * 详细描述：由于A4芯片DMIC数字设计有更新，dmic path A4相比之前芯片有额外+15.5dB增益，因此在audio_set_stream0_dig_gain接口内做了调整，同时audio_get_stream0_dig_gain接口也做了相应的更新。
    * 修复效果：相同的接口参数下，A4和之前的芯片具有相近的增益，实际效果A4的增益仅比之前大1dB。
    * 更新建议：使用dmic必须更新

* **clock**
  * (TL322X)删除接口-clock_cclk_hclk_pclk_config和clock_mspi_clk_config，不再支持单独配置，如果要配置时钟，调用clock_init接口一起配置。(merge_requests/@2782)

### Performance Improvements
* **sys**
  * (TL322X/TL323X/TL321X/TL751X/TL721X/TL521X) 优化sys_init中的时钟初始化流程:先读取当前时钟源状态，仅当非RC_24M时才执行时钟切换与分频配置，防止冗余操作.(merge_requests/@2631)
* **rf**
  * (TL323X)优化不同封装的芯片间的Δf表现差异。(merge_requests/@2802)

## 3.11.2

### Version

* SDK Version: tl_platform_sdk V3.11.2
* Chip Version
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2/A3),TL321X(A1/A2/A3),TL322X(A1),TL323X(A0), TL752X(A0)
* Hardware EVK Version
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20
  * TL721X: C1T315A20 In the C1T315A20_V1_5 and earlier versions, the PD4 pin used for KEY1 is not available for any functional use.
  * TL321X: C1T335A20
  * TL322X: C1T371A20
  * TL323X: C1T388A20
  * TL752X: C1T387A20
* Hardware AIOT_DK1 Version
  * C1TXA104
* Demo Platform Requirements

  | Demo Name       | Main Board | Sub-Board            |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC1/AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |

* Toolchain Version
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL751x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL322x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL323x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL752x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### Note
* N/A
### Features
* **nvm**
  * (TL322X) Added nvm_mtp_lock_set function for MTP memory lock protection.(merge_requests/@2681)
* **flash**
  * (B91/B92/TL751X/TL721X/TL321X/TL322X/TL323X/TL752X): Add the flash_erase_block_64k and flash_erase_block_32k interfaces.(merge_requests/@2684)
### Bug Fixes

* **gpio**
  * (TL322X/TL323X/TL321X/TL751X):Fix the unexpected interrupt issue that occurred during the initialization configuration of the GPIO.(merge_requests/@2688)
    * Detailed description:When configured as rising-edge triggered, if the external GPIO input is at a high level, the gpio_set_irq initialization will result in an unexpected interrupt response.
    * After Fix:After the fix, this issue is no longer present.
    * Update recommendation: To use the GPIO edge-triggered interrupt function, the driver must be updated.
* **clock**
  * (TL752X) Fix the issue of Flash runaway caused by the excessively high rate of PLL0_BBPLL_768M_MCLK_128M_D25F_128M_N22_64M_DSP_128M_MSPI_64M.(merge_requests/@2636)
    * Detailed description: Under the configuration of PLL0_BBPLL_768M_MCLK_128M_D25F_128M_N22_64M_DSP_128M_MSPI_64M, the bus response speed does not match the clock frequency, resulting in Flash runaway.
    * After Fix: Remove the original PLL0_BBPLL_768M_MCLK_128M_D25F_128M_N22_64M_DSP_128M_MSPI_64M configuration, and add the new PLL0_BBPLL_768M_MCLK_128M_D25F_128M_N22_64M_DSP_128M_MSPI_32M configuration as a replacement.
    * Update recommendation: The configuration of PLL0_BBPLL_768M_MCLK_128M_D25F_128M_N22_64M_DSP_128M_MSPI_64M must be updated.
* **flash** 
  * (TL752X) Clean up the places where the flash interface calls memcpy to avoid conflicts between XIP and the interface.(merge_requests/@2679)
    * Detailed description: memcpy is located in the text segment. At the places where memcpy is called in the flash interface for cleaning purposes, this is done to prevent conflicts that could cause abnormal program behavior.
    * After Fix: After the repair, this problem has been resolved.
    * Update recommendation: The driver must be updated.
* **rf**    
  * (TL323X) Fixed the problem that Δf2 index failed to meet spec requirements when testing TX FDEV performance of some chips.(merge_requests/@2656)(merge_requests/@2690)
    * Detailed description: 99.9% of Δf2 values are below 185KHz in TX FDEV test of partial chips.
    * After Fix: After repair, all TX performance indicators comply with specification requirements.
    * Update recommendation: Mandatory update.

  * (TL322X) Fixed the issue of TX packet transmission anomaly that may occur in the BLE 4M and BLE 6M fastsettle mode (merge_requests/@2658)
    * Detailed description:  Repeatedly calling the 4M and 6M initialization code in the fastsettle mode may lead to abnormal packet transmission performance.
    * After Fix: In the Fastsettle mode, repeatedly invoking the 4M and 6M initialization codes will not cause abnormal performance of the transaction packet transmission.
    * Update recommendation:  The configuration of using BLE4M and BLE6M modes must be updated.

* **adc**
  * (TL752X) Remove the operations (reset/clk) other than ADC from the implementation of the enable/deinit macros.(merge_requests/@2648)
    * Detailed description: Modify the implementations of the two macros, __DRV_CPR_GPADC_CLK_ENABLE and __DRV_CPR_GPADC_DEINIT, and remove the configuration unrelated to the ADC.
    * After Fix: Fix the issue where the initialization of ADC causes crashes in N22 or D25F.
    * Update recommendation: The use of ADC requires an update.

### Refactoring
* **rf**
  * (TL321X/TL322X/TL721x)Remove the TX settle time configuration in RF initialization. The original setting was 113 μs, while the register default value is 150 μs.(merge_requests/@2686)
### BREAKING CHANGES
* N/A
### Performance Improvements
* **rf**
  * (TL323X):Optimize RX sensitivity at 2448MHz frequency point, improve by 1dB.(merge_requests/@2656)(merge_requests/@2690)

## 3.11.2

### 版本

* SDK 版本: tl_platform_sdk V3.11.2
* 芯片版本
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2/A3),TL321X(A1/A2/A3),TL322X(A1),TL323X(A0), TL752X(A0)
* 硬件评估板版本
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20
  * TL721X: C1T315A20 在C1T315A20_V1_5及之前版本中，KEY1所使用的PD4引脚无法作为任何功能使用。
  * TL321X: C1T335A20
  * TL322X: C1T371A20
  * TL323X: C1T388A20
  * TL323X: C1T387A20
* 硬件AIOT_DK1版本
  * C1TXA104
* Demo平台要求

  | 示例名称        | 主板       | 子板                 |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |

* 工具链版本
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL751x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL322x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL323x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL752x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )

<hr style="border-bottom:2.5px solid rgba(36, 190, 62, 1)">

* N/A
### Features
* **nvm**
  * (TL322X) 添加 nvm_mtp_lock_set 函数用于 MTP 内存锁定保护。(merge_requests/@2681)
* **flash**
  * (B91/B92/TL751X/TL721X/TL321X/TL322X/TL323X/TL752X): 增加 flash_erase_block_64k 和 flash_erase_block_32k 接口。(merge_requests/@2684)
### Bug Fixes
* **gpio**
  * (TL322X/TL323X/TL321X/TL751X):修复gpio在初始化配置过程中产生的一次非预期中断问题。(merge_requests/@2688)
    * 详细描述：当配置为上升沿触发时，外部gpio输入高电平，gpio_set_irq初始化完将导致一次非预期的中断响应。
    * 修复效果:修复后无该问题。
    * 更新建议：使用 GPIO沿中断触发功能必须更新驱动。
* **clock**
  * (TL752X): 修复 PLL0_BBPLL_768M_MCLK_128M_D25F_128M_N22_64M_DSP_128M_MSPI_64M 速率过快导致的 Flash 跑飞问题。(merge_requests/@2636)
    * 详细描述：原 PLL0_BBPLL_768M_MCLK_128M_D25F_128M_N22_64M_DSP_128M_MSPI_64M 配置下总线响应速度与时钟频率不匹配，导致 Flash 跑飞。
    * 修复效果: 移除原 PLL0_BBPLL_768M_MCLK_128M_D25F_128M_N22_64M_DSP_128M_MSPI_64M 配置，新增 PLL0_BBPLL_768M_MCLK_128M_D25F_128M_N22_64M_DSP_128M_MSPI_32M 配置作为替代。
    * 更新建议：使用 PLL0_BBPLL_768M_MCLK_128M_D25F_128M_N22_64M_DSP_128M_MSPI_64M 配置必须更新。
* **flash** 
  * (TL752X): 清理flash接口调用memcpy的地方，避免xip和接口冲突问题(merge_requests/@2679)
    * 详细描述： memcpy在text段中，清理flash接口中调用memcpy的地方，避免冲突导致程序异常问题
    * 修复效果：修复后无该问题
    * 更新建议：必须更新驱动
* **rf**
  * (TL323X): 修复部分芯片测试tx fdev性能时Δf2指标未能达到spec要求。(merge_requests/@2656)(merge_requests/@2690)
    * 详细描述： 部分芯片tx fdev测试中Δf2 99.9%指标小于185KHz。
    * 修复效果: 修复后tx所有性能指标均能够符合spec要求。
    * 更新建议：必须更新。

  * (TL322X): 修复 ble 4m ble 6m fastsettle 模式下可能出现的tx 发包异常问题(merge_requests/@2658)
    * 详细描述：Fastsettle 模式下重复调用4M 6M初始化代码可能会导致发包性能异常
    * 修复效果: Fastsettle 模式下重复调用4M 6M初始化代码不会导致tx 发包性能异常
    * 更新建议：使用 BLE4M BLE6M 模式配置必须更新。
* **adc**
  * (TL752X): 移除enable/deinit宏实现里除了adc外的操作。(merge_requests/@2648)
    * 详细描述：修改__DRV_CPR_GPADC_CLK_ENABLE 和 __DRV_CPR_GPADC_DEINIT这两个宏的实现方式，删除与 ADC 无关的配置部分。
    * 修复效果: 删除了与ADC无关的宏配置，修复了adc初始化引起的crash问题。
    * 更新建议：使用ADC时必须更新。

### Refactoring
* **rf**
  * (TL321X/TL322X/TL721x) 删除RF初始化中对tx settle时间的设置，原设置为113us，寄存器默认值为150us。(merge_requests/@2686)
### BREAKING CHANGES
* N/A
### Performance Improvements
* **rf**
  * (TL323X):优化rx在2448频点的sensitivity性能，提升1db。(merge_requests/@2656)(merge_requests/@2690)


## 3.11.1

### Version

* SDK Version: tl_platform_sdk V3.11.1
* Chip Version
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2/A3),TL321X(A1/A2/A3),TL322X(A1),TL323X(A0), TL752X(A0)
* Hardware EVK Version
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20
  * TL721X: C1T315A20 In the C1T315A20_V1_5 and earlier versions, the PD4 pin used for KEY1 is not available for any functional use.
  * TL321X: C1T335A20
  * TL322X: C1T371A20
  * TL323X: C1T388A20
  * TL752X: C1T387A20
* Hardware AIOT_DK1 Version
  * C1TXA104
* Demo Platform Requirements

  | Demo Name       | Main Board | Sub-Board            |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC1/AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |

* Toolchain Version
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL751x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL322x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL323x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL752x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### Note
* N/A
### Features
* N/A
### Bug Fixes
* N/A
### Refactoring
* **pm**
  * (TL323X/TL751X) Deleting some unnecessary files will not affect functionality. (merge_requests/@2635)
### BREAKING CHANGES
* N/A
### Performance Improvements
* N/A

## 3.11.1

### 版本

* SDK 版本: tl_platform_sdk V3.11.1
* 芯片版本
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2/A3),TL321X(A1/A2/A3),TL322X(A1),TL323X(A0), TL752X(A0)
* 硬件评估板版本
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20
  * TL721X: C1T315A20 在C1T315A20_V1_5及之前版本中，KEY1所使用的PD4引脚无法作为任何功能使用。
  * TL321X: C1T335A20
  * TL322X: C1T371A20
  * TL323X: C1T388A20
  * TL323X: C1T387A20
* 硬件AIOT_DK1版本
  * C1TXA104
* Demo平台要求

  | 示例名称        | 主板       | 子板                 |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |

* 工具链版本
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL751x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL322x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL323x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL752x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )

<hr style="border-bottom:2.5px solid rgba(36, 190, 62, 1)">

* N/A
### Features
* N/A
### Bug Fixes
* N/A
### Refactoring
* **pm**
  * (TL323X/TL751X) 删除一些无用文件 对功能无影响。 (merge_requests/@2635)
### BREAKING CHANGES
* N/A
### Performance Improvements
* N/A

## 3.11.0

### Version

* SDK Version: tl_platform_sdk V3.11.0
* Chip Version
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2/A3),TL321X(A1/A2/A3),TL322X(A1),TL323X(A0), TL752X(A0)
* Hardware EVK Version
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20
  * TL721X: C1T315A20 In the C1T315A20_V1_5 and earlier versions, the PD4 pin used for KEY1 is not available for any functional use.
  * TL321X: C1T335A20
  * TL322X: C1T371A20
  * TL323X: C1T388A20
  * TL752X: C1T387A20
* Hardware AIOT_DK1 Version
  * C1TXA104
* Demo Platform Requirements

  | Demo Name       | Main Board | Sub-Board            |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC1/AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |

* Toolchain Version
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL751x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL322x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL323x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL752x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### Note
* N/A
### Features
* **pm**
  * (TL323X) Added adjust peak current fucntion code and disable ret ldo after suspend wake up，disable ret/spd ldo after sleep fail. (merge_requests/@2528)
  * (TL322X) Added ret ldo voltage calibration. (merge_requests/@2573)(merge_requests/@2602)
  * (TL322X) Added to lower the clock frequency before entering the WFI mode. (merge_requests/@2599)
* **audio**
  * (TL751X) The interfaces `audio_codec0_set_dmic_a_pin`, `audio_codec0_set_dmic_b_pin`, and `audio_codec1_set_dmic_a_pin` have been updated to support enabling only one DMIC clock. (merge_requests/@2508)
* **audio demo**
  * (TL751X) Audio demo add AMIC_PLUS_DMIC_INPUT_TO_BUF_TO_LINEOUT case. (merge_requests/@2508)
* **link**
  * (TL322X) Add nvm_code, nvm_rodata, nvm_rwdata_nocopy, and nvm_rwdata_copy sections to the link file, add the macros attribute_nvm_code_sec, attribute_nvm_code_sec_noinline, attribute_nvm_rodata_sec, attribute_nvm_rwdata_nocopy_sec, and attribute_nvm_rwdata_copy_sec to compiler.h and add the Flash_NVM_Demo.(merge_requests/@2413)
* **pke**
  * (TL323X) The PKE algorithm now supports the SECP192R1 and SECP224R1 curves. (merge_requests/@2563)
* **lpd**
  * (TL323X) Add LPD calibration logic, for version A1, 1.7V gear position, compatible with A0.(merge_requests/@2570)
* **usb demo**
  * (TL751X) add audio 24bit data in usb out case. (merge_requests/@2574)
* **rf**
  * (TL321X/TL322X/TL323X)Added interfaces rf_set_tx_modulation_index and rf_set_rx_modulation_index for adjusting the modulation index (MI).(merge_requests/@2565)
  * (TL721X)Added the interface rf_set_rffe_pin to enable the hardware RFFE function.(merge_requests/@2565)
### Bug Fixes
* **rf**
  * (TL323X)Fixed the issue of inconsistent Tx power caused by the call order between rf_rx_performance_mode and power-setting functions (e.g., rf_set_power_level).(merge_requests/@2520)
    * Detailed description:Two bits related to Tx power are written with fixed values in the rf_rx_performance_mode interface. Therefore, calling this function before or after power-setting functions (e.g., rf_set_power_level) will result in inconsistent Tx Power.
    * After Fix: Tx Power is independent of the calling sequence of rf_rx_performance_mode and set power functions, and RX performance is not affected.
    * Update Recommendation:Mandatory update.
  * (TL321X)Fixed the abnormal RF packet transmission issue after deep retention wakeup when fast settle modes `TX_SETTLE_TIME_23US/TX_SETTLE_TIME_59US` are enabled. (merge_requests/@2594)
    * Detailed description:When fast settle modes `TX_SETTLE_TIME_23US/TX_SETTLE_TIME_59US` are enabled, partial RF TX configurations fail to be restored after deep retention wakeup, resulting in abnormal packet transmission.
    * After Fix: RF TX works normally for packet transmission after deep retention wakeup with the above fast settle modes enabled.
    * Update Recommendation:Mandatory update.
* **sys**
  * (TL751X) Solved the hidden danger that some chips may exceed the voltage range in a short period of time due to the lack of screening for DCDC voltage. (merge_requests/@/2526)
    * Detailed description: Move the voltage calibration setting to before the configuration of LDO and DCDC modes.
    * After Fix: Provide protection for DCDC mode and ensure the calibration value takes effect immediately after mode setup.
    * Update Recommendation: Mandatory update.
  * (TL323X) Fixed the issue where RF power-on operation caused system crash when the system was operating at high frequency. (merge_requests/@/2580)
    * Detailed description: Before setting analog register 0x7d, if system clock is at high frequencies, the system may crash.
    * After Fix: During the system init setting analog register 0x7d, at this moment, the system clock is 24M RC，the system runs normally, active current increases by about 110ua.
    * Update Recommendation: Mandatory update.
  * (TL322X) Fixed the issue where flash operations failed when nvm startup. (merge_requests/@/2587)
    * Detailed description: In nvm stratup situation, flash read/write failed because flash was not wake up.
    * After Fix: flash was wake up in nvm startup process and flash operation in user application is normal.
    * Update Recommendation: Mandatory update.
* **adc**
  * (TL323X)Fixed the issue where the ADC vbat mode failed to accurately sample low voltages at normal temperatures. (merge_requests/@2476)
    * Detailed description:The VBAT_MODE_BELOW_2V2_DETECT_EN configuration macro has been removed, and the internal implementation of sd_adc_calculate_voltage has been modified. The sd_adc_set_vbat_4p_calib_vref interface has been added to implement the 4-point calibration logic, which is compatible with the original 2-stage (curved and linear) calibration of A0. The lpc_vbat_vol_detect_deinit interface has also been added to disable the voltage detection function below 2.2V for VBAT.
    * After Fix: When the VBAT is sampled at voltages below 2.3V at room temperature, the error has been reduced from the original 100mv to 20mv.
    * Update Recommendation:It is recommended to update when using ADC.
  * (TL323X)Optimized GPIO 1/4 voltage divider sampling accuracy for 0mV~30mV. (merge_requests/@2538)
    * Detailed description:Since GPIO performs with higher precision in 1/1 attenuation (no division) mode when capturing 0~30mV, the efuse_set_sd_adc_calib_value interface has been added to calibrate 1/1 mode sampling. Additionally, the sd_adc_div_switch_adjust_rescale interface was introduced to enable dynamic switching: the system now automatically switches to 1/1 mode for samples below 50mV to enhance accuracy, while forcing a switch back to 4/1 mode for samples exceeding 1000mV to ensure range coverage.
    * After Fix: The measurement error for voltages below 30mV has been significantly reduced from 10mV to approximately 3mV.
    * Update Recommendation:Recommended for applications requiring high-precision sampling in the 0~30mV range.
* **pwm**
  * (TL322X) Fixed an issue where the PWM continue mode could not generate interrupts normally due to incorrect interface configuration. (merge_requests/@2549)
    * Detailed description: Added pwm_irq_type_e enum to distinguish different interrupt types, and handled the special case of PWM0 through the is_pwm0_special_irq interface.
    * After Fix: PWM continue mode can now generate interrupts normally.
    * Update recommendation: Recommended to update when using PWM.
* **efuse**
  * (TL321X/TL323X)Fixed the risk of incorrect chip ID reading in the efuse_get_chip_id interface. (merge_requests/@2523)(merge_requests/@2596)
    * Detailed description: The eFuse clock was not configured for the efuse_get_chip_id interface, which may result in incorrect chip ID reading when called under different clock conditions.
    * After Fix: Calling this interface at any clock frequency carries no risk of a chip ID read error.
    * Update Recommendation: When using the efuse_get_chip_id interface, the `drivers/lib/libdriver.a` file of the corresponding chip must be updated.
* **gpio**
  * (TL323X/TL321X/TL322X/TL751X)Fixed the issue where the GPIO IRQ mask could not be turned off.(merge_requests/@2582)
    * Detailed description: After calling gpio_clr_irq_mask, the GPIO interrupt will continue to be triggered.
    * After Fix: Call the function gpio_clr_irq_mask, and the GPIO interrupt will no longer be triggered.
    * Update Recommendation:It is recommended to update when using GPIO IRQ.
### Refactoring
* **.S**
  * (TL321X) Add an RF software configuration call to the cstartup_flash.S file; related interface: rf_sw_config. (merge_requests/@2560)
* **USB_Demo**
  * (TL322X) Optimized constant definitions for USB CDC management requests (Set Line Coding, Get Line Coding, Set Control Line State, Send Break), and rename cdc_line_coding_t to usb_cdc_line_coding_t. (merge_requests/@2608)(merge_requests/@2622)
* **driver src**
  * (B91/B92/TL321X/TL721X/tl323x/TL751X) To resolve warnings generated by static code analysis, the following source files have been modified by implementing security-conscious type casting, null pointer checks, and explicit initialization of local variables: (merge_requests/@2609)
    - chip/B91/drivers/aes.c
    - chip/B92/drivers/aes.c
    - chip/TL321x/drivers/audio.c
    - chip/TL721x/drivers/dma.h
    - chip/tl323x/drivers/dma.h
    - chip/tl751x/drivers/dma.h
    - common/bt_debug/dbgport.c
### BREAKING CHANGES
* **gpio**
  * (TL751X)The four I/O pins, PA0, PA1, PA2, and PB0, do not support 3.3V and can only work at 1.8V.(merge_requests/@2515)
### Performance Improvements
* N/A

## 3.11.0

### 版本

* SDK 版本: tl_platform_sdk V3.11.0
* 芯片版本
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2/A3),TL321X(A1/A2/A3),TL322X(A1),TL323X(A0), TL752X(A0)
* 硬件评估板版本
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20
  * TL721X: C1T315A20 在C1T315A20_V1_5及之前版本中，KEY1所使用的PD4引脚无法作为任何功能使用。
  * TL321X: C1T335A20
  * TL322X: C1T371A20
  * TL323X: C1T388A20
  * TL323X: C1T387A20
* 硬件AIOT_DK1版本
  * C1TXA104
* Demo平台要求

  | 示例名称        | 主板       | 子板                 |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |

* 工具链版本
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL751x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL322x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL323x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL752x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )

<hr style="border-bottom:2.5px solid rgba(36, 190, 62, 1)">

### Note
* N/A
### Features
* **pm**
  * (TL323X) 新增了调整peak电流的驱动接口，以及suspend唤醒后关掉ret ldo, 睡眠失败后关掉ret/spd ldo。 (merge_requests/@2528)
  * (TL322X) 新增了ret ldo电压的校准。 (merge_requests/@2573)(merge_requests/@2602)
  * (TL322X) 新增了进wfi模式前降低时钟频率的功耗优化方案. (merge_requests/@2599)
* **audio**
  * (TL751X) 更新了 `audio_codec0_set_dmic_a_pin`, `audio_codec0_set_dmic_b_pin`和 `audio_codec1_set_dmic_a_pin`接口,支持只使能任意一个dmic clk。(merge_requests/@2508)
* **audio demo**
  * (TL751X) Audio Demo增加了AMIC_PLUS_DMIC_INPUT_TO_BUF_TO_LINEOUT示例。(merge_requests/@2508)
* **link**
  * (TL322X) link 文件中新增 nvm_code, nvm_rodata, nvm_rwdata_nocopy 和 nvm_rwdata_copy 段, complier.h 中新增 attribute_nvm_code_sec, attribute_nvm_code_sec_noinline, attribute_nvm_rodata_sec, attribute_nvm_rwdata_nocopy_sec 和 attribute_nvm_rwdata_copy_sec 宏，并新增 Flash_NVM_Demo。 (merge_requests/@2413)
* **pke**
  * (TL323X) pke 算法新增 SECP192R1 曲线和 SECP224R1 曲线支持。(merge_requests/@2563)
* **lpd**
  * (TL323X) 增加LPD校准逻辑，用于A1版本，1.7V挡位,兼容A0。(merge_requests/@2570)
* **usb demo**
  * (TL751X) 增加了audio 24bit位宽数据输入，usb输出的使用case。(merge_requests/@2574)
* **rf**
  * (TL321X/TL322X/TL323X)新增rf_set_tx_modulation_index/rf_set_rx_modulation_index调整MI的接口。(merge_requests/@2565)
  * (TL721X)新增rf_set_rffe_pin使能硬件RFFE功能接口。(merge_requests/@2565)
### Bug Fixes
* **rf**
  * (TL323X)修复了以解决rf_rx_performance_mode与set power函数调（如rf_set_power_level）用先后顺序引起的power不一致问题。(merge_requests/@2520)
    * 详细描述：与Tx power相关的2个bit在rf_rx_performance_mode接口中被写入固定值，因此在set power函数（如rf_set_power_level）前后调用该函数会导致Tx Power不一致。
    * 修复效果：Tx Power与rf_rx_performance_mode/set power函数调用顺序无关，rx性能未受影响 。
    * 更新建议：必须更新。
  * (TL321X)修复了开启fast settle的'TX_SETTLE_TIME_23US'/'TX_SETTLE_TIME_59US'模式,deep retention唤醒后RF发包异常的问题。(merge_requests/@2594)
    * 详细描述：开启fast settle的'TX_SETTLE_TIME_23US'/'TX_SETTLE_TIME_59US'模式,deep retention唤醒后RF TX部分配置未恢复导致发包异常。
    * 修复效果：开启fast settle的'TX_SETTLE_TIME_23US'/'TX_SETTLE_TIME_59US'模式,deep retention唤醒后RF TX正常发包。
    * 更新建议：必须更新。
* **sys**
  * (TL751X) 解决了因为没有筛选DCDC电压，可能会有一些芯片在很短的时间电压可能超过电压范围的隐患。(merge_requests/@/2526)
    * 详细描述：将电压校准值的设置移动到配置LDO,DCDC模式前的位置。
    * 修复效果：这样对于DCDC模式能起到保护效果，使校准值能在设置完模式后就立马生效。
    * 更新建议：必须更新。
  * (TL323X) 修复了在系统高频运行时，RF上电操作导致系统崩溃的问题。(merge_requests/@/2580)
    * 详细描述：在设置模拟寄存器0x7d之前，如果系统时钟处于高频状态，系统可能会崩溃。
    * 修复效果：在系统初始化过程中设置模拟寄存器0x7d，此时系统时钟为24M RC，系统正常运行, active电流增加110ua左右。
    * 更新建议：必须更新。
  * (TL322X) 修复了使用 NVM 启动时，进行 Flash 读写等操作失败的问题。(merge_requests/@/2587)
    * 详细描述：在nvm启动场景中，如果flash没有唤醒，后续的flash操作会失败。
    * 修复效果：在nvm启动的启动流程增加flash唤醒，保证后续的flash操作正常。
    * 更新建议：必须更新。
* **adc**
  * (TL323X)修复了ADC vbat模式常温下采样低电压不准的问题。(merge_requests/@2476)
    * 详细描述：移除了VBAT_MODE_BELOW_2V2_DETECT_EN配置宏，修改了sd_adc_calculate_voltage内部实现，增加了sd_adc_set_vbat_4p_calib_vref 接口用于4点校准逻辑，兼容A0原来2段式（曲线和直线）校准，增加lpc_vbat_vol_detect_deinit 接口用于关闭VBAT2.2V以下电压检测功能。
    * 修复效果：常温下VBAT采样2.3V以下电压时，误差由原来100mv降低到20mv。
    * 更新建议：使用adc时建议更新。
  * (TL323X)优化 GPIO 4 分压采样 0mV~30mV 精度问题 (merge_requests/@2538)
    * 详细描述：鉴于 GPIO 在 1 分压模式下采集 0~30mV 电压具有更高的精度，本次更新新增了 efuse_set_sd_adc_calib_value 接口，专门用于校准 1 分压模式下的采样偏置。同时引入 sd_adc_div_switch_adjust_rescale 接口实现分压模式的动态切换：当采样电压低于 50mV 时，系统将自动切换至 1 分压模式以提升精度；当采样电压高于 1000mV 时，则强制切换回 4 分压模式以保证量程。
    * 修复效果：30mV 以下极小电压的采集误差从原先的 10mV 显著降低至 3mV 左右
    * 更新建议：若应用场景涉及 0~30mV 极低电压的精确采集，建议同步此更新。
* **pwm**
  * (TL322X)修复了由于接口配置错误导致pwm continue模式不能正常产生中断的问题。(merge_requests/@2549)
    * 详细描述：新增pwm_irq_type_e枚举，用于区分不同的中断类型，以及通过is_pwm0_special_irq接口处理PWM0的特殊性。
    * 修复效果：可以正常产生pwm continue模式的中断。
    * 更新建议：使用pwm时建议更新。
* **efuse**
  * (TL321X/TL323X)修复efuse_get_chip_id接口获取chip id错误的风险。(merge_requests/@2523)(merge_requests/@2596)
    * 详细描述：efuse_get_chip_id接口未配置efuse时钟，不同时钟下调用此接口会有获取chip id错误的风险。
    * 修复效果：在任意时钟下调用此接口无读错chip id的风险。
    * 更新建议：使用efuse_get_chip_id接口时必须更新对应芯片的`drivers/lib/libdriver.a`。
* **gpio**
  * (TL323X/TL321X/TL322X/TL751X) 修复了gpio irq mask 无法关闭的问题。(merge_requests/@2582)
    * 详细描述：调用gpio_clr_irq_mask后，gpio中断会继续触发。
    * 修复效果：调用函数gpio_clr_irq_mask，gpio中断不会继续触发。
    * 更新建议：使用gpio irq时建议更新。
### Refactoring
* **.S**
  * (TL321X) cstartup_flash.S 文件增加 RF 软件配置调用，相关接口：rf_sw_config。(merge_requests/@2560)
* **USB_Demo**
  * (TL322X) 对 USB CDC 管理类请求码（Set Line Coding、Get Line Coding、Set Control Line State、Send Break）进行常量定义优化，并将 cdc_line_coding_t 重命名为 usb_cdc_line_coding_t。(merge_requests/@2608)(merge_requests/@2622)
* **driver src**
  * (B91/B92/TL321X/TL721X/tl323x/TL751X) 为了解决代码静态扫描带来的警告，以下源文件已通过安全类型强转、指针非空校验、局部变量显式初始化等方式完成修改： (merge_requests/@2609)
    - chip/B91/drivers/aes.c
    - chip/B92/drivers/aes.c
    - chip/TL321x/drivers/audio.c
    - chip/TL721x/drivers/dma.h
    - chip/tl323x/drivers/dma.h
    - chip/tl751x/drivers/dma.h
    - common/bt_debug/dbgport.c
### BREAKING CHANGES
* **gpio**
  * (TL751X)PA0、PA1、PA2 及 PB0 这四个 I/O 引脚不支持 3.3V 电平，仅支持 1.8V 工作电压。(merge_requests/@2515)
### Performance Improvements
* N/A

## 3.10.0

### Version

* SDK Version: tl_platform_sdk V3.10.0
* Chip Version
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2/A3),TL321X(A1/A2/A3),TL322X(A1),TL323X(A0)
* Hardware EVK Version
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20
  * TL721X: C1T315A20 In the C1T315A20_V1_5 and earlier versions, the PD4 pin used for KEY1 is not available for any functional use.
  * TL321X: C1T335A20
  * TL322X: C1T371A20
  * TL323X: C1T388A20
* Hardware AIOT_DK1 Version
  * C1TXA104
* Demo Platform Requirements
 
  | Demo Name       | Main Board | Sub-Board            |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC1/AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |

* Toolchain Version
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL751x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL322x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL323x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### Note

### Features

* **rf**
  * (TL323X) Implement the relevant interfaces for the Fast Settle function and supplement the corresponding sample code for usage. (merge_requests/@2398)

* **audio**
  * (TL751X) I2S add audio_set_i2s_clk_as_mclk interface to output i2s mclk. (merge_requests/@2331)
  * (TL721X) Added audio_mic_high_pass_filter_en interface to enable or disable high-pass filter.(merge_requests/@2430)

* **pm**
  * (TL323X) Added vdd1v8 voltage calibration. (merge_requests/@2378)(merge_requests/@2394)
  * (TL323X) Added voltage calibration. (merge_requests/@2338)(merge_requests/@2394)

* **JTAG**
  * (tl322x) Added the sdp_set_pin_en interface to support JTAG 2-wire debugging; introduced the JTAG_MODE macro for one-click configuration to enter JTAG mode. (merge_requests/@2407)
  * (tl323x) Introduced the JTAG_MODE macro for one-click configuration to enter JTAG mode. (merge_requests/@2423)  

* **rf**
  * (TL322X) Add rf_rx_timing_seq_shorten interface to shorten the rx timing sequence. (merge_requests/@2409)
  * (TL322X) Add rf_set_tx_power_down_delay interface to set tx power down delay. (merge_requests/@2409)
  * (TL322X) Add rf_set_tx_trailer_len interface to set tx trailer length. (merge_requests/@2409)
  * (TL322X) Add rf_set_pa_ramp_step interface to set pa ramp step. (merge_requests/@2409)
  * (TL322X) Add rf_set_modem_hp_pdet_threshold interface to set rx pdet threshold.(merge_requests/@2409)

* **flash**
  * (TL322X) Add flash erase interfaces with block sizes of 32K and 64K. (merge_requests/@2431)

* **nvm**
  * （TL322X）Add the NVM module。(merge_requests/@2457)

### Bug Fixes
* **sys**
  * (TL321X)Adjust the retention ldo voltage from 0.8V to 0.95V. (merge_requests/@2469)
    * Detailed description: When using deep retention sleep, the device would probabilistically crash after waking up with the default retention ldo setting of 0.8V.
    * After Fix: After raising the voltage, the device can work normally after deep retention wake-up, but electric increased by approximately 0.5 uA.
    * Update Recommendation: An update is mandatory when using deep retention sleep.
* **USB** 
  * (TL322X) Fixed the issue where using USB to enter suspend sleep mode caused the system to fail to respond normally to USB interrupts upon waking up. (merge_requests/@2339)
    * Detailed description: In the USB interrupt service function, the suspend sleep was called, which led to the incorrect configuration of usb::complete, resulting in the inability to respond to USB interrupts normally subsequently and the interruption being blocked.
    * After Fix: By entering USB into suspend sleep and then waking up, it is possible to respond to USB interrupts normally.
    * Update Recommendation: When using the usb function, an update is mandatory.
  * (TL322X) Fixed an issue where USB devices failed to enumerate properly after the computer restarted.(merge_requests/@2434)
    * Detailed description: During USB suspend interrupts, the PCGC and PHY clocks are disabled. If the computer restarts, the USB ports remain powered but enter USB suspend mode. After the restart completes, the system does not enter resume interrupt mode. Since the PCGC and PHY remain disabled, USB devices cannot be enumerated.
    * After Fix: After restarting the computer, USB devices enumerate normally.
    * Update Recommendation: When using the usb function, an update is mandatory.

* **adc** 
  * (TL751X)The problem of the collected voltage decreasing over time has been resolved.(merge_requests/@2337)
    * Detailed description: Over time, the reference voltage of the ADC gradually decreases. This change causes deviations in the collected voltage values, thereby affecting the accuracy of the measurements.
    * After Fix：The reference voltage of the ADC is relatively stable, resulting in more accurate collected voltage values.
    * Update Recommendation：When using ADC, updates must be performed.

  * (TL322X)The issue of sampling value anomalies when using SAR0 and SAR1 together in different configurations has been resolved.(merge_requests/@2448)
    * Detailed description: When using SAR0 and SAR1 together, different voltage prescale ratios can affect the accuracy of the sampling values.
    * After Fix：Both SAR0 and SAR1 can be used simultaneously, and the sampling values are normal.
    * Update Recommendation：When both SAR0 and SAR1 are used simultaneously, an update must be performed.
  
* **pm** 
  * (tl321x/tl721x/tl322x/tl323x)The issue of the sleep function being called when the wake-up source remained active and causing a runtime error has been resolved.(merge_requests/@2362)
    * Detailed description: In the sleep function, the PLL module is turned off until it is awakened and then reopened. If the wake-up source persists and the actual sleep has not occurred, the PLL module will not be reopened, resulting in abnormal clock operation. The logic has been modified; instead of manually turning off the PLL module, it will be automatically turned off only when the device is truly in sleep mode.
    * After Fix: The sleep function can run normally when the wake-up source persists.
    * Update Recommendation: It must be updated.

* **gpio** 
  * (tl322x)Implemented the gpio_set_mspi_pin_ie_en and gpio_set_mspi_pin_ie_dis interfaces.(merge_requests/@2401)
    * Detailed description: This interface has no effect on Mspi pin operations.
    * After Fix: Using this interface, you can enable or disable the MSPI pin and activate or deactivate the MSPI function.
    * Update Recommendation: If this interface is used, it must be updated.

* **rf** 
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x/TL321x/TL721x) Fixed the issue of incorrect parameter type for the rf_tx_acc_code_pipe_en interface (merge_requests/@2362)
    * Detailed Description: The parameter type of the rf_tx_acc_code_pipe_en interface was changed from rf_channel_e to unsigned char. The pipe definition (as bit * positions) in the rf_channel_e enumeration was inconsistent with the actual register configuration logic.
    * After Effect: The pipe value is correctly set after configuring rf_tx_acc_code_pipe_en.
    * Update Recommendation: Mandatory update.
  * (TL322X) Fixed minor packet loss issue in BLE coded PHY S2/S8 RX.(merge_requests/@2424)
     * Detailed Description: During BLE coded PHY S2/S8 communication, when the TX energy is sufficiently high, a small packet loss issue                         (0.1%–0.2%) still occurs at the RX end.
     * After Fix：Modify RX-related configurations to achieve zero packet loss at the RX end when energy is sufficiently high.
     * Update Recommendation:  The update is mandatory when using the BLE Coded PHY S2/S8.
  * (TL322X) Fix the sync error issue of TX during BQB testing for BLE Coded PHY S2/S8.(merge_requests/@2424)
     * Detailed Description: Synchronization errors are observed on certain test instruments when performing BQB certification testing for BLE Coded PHY S2/S8.
     * After Fix：PA ramp-related configurations were modified, and sync errors no longer occur in Coded PHY S2/S8 TX testing.
     * Update Recommendation:  The update is mandatory when using the BLE Coded PHY S2/S8.
     
* **JTAG**
  * (tl322x) Fixed incorrect GPIO mux configuration in the jtag_sdp_set_pin interface, which prevented JTAG from connecting. (merge_requests/@2407)
    * Details: The JTAG GPIO mux function was mis-configured within the jtag_sdp_set_pin interface.
    * Result: The JTAG GPIO mux function is now correctly configured in the jtag_sdp_set_pin interface.
    * Update recommendation: When using the JTAG function, an update is mandatory. 

* **audio**
  * (TLSR921x/TLSR951x) Solved the issue of no sound from the Audio DMIC. (merge_requests/@2443)
    * Details: All GPIO(except sws) input function was disabled by the gpio_shutdown interface in the platform_init resulting in no sound from dmic.
    * After Fix: Dmic data IO input function is enabled by audio_set_dmic_pin interface, Audio Dmic is normal after fix.
    * Update recommendation: Must be updated if Audio Dmic is used.

### Refactoring

### BREAKING CHANGES
* **sys**
  * (TL323X)Adjusted LPD (Low-Voltage Protection) software configuration logic to prevent unintended LPD triggering during chip power-up or wake-up from sleep mode, which could lead to system lock-up and failure to operate normally. (merge_requests/@2333)
  * Detailed Description:The original configuration sequence of digital and analog modules deviated from the intended design. This could cause the LPD module to be falsely triggered due to abnormal state detection when the supply voltage was below 2.1V during power-up or wake-up from sleep mode, resulting in system lock-up and malfunction. To resolve this issue, the initialization order of digital and analog modules has been restructured, and explicit state flag clearing has been added at critical stages to ensure the LPD module remains in a controlled state during early power-up.
  * After Effect: After optimization, unintended LPD triggering during power-up and wake-up is effectively prevented. The reliability and stability of chip startup have been significantly improved. Meanwhile, the minimum operating voltage has been reduced from 2.1V to 1.9V.
  * Update Recommendation:Firmware update is required.
  * Note: The solution is under continuous optimization.
* **audio**
  * (TL721X) The digital gain of A3 dmic is modified in audio_set_stream0_dig_gain interface and audio_get_stream0_dig_gain is updated as well.(merge_requests/@2419/@2429)
  * Detailed Description: Due to the internal digital update of the DMIC of A3 chip, the DMIC path of A3 has an additional gain of 15.5dB compared to A2 (1->6, -1->-6, 20lg6=15.5dB). Therefore,the gain of A3 is modified in audio_set_stream0_dig_gain interface. And make corresponding adjustments to the audio_get_stream0_dig_gain interface as well.
  * After Effect: The same digital macro has the similar effect in A2 and A3, the gain of A3 is only 1dB greater than that of A2 after using updated interface.
  * Update Recommendation: Mandatory update.

* **adc**
  * (TL322X) Added SAR1 ADC calibration function (merge_requests/@2448)
  * Detailed description: Modified the parameters passed to adc_calculate_voltage, removed the adc_set_gpio_calib_vref and adc_set_vbat_calib_vref interfaces, and added the adc_set_sar0_gpio_calib_vref, adc_set_sar0_vbat_calib_vref, and adc_set_sar1_gpio_calib_vref functions.
  * After effect: Supports SAR1 ADC calibration function.
  * Update recommendation: Must update when using SAR1.

* **audio**
  * (TL721X)Compensation is implemented inside audio_set_stream0_dig_gain to resolve the inconsistent digital gain between Chip A3 and A2 under the same parameters.(merge_requests/@2419/@2429)
    * Detailed Description：As the digital design of the DMIC on Chip A3 has been updated, the DMIC path of A3 has an additional +15.5 dB gain compared to A2. Therefore, software compensation is applied in the audio_set_stream0_dig_gain interface.
    * After Fix：With the same interface parameters, A2 and A3 achieve similar gain levels. In practice, the gain of A3 is only 1 dB higher than that of A2.
    * Update Recommendation：Must be updated when using DMIC.

### Performance Improvements

* **adc**
  * (TL322X)In the adc_pin_config, we will add a configuration to disable the pull-up and pull-down resistors for the pins, setting them to a floating state. This measure aims to prevent any inaccuracies in ADC readings that may arise from pull-up or pull-down resistors present on the pins during ADC usage.(merge_requests/@2416)

* **rf**
  * (TL322X)Optimize the digital DC signal to address the receiving sensitivity differences between chips.(merge_requests/@2409)
  
## 3.10.0

### 版本

* SDK 版本: tl_platform_sdk V3.10.0
* 芯片版本
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2/A3),TL321X(A1/A2/A3),TL322X(A1),TL323X(A0)
* 硬件评估板版本
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20
  * TL721X: C1T315A20 在C1T315A20_V1_5及之前版本中，KEY1所使用的PD4引脚无法作为任何功能使用。
  * TL321X: C1T335A20
  * TL322X: C1T371A20
  * TL323X: C1T388A20
* 硬件AIOT_DK1版本
  * C1TXA104
* Demo平台要求

  | 示例名称        | 主板       | 子板                 |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |

* 工具链版本
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL751x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL322x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL323x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )

<hr style="border-bottom:2.5px solid rgba(36, 190, 62, 1)">

### Note

### Features

* **rf**
  * (TL323X) 添加fast settle功能相关接口及使用示例代码。 (merge_requests/@2398)
  
* **audio**
  * (TL751X) 增加了audio_set_i2s_clk_as_mclk接口用于引出i2s mclk。 (merge_requests/@2331)
  * (TL721X) 增加了audio_mic_high_pass_filter_en接口用于使能或失能高通滤波器。(merge_requests/@2430)

* **pm**
  * (TL323X) 增加了vdd1v8电压校准功能。 (merge_requests/@2378)(merge_requests/@2394)
  * (TL323X) 增加了电压校准功能。 (merge_requests/@2338)(merge_requests/@2394)

* **JTAG** 
  * (tl322x)新增接口sdp_set_pin_en，支持jtag两线调试；新增宏JTAG_MODE，支持一键可配进入jtag模式。(merge_requests/@2407)
  * (tl323x)新增宏JTAG_MODE，支持一键可配进入jtag模式。(merge_requests/@2423)

* **rf**
  * （TL322X）添加“rf_rx_timing_seq_shorten”接口以缩短收包时序。(merge_requests/@2409)
  * （TL322X）添加“rf_set_tx_power_down_delay”接口以设置tx power down延迟。(merge_requests/@2409)
  * （TL322X）添加“rf_set_tx_trailer_len”接口以设置tx trailer长度。(merge_requests/@2409)
  * （TL322X）添加“rf_set_pa_ramp_step”接口以设置pa ramp step。(merge_requests/@2409)
  * （TL322X）添加“rf_set_modem_hp_pdet_threshold”接口以设置modem hp 模式下接收 PDET 阈值。(merge_requests/@2409)

* **nvm**
  * （TL322X）添加NVM模块。(merge_requests/@2457)

### Bug Fixes
* **sys**
  * (TL321X)retention ldo电压从0.8V抬到0.95V。 (merge_requests/@2469)
    * 问题描述：使用deep retention睡眠时，用默认的retention ldo挡位0.8V会出现唤醒后低概率性死机。
    * 修复结果：抬高电压后，deep rentention唤醒后能正常工作, 但deep rentention睡眠电流增加约0.5uA。
    * 更新建议：在使用deep retention睡眠时，必须进行更新。

* **adc** 
  * (TL751X)修复了采集电压出现随时间递减的问题。(merge_requests/@2337)
    * 问题描述：随着时间的推移，ADC的参考电压逐渐下降，这一变化导致采集的电压值出现偏差，从而影响了测量的准确性。
    * 修复结果：ADC参考电压比较稳定，采集到的电压值也更加准确。
    * 更新建议：在使用ADC时，必须进行更新。
  * (TL322X)解决了SAR0与SAR1在不同配置下共同使用时采样值异常的问题。(merge_requests/@2448)
    * 问题描述：在SAR0与SAR1共同使用时，不同的分压系数会影响采样值的正确性。
    * 修复结果：可以同时使用SAR0和SAR1，且采样值正常。
    * 更新建议：同时使用SAR0和SAR1时，必须进行更新。
  
* **USB** 
  * (TL322X)修复使用USB进入suspend睡眠，唤醒后无法正常响应USB中断的问题。(merge_requests/@2339)
    * 详细描述：在USB的中断服务函数中，调用suspend睡眠，导致usb的complete没有被正确配置，从而后续无法正常响应USB中断，中断被阻塞。
    * 修复效果：使用USB进入suspend睡眠，唤醒后能够正常响应USB中断。
    * 更新建议：使用usb功能时必须更新。
  * (TL322X)修复电脑重启后，USB 无法正常枚举的问题。(merge_requests/@2434)
    * 详细描述：在 USB suspend 中断中会把 PCGC 和 PHY 的时钟关掉，如果电脑重启，USB 端口不会断电，但是会进入 USB suspend，电脑重启完成后，不会进入 resume 中断，PCGC 和 PHY 没有打开，导致 USB 无法枚举。
    * 修复效果：电脑重启后 USB 正常枚举。
    * 更新建议：使用usb功能时必须更新。

* **pm** 
  * (tl321x/tl721x/tl322x/tl323x)解决了在唤醒源一直存在的时候调用睡眠函数，发生运行异常的问题。(merge_requests/@2362)
    * 详细描述：睡眠函数中关掉了PLL模块，直到唤醒时重新打开PLL，如果唤醒源一直存在，没有真正进睡眠，就不会重新打开PLL，导致时钟异常。修改逻辑，不手动关闭PLL模块，只在真正睡眠时自动关闭PLL模块。
    * 修复效果：在唤醒源一直存在的时候调用睡眠函数运行正常。
    * 更新建议：必须更新。

* **gpio** 
  * (tl322x)修复了gpio_set_mspi_pin_ie_en 和 gpio_set_mspi_pin_ie_dis 接口。(merge_requests/@2401)
    * 详细描述：该接口对mspi pin操作不生效。
    * 修复效果：使用该接口将mspi pin使能或关闭mspi功能。
    * 更新建议：如果使用了该接口，则必须更新。

* **rf** 
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x/tl321x/tl721x)修复了rf_tx_acc_code_pipe_en 接口参数类型错误问题。(merge_requests/@2362)
    * 详细描述：rf_tx_acc_code_pipe_en 接口参数类型从 rf_channel_e 改为 unsigned char.rf_channel_e 枚举中对pipe 定义为bit位和实际寄存器设置逻辑不一致。
    * 修复效果：rf_tx_acc_code_pipe_en 设置后pipe值正确。
    * 更新建议：必须更新。
  * (TL322X)修复BLE coded PHY S2/S8 RX少量丢包问题。(merge_requests/@2424)
    * 详细描述：BLE coded PHY S2/S8 通信时当TX能量足够大时，RX端仍存在少量丢包的问题（0.1%~0.2%）。
    * 修复效果：修改RX相关配置，当能量足够大时rx端丢包率为0。
    * 更新建议：使用BLE coded PHY S2/S8时必须更新。
  * (TL322X)修复BLE coded PHY S2/S8 BQB测试tx时sync error的问题。(merge_requests/@2424)
    * 详细描述：BLE coded PHY S2/S8 在进行BQB测试时，部分仪器会出现sync error的错误。
    * 修复效果：修改PA ramp相关配置，测试coded PHY S2/S8 tx时未再出现sync error的问题。
    * 更新建议：使用BLE coded PHY S2/S8时必须更新。

* **JTAG** 
  * (tl322x)修复了jtag_sdp_set_pin接口gpio mux功能配置错误，导致jtag无法连接的问题。(merge_requests/@2407)
    * 详细描述：jtag_sdp_set_pin接口中jtag gpio mux功能配置错误。
    * 修复效果：jtag_sdp_set_pin接口中jtag gpio mux功能配置正确。
    * 更新建议：使用jtag功能时必须更新。

* **audio**
  * (TLSR921x/TLSR951x)解决了Audio DMIC没有声音的问题。 (merge_requests/@2443)
    * 详细描述: platform_init中的gpio_shutdown接口禁用了所有GPIO（sws除外）输入功能，导致dmic没有声音。
    * 修复效果: Dmic数据IO的输入功能在audio_set_dmic_pin中使能，dmic功能恢复正常。
    * 更新建议: 如果使用了audio dmic,则必须更新。

### Refactoring

### BREAKING CHANGES
* **sys**
  * (TL323X)调整LPD(低电压保护)软件配置逻辑，防止芯片上电时或睡眠唤醒后误触发LPD，进而引发系统锁死，无法正常工作。(merge_requests/@2333)
    * 详细描述：数字与模拟模块的配置顺序与预期不符，可能导致芯片在上电低于2.1V和睡眠唤醒过程中，LPD模块因状态判断异常而被误触发，进而引发系统锁死，无法正常工作。为解决该问题，对数字与模拟模块的初始化顺序进行了重构，并在关键阶段增加状态位清零操作，确保LPD模块在上电初期处于可控状态。
    * 修复效果：优化后，有效避免了上电和睡眠唤醒过程中的误触发LPD风险，提升了芯片启动的可靠性与稳定性，同时最低工作电压从2.1V降低到1.9V。
    * 更新建议：必须更新。
    * Note: 该方案内部正在持续优化中。
* **audio**
  * (TL721X)在 audio_set_stream0_dig_gain 接口内部做补偿 ，解决相同参数下，A3芯片和A2芯片数字增益不一致问题 .(merge_requests/@2419/@2429)
    * 详细描述：由于A3芯片DMIC 数字设计有更新，dmic path A3 相比A2 有额外+15.5dB增益，因此在audio_set_stream0_dig_gain接口内做了软件补偿。
    * 修复效果：相同的接口参数下，A3和A2 具有相近的增益，实际效果A3的增益仅比A2大1dB.
    * 更新建议：使用dmic 必须更新

* **adc**
  * (TL322X)增加sar1 adc校准功能。(merge_requests/@2448)
  * 详细描述：修改了adc_calculate_voltage传入参数，删除了adc_set_gpio_calib_vref和adc_set_vbat_calib_vref接口，增加了adc_set_sar0_gpio_calib_vref、adc_set_sar0_vbat_calib_vref、adc_set_sar1_gpio_calib_vref函数。
  * 修复效果：支持sar1 adc校准功能。
  * 更新建议：使用sar1时必须更新。

### Performance Improvements

* **adc**
  * (TL322X) 在adc_pin_config中增加取消引脚的上下拉配置，使其处于浮空状态。此举旨在防止在使用ADC时，引脚上的上下拉电阻可能导致ADC采集结果不准确。(merge_requests/@2416)

* **rf**
  * (TL322X)优化数字直流信号，解决芯片间接收灵敏度差异。(merge_requests/@2409)

## V3.9.0(ER)

### Version

* SDK Version: tl_platform_sdk V3.9.0
* Chip Version
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2/A3),TL321X(A1/A2/A3),TL322X(A1),TL323X(A0)
* Hardware EVK Version
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20
  * TL721X: C1T315A20 In the C1T315A20_V1_5 and earlier versions, the PD4 pin used for KEY1 is not available for any functional use.
  * TL321X: C1T335A20
  * TL322X: C1T371A20
  * TL323X: C1T388A20
* Hardware AIOT_DK1 Version
  * C1TXA104
* Demo Platform Requirements
 
  | Demo Name       | Main Board | Sub-Board            |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC1/AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |

* Toolchain Version
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL751x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL322x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL323x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### Note

### Features

* **pm**
  * (TL322X) Added N22 stop functions. (merge_requests/@2034)
  * (TL321X) Optimized the compilation options for the calling interface in the PM sleep function.(merge_requests/@2162)(merge_requests/@2168)
  * (TL322X) Added voltage calib functions. (merge_requests/@2198)
* **DUT_Demo**
  * (TL721X/TL321X/TL751X)Add DUT_Demo and users can develop fixture test programs according to their own needs.(merge_requests/@2075)
* **EMI_BQB_Demo** 
  * (TL321X) Set the repair scheme for RX performance anomalies caused by crystal oscillators in EMI_BQB_DEMO to be enabled by default. (merge_requests/@2152)
* **lpc**
  * (B91/B92/TL751x/TL721x/TL321x/TL322x) For convenience, the lpc_gpio_vol_detect_init() interface has been added to initialize the LPC GPIO voltage detection functionality.(merge_requests/@2153)
* **rf**
  * (TL322X)Added interfaces rf_set_rxpara, rf_ldot_ldo_rxtxlf_bypass_en, and rf_ldot_ldo_rxtxlf_bypass_dis to mitigate the degradation (dip) in RX performance caused by the crystal oscillator.(merge_requests/@2199)
  * (TL721X) Add comments in gpio.h, spi.h, and pwm.h explaining the impact of GPIO function multiplexing on RF performance.(merge_requests/@2204)
* **sd_adc**
  * (TL322x)Add calibration logic and default calibration values.(merge_requests/@2276)
* **sar_adc**
  * (TL322x)Add calibration logic and default calibration values.(merge_requests/@2291)
* **efuse**
  * (TL322x/TL323X)Add an interface to get the chip's IEEE address.(merge_requests/@2327)
* **rf**
  * (TL322x)Add the interface to get rf frequency offset calibration of the chip.(merge_requests/@2327)

### Bug Fixes

* **rf**
  * (TL321X) Fixed minor packet loss issue in BLE coded PHY S2/S8 RX.(merge_requests/@2081)
    * Detailed Description: During BLE coded PHY S2/S8 communication, when the TX energy is sufficiently high, a small packet loss issue (0.1%–0.2%) still occurs at the RX end.
    * After Fix：Modify RX-related configurations to achieve zero packet loss at the RX end when energy is sufficiently high.
    * Update Recommendation:  Evaluate if needed.
  * (TL322X) Fix energy overshoot at the end of data packets during RF TX transmission (merge_requests/@2199)
    * Detailed description: During RF TX transmission, due to the ramp down time being greater than the end time of the state machine, there may be energy overshoot at the end of the data packet, and the end time of the TX state machine needs to be appropriately delayed.
    * After Fix: There is no energy overshoot at the end of the data packet during RF TX transmission
    * Update Recommendation: Evaluate if needed.
  * (TL322X) Fixed the issue of occasional RF packet reception failure in HP mode. (merge_requests/@2253)
    * Detailed description: Fixed the issue where RF occasionally fails to receive packets when rf_modem_hp_path(1) is called after rf_mode_init().
    * After Fix: The RF packet reception function works normally, and the issue of failed packet reception has not been reproduced.
    * Update Recommendation: Mandatory update.
  * (TL751X) Fixed the configuration error in the rf_set_tx_rx_off interface. (merge_requests/@2280)
    * Detailed Description: In the rf_set_tx_rx_off interface, the continue mode of manual RX should be disabled; otherwise, it will affect the switching between different state machines.(e.g., switching from manual RX to SRX).
    * After Fix: After the fix, the switching between different RX state machines works normally.
    * Update Recommendation: Mandatory update.
* **adc** 
  * (TL322X)Fixed the issue where ADC did not report sampled data.(merge_requests/@2155)
    * Detailed Description：The ADC module is not functioning properly and is unable to collect any data.
    * After Fix：The ADC is able to collect data normally.
    * Update Recommendation：When using ADC, updates must be performed.
  * (TL721X)Fixed the issue of inaccurate values after ADC calibration, aligning them more closely with the actual voltage value.(merge_requests/@2216)
    * Detailed Description：After calibration, the data collected by the ADC module still shows a significant discrepancy from the actual voltage value.
    * After Fix：The ADC module can collect data that meets the expectations.
    * Update Recommendation：When using ADC, updates must be performed.
* **EMI_BQB_Demo** 
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x) Fixed the issue of RSSI reading fluctuation. (merge_requests/@2224)(merge_requests/@2263)
    * Detailed Description：When the EMI tool continuously reads the RSSI value, the RSSI value fluctuates significantly.
    * After Fix：The RSSI value can be read stably after the fix.
    * Update Recommendation：Must be updated when using the EMI tool and there is a requirement for RSSI testing.
* **pm**
  * (TL321X/TL322X) Fixed the issue of occasional chip resets caused by the prolonged PLL stabilization time. (merge_requests/@2236)
    * Detailed Description：Increased the PLL charge pump current to reduce PLL startup time; performed PLL LDO trimming to improve PLL startup success rate.
    * After Fix：The chip stability issue caused by excessively long PLL stabilization time has not recurred during two weeks of stability testing after the fix.
    * Update Recommendation：Mandatory update.

* **pm**
  * (TL751X) Fixed the issue of 100uA leakage during suspend sleep current test using PM demo (merge_requests/@2136)
    * Detailed description: During the sleep current test using PM demo, the sleep current leaked 100uA because the led and key pins    were not configured as pull-down.
    * Fix effect: The suspend sleep current is now normal.
    * Update suggestion: An update is necessary when testing sleep current using PM demo.

  * (TL721X) Fixed the issue where the return values of the pm_get_spd_ldo_voltage and pm_get_ret_ldo_voltage interfaces were incorrect. (merge_requests/@2244)
    * Detailed description: The return values of the pm_get_spd_ldo_voltage and pm_get_ret_ldo_voltage interfaces are incorrect. Instead of the correct voltage level values, they return abnormal values.
    * After Fix: Can now return normal voltage level values.
    * Update Recommendation: When using the pm_get_spd_ldo_voltage and pm_get_ret_ldo_voltage interfaces, an update is mandatory.

* **gpio**
  * (TL751X) Fixed the issue of incorrect SWS register configuration in the gpio_shutdown interface, which might cause SWS to be disconnected. (merge_requests/@2136)
    * Detailed description: When using the gpio_shutdown interface, the SWS register was not configured as a 1M pull-up but as a    pull-down instead.
    * Fix effect: The SWS is now correctly configured as a 1M pull-up.
    * Update recommendation: An update is mandatory when using gpio_shutdown.

* **spi**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x/TL751X/TL721X/TL321x/TL322X)Fix potential abnormal timeout issue in the spi_master_write_read_full_duplex interface(merge_requests/@2258)
    * Detailed description:When the length parameter exceeds the chunk_size, data transmission is divided into packets. Between each packet, the FIFO is incorrectly cleared. If the FIFO is empty, the while loop in spi_rxfifo_is_empty continues indefinitely, triggering a timeout.
    * Impact Scope：Using this interface may trigger a timeout.
    * Update Recommendation:Mandatory update
  * (TL322X)Fixed an issue where SPI modules behaved abnormally after waking from suspend when SPI was combined with suspend.(merge_requests/@2292)
    * Detailed description:
    * After Fix: When the SPI source is set to PLL, the SPI frequency divider loses lock upon wake-up from suspend, causing SPI functionality to become abnormal.
    * Update Recommendation:Mandatory update
    
* **clock** 
  * (TL751X) Fixed the issue where the PLL1 clock had a probabilistic lock loss. (merge_requests/@2278)
    * Detailed description: Update the configuration of the sys_pll_audio_clk structure. Compared to the original configuration, it will add power consumption at the level of hundreds of microamperes (measured approximately 200-300 microamperes).
    * Impact Scope: There is no issue with the pll1 clock.
    * Update recommendation: Mandatory update.
    

* **RF_Demo**
  * (TL751X) Fixed the incorrect configuration of settle delay in manual RX mode. (merge_requests/@2280)
    * Detailed Description: In manual RX mode, the incorrect macro definition distinguishing chip variants led to the wrong configuration of RX settle delay.
    * After Fix： After the fix, the RX settle delay configuration works correctly.
    * Update Recommendation: Recommended update when using the manual RX function of RF Demo.

* **rz** 
  * (TL322X)Fixed the issue where the corresponding interface configurations for rz_set_polarity, rz_set_msb_lsb_mode, rz_set_big_little_endian_mode, rz_set_data_align_mode, rz_set_global_data_mode, rz_set_tx_data_mode, rz_jitter_range_config, and rz_set_fifo_lvl were incorrect.(merge_requests/@2272)
    * Detailed description: The configurations for the above interface registers were incorrect, causing functional abnormalities.
    * Impact Scope: Configurations are now correct, and functionality is normal.
    * Update recommendation: Mandatory update.

### Refactoring

* **rf**
  * (TL322X)Adapt to A0 and A1 RF RSSI related configurations to ensure accurate RSSI value acquisition.(merge_requests/@2241)

### BREAKING CHANGES

* **pm**
  * (TL322X) remove the ZB switch from the N22 initialization, as the switches of N22 and ZB are not the same. If the RF function is to be used, turn on the ZB switch. It is necessary to pay attention to the time point of N22 core RF initialization. The D25 core should be turned on in advance. (merge_requests/@2034)
* **gpio**
  * (TL721X)GPIO PD5 can only be used for output functionality or output-specific pin multiplexing. When using the ADC, it must be configured as an output function.(merge_requests/@2216)
* **sd adc**
  * (TL322X)Due to the unavailability of the 2-channel sampling mode, some parameters in sd_adc_gpio_sample_init()/sd_adc_gpio_pin_init()/sd_adc_set_diff_input() have been removed, along with the sd_adc_gpio_pin_cfg_t structure.(merge_requests/@2123)
* **sys**
  * (TL322X)Delete the definition of D25F clock > 96M, if you need D25F clock > 96M, please contact Telink FAE support.(merge_requests/@1956)(merge_requests/@2229)

### Performance Improvements

* **pm**
  * (TL322X) The power consumption is optimized through measures such as reducing the number of times the read-write simulation registers are accessed. (merge_requests/@2209)(merge_requests/@2295)
* **rf**
  * (TL322X) Improve the TX sideband performance by increasing the TX ramp-up time for all RF modes and extending the 2M PHY preamble length by 1 byte.(merge_requests/@2199)(merge_requests/@2213)(merge_requests/@2226)

## V3.9.0(ER)

### 版本

* SDK 版本: tl_platform_sdk V3.9.0
* 芯片版本
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2/A3),TL321X(A1/A2/A3),TL322X(A1),TL323X(A0)
* 硬件评估板版本
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20
  * TL721X: C1T315A20 在C1T315A20_V1_5及之前版本中，KEY1所使用的PD4引脚无法作为任何功能使用。
  * TL321X: C1T335A20
  * TL322X: C1T371A20
  * TL323X: C1T388A20
* 硬件AIOT_DK1版本
  * C1TXA104
* Demo平台要求

  | 示例名称        | 主板       | 子板                 |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |

* 工具链版本
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL751x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL322x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL323x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )

<hr style="border-bottom:2.5px solid rgba(36, 190, 62, 1)">

### Note

### Features

* **pm**
  * (TL322X) 添加了N22 stop的函数接口。 (merge_requests/@2034)
  * (TL321X)优化了pm睡眠函数中调用接口的编译选项。(merge_requests/@2162)(merge_requests/@2168)
  * (TL322X) 添加了电压校准功能。(merge_requests/@2198)
* **DUT_Demo**
  * (TL721X/TL321X/TL751X)新增DUT_Demo并且用户可根据自身需要开发夹具测试程序。(merge_requests/@2075)
* **EMI_BQB_Demo** 
  * (TL321X) 将EMI_BQB_Demo 中由晶振引起rx性能异常的修复方案设置为默认打开。 (merge_requests/@2152)
* **rf**
  * (TL322X)添加rf_set_rxpara,rf_ldot_ldo_rxtxlf_bypass_en ,rf_ldot_ldo_rxtxlf_bypass_dis接口,优化晶振造成的rx 坑点性能下降问题。(merge_requests/@2199)
  * (TL721X) 在gpio.h,spi.h,pwm.h添加GPIO功能复用对RF性能造成影响的注释说明。(merge_requests/@2204)
* **lpc**
  * (B91/B92/TL751x/TL721x/TL321x/TL322x) 为了使用方便，添加lpc_gpio_vol_detect_init()接口，用于初始化LPC GPIO电压检测功能。(merge_requests/@2153)
* **sd_adc**
  * (TL322x)添加校准逻辑和默认校准值。(merge_requests/@2276)
* **sar_adc**
  * (TL322x)添加校准逻辑和默认校准值。(merge_requests/@2291)
* **efuse**
  * (TL322x)添加获取芯片ieee地址的接口。(merge_requests/@2327)
* **rf**
  * (TL322x)添加获取芯片rf频偏校准接口。(merge_requests/@2327)
* **Jtag**
  * (TL751X)添加jtag配置接口jtag_sdp_set_pin()，两线和四线使能接口jtag_set_pin_en()和sdp_set_pin_en()。(merge_requests/@2577)

### Bug Fixes

* **rf**
  * (TL321X)修复BLE coded PHY S2/S8 RX少量丢包问题。(merge_requests/@2081)
    * 详细描述：BLE coded PHY S2/S8 通信时当TX能量足够大时，RX端仍存在少量丢包的问题（0.1%~0.2%）。
    * 修复效果：修改RX相关配置，当能量足够大时rx端丢包率为0。
    * 更新建议：客户自行评估
  * (TL322X)修复RF TX传输期间数据包末尾的能量过冲现象。(merge_requests/@2199)
    * 详细描述：RF TX 传输期间由于ramp down时间大于状态机结束的时间，会导致数据包末尾有能量过冲现象，需要将tx 状态机结束时间适当延后。
    * 修复效果：RF TX 传输期间数据包末尾的能量无过冲现象。
    * 更新建议：客户自行评估
  * (TL322X)修复hp模式下概率性出现rf收不到包的问题。(merge_requests/@2253)
    * 详细描述：在rf_mode_init()后调用rf_modem_hp_path(1);概率性出现rf收不到包的问题。
    * 修复效果：RF收包功能正常，未复现到收不到包的问题。
    * 更新建议：必须更新
  * (TL751X) 修复了rf_set_tx_rx_off 接口配置错误问题。(merge_requests/@2280)
    * 详细描述：rf_set_tx_rx_off 接口中应该将manual RX 的continue mode 使能关闭，否则会影响不同状态机切换。(e.g. manual rx 切换到SRX).
    * 修复效果：修复后RX 不同状态机切换正常。
    * 更新建议：必须更新
    
* **adc** 
  * (TL322X)修复了adc无采样数据上报的问题。(merge_requests/@2155)
    * 详细描述：ADC模块无法正常工作，未能采集到任何数据。
    * 修复效果：adc可以正常采集数据。
    * 更新建议：使用adc时必须更新
  * (TL721X)修复了ADC校准后值不准确的问题，使其与实际电压值更加一致 (merge_requests/@2216)
    * 详细描述：ADC模块采集的数据在校准后，与实际电压值之间仍存在较大的差异。
    * 修复效果：adc采集数据符合预期。
    * 更新建议：使用adc时必须更新

* **EMI_BQB_Demo** 
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x) 修复了RSSI读取值跳变的问题。(merge_requests/@2224)(merge_requests/@2263)
  * 详细描述：EMI 工具持续读取RSSI值时，RSSI值跳变较大。
  * 修复效果：修复后可以稳定读取RSSI值。
  * 更新建议：使用EMI工具，有RSSI测试需求时必须更新。
  
* **pm** 
  * (TL721X)修复了 pm_get_spd_ldo_voltage和pm_get_ret_ldo_voltage接口返回值错误的问题。(merge_requests/@2244)
    * 详细描述：pm_get_spd_ldo_voltage和pm_get_ret_ldo_voltage接口返回值错误，不是正确的电压档位值，而是一个异常值。
    * 修复效果：可以返回正常的电压档位值。
    * 更新建议：使用pm_get_spd_ldo_voltage和pm_get_ret_ldo_voltage接口时必须更新。
  * (TL321X/TL322X)修复了个别芯片偶尔出现因为PLL稳定时间过长导致复位的问题。(merge_requests/@2236)
    * 详细描述：增加pll的chargepump电流，减小pll启动时间；pll ldo trim，增加pll启动机会。
    * 修复效果：因为PLL稳定时间过长导致复位问题的芯片稳定性测试两周没再复现问题。
    * 更新建议：必须更新
  * (TL751X)修复了使用PM demo测试suspend睡眠电流时，漏电100uA的问题。(merge_requests/@2136)
    * 详细描述：使用PM demo测试睡眠电流时，因为没有把led和key引脚配置下拉，导致睡眠电流漏电100uA。
    * 修复效果：suspend睡眠电流正常。
    * 更新建议：使用PM demo测试睡眠电流时必须更新。

* **gpio**
  * (TL751X) 修复了gpio_shutdown接口SWS寄存器配置错误，可能会导致SWS不通的问题。 (merge_requests/@2136)
    * 详细描述：使用gpio_shutdown接口时SWS寄存器没有配置成1M上拉，而是配置成了下拉。
    * 修复效果：SWS正常配置成1M上拉。
    * 更新建议：使用gpio_shutdown时必须更新。

* **spi**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x/TL751X/TL721X/TL321x/TL322X)修复spi_master_write_read_full_duplex接口可能异常超时问题（merge_requests/@2258）
    * 详细描述：length长度参数大于chunk_size时，会分包收发，每包之间会误清fifo，fifo为空时一直while在spi_rxfifo_is_empty从而触发超时。
    * 修复效果：使用该接口都可能触发超时。
    * 更新建议：必须更新
  * (TL322X)修复了spi结合suspend使用，唤醒后spi模块功能异常的问题。（merge_requests/@2292）
    * 详细描述：当spi源被设置为PLL时，suspend唤醒后，spi的分频器失锁，导致spi功能异常。
    * 修复效果：spi从suspend唤醒后功能正常。
    * 更新建议：必须更新
    
* **clock** 
  * (TL751X)修复了pll1 clock存在概率性失锁的问题。(merge_requests/@2278)  
    * 详细描述：更新sys_pll_audio_clk结构体配置，比原本的配置会添加百ua级别的功耗（实测大约200-300ua）。
    * 修复效果：pll1 clock没有问题。
    * 更新建议：必须更新。

* **RF_Demo** 
  * (TL751X) 修复了manual rx模式下settle delay 配置错误问题。(merge_requests/@2280)
    * 详细描述：manual rx模式下，由于芯片区分的宏定义错误导致 RX settle delay 配置错误。
    * 修复效果：修复后RX settle delay 配置正常。
    * 更新建议：使用RF DEMO manual RX 时建议更新

* **rz** 
  * (TL322X)修复了rz_set_polarity/rz_set_msb_lsb_mode/rz_set_big_little_endian_mode/rz_set_data_align_mode/rz_set_global_data_mode/rz_set_tx_data_mode/rz_jitter_range_config/rz_set_fifo_lvl对应接口配置错误的问题。(merge_requests/@2272)
    * 详细描述：以上的接口寄存器配置错误，导致功能异常。
    * 修复效果：修复后配置正确，功能正常。
    * 更新建议：必须更新。

### Refactoring

* **rf**
  * (TL322X)适配A0 A1的RF rssi 相关配置，保证rssi 值获取准确。(merge_requests/@2241)

### BREAKING CHANGES

* **pm**
  * (TL322X)把ZB开关从N22初始化中删除，因为N22和ZB的开关不是同一个.如果需要使用RF功能，打开ZB开关，需要注意N22核RF初始化的时间点，在D25核提前打开。(merge_requests/@2034)
* **gpio**
  * (TL721X)GPIO PD5 只能用作输出功能或输出特性的管脚复用功能，在使用 ADC 时，必须将其设置为输出功能。(merge_requests/@2216)

* **sd adc**
  * (TL322X)由于2通道采样模式不可用，sd_adc_gpio_sample_init()/sd_adc_gpio_pin_init()/sd_adc_set_diff_input()的部分参数,删除了结构体sd_adc_gpio_pin_cfg_t。(merge_requests/@2123)
* **sys**
  * (TL322X)删除D25F clock > 96M的定义，如果需要D25F clock > 96M,请联系Telink FAE支持。(merge_requests/@1956)(merge_requests/@2229)

### Performance Improvements

* **pm**
  * (TL322X) 通过减少读写模拟寄存器的次数等方案优化功耗。 (merge_requests/@2209)(merge_requests/@2295)
* **rf**
  * (TL322X) 通过增加所有RF模式的TX ramp 时间，并增加1byte 2M PHY preamble length来提高TX边带性能。(merge_requests/@2199)(merge_requests/@2213)(merge_requests/@2226)

## 3.8.0

### Version

* SDK Version: tl_platform_sdk V3.8.0
* Chip Version
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2/A3),TL321X(A1/A2/A3),TL322X(A0)
* Hardware EVK Version
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20
  * TL721X: C1T315A20 In the C1T315A20_V1_5 and earlier versions, the PD4 pin used for KEY1 is not available for any functional use.
  * TL321X: C1T335A20
  * TL322X: C1T371A20
* Hardware AIOT_DK1 Version
  * C1TXA104
* Demo Platform Requirements
 
  | Demo Name       | Main Board | Sub-Board            |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC1/AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |

* Toolchain Version
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL751x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL322x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### Note
* **gpio**
  * (TL721X) In the design of TL7218X_C1T315A20_V1_5, the PD4 pin originally used for KEY1 is not supported for I/O functionality. Therefore, it has been replaced with the PB7 pin to ensure proper operation.(merge_requests/@2010)

### Features

* **lin**
  * (tl322x)Add LIN driver and demo.(merge_requests/@1856)
* **adc**
  * (TL751X) Added anti-aging logic. (merge_requests/@1883)
  * (TL751X) Added the adc_set_gpio_calib_vref and adc_set_vbat_calib_vref APIs for ADC calibration.(merge_requests/@1883)
* **pm**
  * (B91/B92/TL321X/TL721X/tl322x/TL751X) The pm_sw_reboot_reason_e enumeration has added the PLL_DONE parameter, and the drv_api_error_code_e enumeration has removed the DRV_API_ERROR_TIMEOUT_PLL_DONE parameter.(merge_requests/@1925)
  * (B91/B92/TL321X/TL721X/tl322x/TL751X)Modify the timeout_handler-related interfaces to use the O2 optimization option.(merge_requests/@1925)
  * (TL322X) Added drivers and functions for USB0, enabling the MCU to enter suspend sleep mode and be awakened by USB. (merge_requests/@1951)

* **rf**
  * (TL751X) Added the rf_get_state() interface.(merge_requests/@1828)
  * (TL751X) Added the rf_reset_baseband() interface.(merge_requests/@1828)
  * (TL751X)  Added rf_decode_pkt_rssi() interface for converting RSSI values of HD information in data packets.(merge_requests/@1828)
  * (TL751X) Added rf_get_max_rssi() interface for obtaining max RSSI (merged requests/@ 1828)
  * (B91/B92/TL721X/TL321X/TL322X/TL751X) Added rf_get_real_time_rssi interface for obtaining real_time RSSI values(merge_requests/@1828)
  * (TL751X)Add RF frequency offset calibration value address FLASH_CAP_VALUE_ADDR_8M for 8M Flash(merge_requests/@1828)
  * (TL322x)New energy levels between 5dbm~6.4dbm in Vant mode, when using these levels set to RF_VANT_HIGH_POWER mode via interface rf_set_vant_power_trim_level, and then to RF_VANT_NORMAL_POWER at the end of tx.(merge_requests/@1875)
  * (TL321x)Added interfaces rf_set_rxpara, rf_ldot_ldo_rxtxlf_bypass_en, and rf_ldot_ldo_rxtxlf_bypass_dis to mitigate the degradation (dip) in RX performance caused by the crystal oscillator.(merge_requests/@1870)
* **sys**
  * (TL751x) In the calibration_func() function, the flash_calib_ldo_dcdc_voltage() interface is called to calibrate the voltages of AVDD, DVDD, 1.8VIO, and 3.3VIO. (merge_requests/@1874)
* **flash**
  * (B91/B92/TL721X/TL321X/TL322X/TL751X) The flash_page_program()/flash_quad_page_program() interfaces previously only supported buffers pointing to RAM space. The current version also supports buffers pointing to flash space. (merge_requests/@1943)

### Bug Fixes

* **pm**
  * (TL751X) Fixed an issue where abnormal interrupts might occur during  low-power usage. (merge_requests/@1927)(merge_requests/@1963)
    * Detailed Description: When calling sleep functions, after disabling XIP,  interfaces like float-to-unsigned long long conversion for flash  operations would cause fetch exceptions under certain coding patterns,  triggering abnormal interrupts.
    * Update Recommendation: Evaluate Need.
  * (TL751X) Fixed packet transmission failure after suspend wakeup. (merge_requests/@1876)
    * Detailed Description: When RF remains powered during suspend sleep,  partial power retention configurations were missing, causing register  loss and post-wakeup packet transmission failures. For RF power-off  cases, reinitialization mitigates this issue.
    * After Fix: During the suspend sleep period, all RF power is maintained, but the sleep current increases. For example, in DCDC mode, it increases from over 100 uA to approximately 1 mA.
    * Update Recommendation: Mandatory update if RF stays powered during suspend sleep.
* **clock**
  * (TL322X) Fixed low-probability failure to detect PLL stable flag during power-up. (merge_requests/@1872)
    * Detailed Description: Rare cases might miss PLL stable flag detection after power-up, potentially causing chip malfunction.
    * After Fix: Optimized PLL configuration ensures stable flag detection.
    * Update Recommendation: Mandatory update.
  * (TL751X) Fixed low-probability PLL stable flag detection failure caused by 24M RC. (merge_requests/@1931)(merge_requests/@1944)
    * Detailed Description: 24M RC interference in PLL stability detection  module could occasionally miss the stable flag, triggering  single/multiple resets.
    * After Fix: Disables 24M RC during PLL stability detection to ensure reliable flag monitoring.
    * Update Recommendation: Mandatory update.
* **emi**
  * (B91/B92/TL721X/TL321X/TL322X/TL751X) Fixed the maximum packet length issue in the rf_emi_tx_burst_loop.(merge_requests/@1868)
    * Detailed Description: In the EMI Demo, defining the variable `rf_data_len` as `unsigned char rf_data_len = emi_config_param.emi_tx_payload_len + 2` prevents the payload from supporting lengths of 254 and 255 bytes.
    * After Fix：In the EMI Demo, the variable `rf_data_len` is defined as an `unsigned int` type, with the payload supporting a maximum length of 255.
    * Update Recommendation: Evaluate if needed.
* **rf**
  * (TL321X)Fixed the issue where RX Sensitivity occasionally decreased. (merge_requests/@1870)
    * Detailed Description:  Resolved RX performance degradation caused by probabilistic inaccuracies in certain parameter estimates.
    * After Fix：Modified the valuation algorithm implementation, and the RF performance returned to normal after the modification.
    * Update Recommendation: Mandatory update.
  * (TL322X)Resolved abnormal interrupt issue when N22 core enters RF Fast Settle mode. (merge_requests/@1893)
    * Detailed Description:
      * The Fast Settle feature utilizes floating-point operations.
      * The N22 does not support floating-point operations and does not include a floating-point algorithm library. When the N22 attempts floating-point operations, it will trigger an exception interrupt.
    * After Fix：The N22 core can utilize the fast settle feature without employing algorithms involving floating-point operations.
    * Impact Scope: When using the RF fast settle function, the N22 core enters an abnormal interrupt state.
    * Update Recommendation: To use the RF Fast Settle feature, an update is Mandatory.
  * (TL322X) Fixed issue where RF offset calibration (rf_update_internal_cap) was not taking effect.(merge_requests/@1893)
    * Detailed Description:
      * The rf_update_internal_cap function adjusts the value of the crystal oscillator matching capacitor within the chip to calibrate frequency deviation.
      * Due to an internal register address error within the function address, the capacitance value adjustment within the chip fails to take effect.
      * After Fix: After fixing the internal register positions within the function, the frequency offset adjustment using. rf_update_internal_cap now functions correctly.
    * Impact Scope:When using the internal capacitor in the TL322x, the rf_update_internal_cap function does not calibrate the frequency offset.
    * Update Recommendation: When using internal capacitance calibration, an update is Mandatory.
  * (TL321X) Fixed communication failure caused by RF probability-based frequency lock issues.(merge_requests/@1991)
    * Detailed Description:Due to the LDO trim voltage previously being at a critical threshold, the RF frequency occasionally failed to lock to the intended target frequency.
    * After Fix：After adjusting the LDO trim voltage, frequency locking is normal and RF TX/RX functions are operating correctly.
    * Update Recommendation: Mandatory update.
  * (TL721X) Fixed minor packet loss issue in BLE coded PHY S2/S8 RX.(merge_requests/@1998)
    * Detailed Description: During BLE coded PHY S2/S8 communication, when the TX energy is sufficiently high, a small packet loss issue (0.1%–0.2%) still occurs at the RX end.
    * After Fix：Modify RX-related configurations to achieve zero packet loss at the RX end when energy is sufficiently high.
    * Update Recommendation:  Evaluate if needed.
  * (TL321X) Fixed the issue where different parameter configurations in rf_rx_performance_mode caused inaccurate RSSI detection.(merge_requests/@1999)
    * Detailed Description:Configurations under different parameters of rf_rx_performance_mode affect RSSI detection.
    * Impact Scope:  After modification, RSSI calculations are accurate under  sall parameters of rf_rx_performance_mode.
    * Update Recommendation:  Evaluate if needed.
  * (TL321X) Fixed the issue where the RF module occasionally lacks a clock signal, causing TX/RX abnormalities.(merge_requests/@1948)
    * Detailed Description:Due to incorrect power-up sequence, the RF module may experience a lack of clock input, resulting in the inability to transmit and receive packets normally.
    * After Fix：After modifying the power-up sequence, the RF module clock is functioning normally, and transmit/receive operations are working properly.
    * Update Recommendation: Mandatory update.
  * (TL322X)Fixed inaccurate RSSI detection in RF 1M PHY mode Fixing the RF 1M PHY Mode RSSI Detection Inaccuracy Issue.(merge_requests/@1928)
    * Detailed Description: Due to configuration errors related to RSSI calculation in the 1M PHY, RSSI calculations are inaccurate. This affects all RF modes operating at 1M rates.
    * After Fix：The modified RF1M PHY now calculates RSSI accurately.
    * Update Recommendation:  Evaluate if needed.
* **audio**
  * (TL751x) Fix the abnormal sampling rate issue of codec0 DAC. (merge_requests/@1934)
    * Detailed Description：Due to an incorrect configuration of the audio_codec0_set_output_filter_mode interface, the DAC sampling rate becomes abnormal after using this interface.
    * Update Recommendation：Mandatory update.If codec0 DAC is used, an update is mandatory.
* **interrupt**
  * (B91) Fix the issue where interrupt nesting does not take effect when using the GCC 7 compiler. (merge_requests/@1973)
    * Detailed Description：The values of the g_plic_preempt_en and g_clic_preempt_en variables become abnormal after being force-casted in assembly code. This leads to incorrect values configured into the interrupt registers, which in turn causes the interrupt nesting to not take effect.
    * Impact Scope： When using the GCC 7 compiler and interrupt nesting is enabled, the nesting function does not work; if interrupt nesting is not enabled, the interrupt function operates normally.
    * Update Recommendation：Mandatory update.
* **USB_Demo**
  * (B91/B92/TL721X/TL321X/TL751X) Fix compilation error issues in USB_MIC demo and USB_SPK demo. (merge_requests/@1892)
    * Detailed Description：The compilation errors of USB_MIC demo and USB_SPK demo are caused by the duplicate definition error of the usb_alt_intf variable.
    * Impact Scope：USB_MIC demo and USB_SPK demo fail to compile; the underlying driver is not involved.
    * Update Recommendation：Evaluate if needed.Only affects the demo layer, does not involve the underlying driver.
* **adc**
  * (TL721X) Fixed issue where power cycling the ADC module caused inaccurate ADC sampling values. (merge_requests/@2002)
    * Detailed Description: Power cycling the ADC module causes the ref voltage to drop slightly, leading to progressively inaccurate sampling.
    * Update Recommendation: Mandatory update.
  
### Refactoring

* **pm**
  * Adjust the code framework for the PM demo, Removed redundant code and modified the macro format.(merge_requests/@1919)
  * (TL321X/TL322X/TL721X/TL751X)Add comments on some gpio pins that cannot be used as a pm wake source.(merge_requests/@1913)
  * (TL721X)Add comment explanation: When powering the GPIO with 1.8V and configured in pull-up mode, the sleep current will increase by approximately a dozen uA.(merge_requests/@2006)
* **rf**
  * (TL751X) Update the rf_get_rssi() interface to be named rf_get_latched_rssi(), and update the internal RSSI acquisition method to adjust the RSSI configuration parameters. (merge_requests/@1828)
  * (B91/B92/TL721X/TL321X/TL322X/TL751X)Update the rf_get_rssi() interface to be named rf_get_latched_rssi(), and use macro definitions to be compatible with old version naming (merge_requests/@1828)
  * (TL721X) Updated TX POWER levels, related enums: rf_power_level_e/rf_power_level_index_e. (merge_requests/@1866)(merge_requests/@1922)
  * (TL721X) Optimized TX modulation characteristics, related interfaces: rf_mode_init/rf_ldo_pll_compensation/rf_tx_fast_settle_en/rf_tx_fast_settle_dis/rf_rx_fast_settle_en/rf_rx_fast_settle_dis/rf_get_ldo_trim_val/rf_set_ldo_trim_val. Improved RX performance, related interfaces: rf_ldot_ldo_rxtxlf_bypass_en/rf_ldot_ldo_rxtxlf_bypass_dis. (merge_requests/@1866)
  * (TL322X) Add rf_turn_off_internal_cap interface.(merge_requests/@1893)
  * (B91/B92/TL721X/TL321X)Optimize the criteria for determining fast settle in rf_ldot_ldo_rxtxlf_bypassing to prevent exceptions when calling this interface in fast settle mode(merge_requests/@1893)
* **adc**
  * (TL721x)The A3 revision addresses certain aging issues, and when using the A3 chip, there is no need to enable the A2 aging protection logic.(merge_requests/@2002)
* **start**
  * (TL751X/TL322X) Fixed an issue where compiler optimizations caused trap_entry weak definitions to remain undefined when switching to external tools. (merge_requests/@1912)
* **IR_LEARN_Demo**
  * (TL321X/TL721X/TL322X)To distinguish the handling of `pwm_set_irq_mask` for different chips using macro definitions.(merge_requests/@1964)
* **EMI_BQB_Demo**
  * (B91/B92/TL721X/TL321X/TL751X)Adapted to swire through usb function.(merge_requests/@1906)
  * (TL751X)Modify platform_init parameter to adapt to DCDC power supply mode.(merge_requests/@1906)
* **aiot_dk1**
  * (TL721x/TL321x)The default screen resolution of st7789 has been adjusted from 240x240 to 320x240.(merge_requests/@2000)
* **SPI_Demo**
  * (TL721x/TL321x/TL751x)Fixed compilation error issues and updated code comments for the 3-line mode.(merge_requests/@2000)

### BREAKING CHANGES

* **pm**
  * (TL751x)Remove the 400mA and 600mA gears in the DCDC power supply mode.(merge_requests/@1876)
* **sys**
  * (TL321X)Currently, cclk only supports up to 48MHz. When CCLK > 48MHz is required, to enhance high-frequency robustness, flash power-down protection must be added. Refer to the limitations in clock.h. After confirming no impact on your application, please contact Telink FAE support. (merge_requests/@1873)
* **gpio**
  * (TL721X)All functionality of the PD4 pin has been removed and is not accessible to users. The datasheet has been updated accordingly. (merge_requests/@2002)
  * (TL751X)All functionality of the PANA0/1 pin has been removed and is not accessible to users. The datasheet has been updated accordingly.
* **clock**
  * (TL322x)Removed 180MHz and 156MHz PLL frequencies.(merge_requests/@1872)

### Performance Improvements

* **rf** 
  * (TL322X)Optimized BLE S2 S8 per floor performance(merge_requests/@1859)
  * (TL322X)Optimizing the problem of inaccurate detection of small energy points in BLE1M RSSI(merge_requests/@1928)
  * (TL322X) All RF mode initialization interfaces (e.g., RF_set_ble_1M_NO_PN_mode) have been enhanced with the RF Rx DCOC software calibration solution.(merge_requests/@1859)
     * Impact Scope: (TL322X)  The execution time for all RF module interfaces related to RF mode initialization (such as RF_set_ble_1M_NO_PN_mode, RF_set_ble_2M_NO_PN_mode, RF_set_ble_1M_mode, etc.) on the TL322X will be longer.

* **pm**
  * (TL322X) Optimize power consumption. Configure the 24M rc to be turned off when not in use.(merge_requests/@1984)(merge_requests/@1990)(merge_requests/@2001)

## 3.8.0

### 版本

* SDK 版本: tl_platform_sdk V3.8.0
* 芯片版本
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2/A3),TL321X(A1/A2/A3),TL322X(A0)
* 硬件评估板版本
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20
  * TL721X: C1T315A20 在C1T315A20_V1_5及之前版本中，KEY1所使用的PD4引脚无法作为任何功能使用。
  * TL321X: C1T335A20
  * TL322X: C1T371A20
* 硬件AIOT_DK1版本
  * C1TXA104
* Demo平台要求

  | 示例名称        | 主板       | 子板                 |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |

* 工具链版本
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL751x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL322x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE:[Telink IoT Studio](https://www.telink-semi.com/development-tools) )

<hr style="border-bottom:2.5px solid rgba(36, 190, 62, 1)">

### Note
* **gpio**
  * (TL721X) 在TL7218X_C1T315A20_V1_5及之前版本的硬件设计中，由于KEY1所使用的PD4引脚不支持I/O功能，经过调整，已将其替换为功能完善的PB7(merge_requests/@2010)

### Features

* **lin**
  * (tl322x)增加LIN驱动和demo。(merge_requests/@1856)
* **adc**
  * (TL751X) 新增防老化逻辑。（merge_requests/@1883）
  * (TL751X) 新增 adc_set_gpio_calib_vref 和 adc_set_vbat_calib_vref 两个API，用于 ADC 校准。(merge_requests/@1883)
* **pm**
  * (B91/B92/TL321X/TL721X/tl322x/TL751X) pm_sw_reboot_reason_e枚举新增PLL_DONE参数，drv_api_error_code_e枚举删除DRV_API_ERROR_TIMEOUT_PLL_DONE参数。(merge_requests/@1925)
  * (B91/B92/TL321X/TL721X/tl322x/TL751X) drv_timeout_handler 相关的接口使用 O2 优化选项。(merge_requests/@1925)
  * (TL322X) 添加了USB0的相关驱动和函数，可以让MCU进入suspend睡眠，以及USB唤醒。(merge_requests/@1951)
* **rf**
  * (TL751X)新增rf_get_state()接口。(merge_requests/@1828)
  * (TL751X)新增rf_reset_baseband()接口。(merge_requests/@1828)
  * (TL751X)新增rf_decode_pkt_rssi()接口,用于转换数据包中HD信息的RSSI值。(merge_requests/@1828)
  * (TL751X)新增rf_get_max_rssi()接口,用于获取max RSSI。(merge_requests/@1828)
  * (B91/B92/TL721X/TL321X/TL322X/TL751X)添加rf_get_real_time_rssi接口用于获取实时的RSSI 数据。(merge_requests/@1828)
  * (TL751X)为8M Flash添加RF频偏校准值地址FLASH_CAP_VALUE_ADDR_8M。(merge_requests/@1828)
  * (TL322x)新增Vant模式下5dbm~6.4dbm之间的能量档位，使用这些档位时通过接口rf_set_vant_power_trim_level设置为RF_VANT_HIGH_POWER模式，tx结束再设置为RF_VANT_NORMAL_POWER。(merge_requests/@1875)
  * (TL321x)添加rf_set_rxpara,rf_ldot_ldo_rxtxlf_bypass_en ,rf_ldot_ldo_rxtxlf_bypass_dis接口,优化晶振造成的rx 坑点性能下降问题。(merge_requests/@1870)
* **sys**
  * (TL751x)在calibration_func()中调用flash_calib_ldo_dcdc_voltage()接口校准AVDD/DVDD/1.8VIO/3.3VIO的电压。(merge_requests/@1874)
* **flash**
  * (B91/B92/TL721X/TL321X/TL322X/TL751X)新增 flash_page_program()/flash_quad_page_program()接口之前只支持传入的buff指向ram空间，目前的版本也可以支持指向flash空间。(merge_requests/@1943)


### Bug Fixes

* **pm**
  * (tl751x)修复使用低功耗时可能会进入异常中断的问题。(merge_requests/@1927)(merge_requests/@1963)
    * 详细描述：在调用睡眠函数时，关闭xip后，调用了float强转为unsigned long long接口等flash函数，在某些代码写法下每次都发生取值异常，进入异常中断。
    * 更新建议：自行评估决定是否更新。
  * (tl751x)修复suspend唤醒后不能正常发包的问题。(merge_requests/@1876)
    * 详细描述：在选择suspend睡眠期间RF不断电时，有一部分电没有配置保持，导致寄存器丢失，从而导致唤醒后不能正常发包。另外，在选择suspend睡眠期间RF断电时，因会重新初始化，所以寄存器丢失也不受影响。
    * 修复效果：配置suspend睡眠期间RF所有电都保持，但是睡眠电流会增加，比如DCDC模式下从100多uA，增加到1mA左右。
    * 更新建议：选择suspend睡眠期间RF不断电时，必须更新。
* **clock**
  * (TL322X)修复上电时PLL配置引发的低概率检测不到PLL稳定标志位的问题.(merge_requests/@1872)
    * 详细描述：在上电后，低概率检测不到PLL稳定标志位，这个问题可能会引发芯片不能正常运行。
    * 修复效果：优化PLL配置，确保PLL稳定标志位可以稳定的检测到。
    * 更新建议：必须更新。
  * (TL751X) 修复了24M RC影响的低概率检测不到PLL稳定标志位的问题.(merge_requests/@1931)(merge_requests/@1944)
    * 详细描述：24M RC影响PLL稳定检测模块，导致在PLL稳定时，发生低概率检测不到PLL稳定标志位的问题，可能会引发一次或多次复位。
    * 修复效果：PLL稳定检测过程中关闭24M RC，确保PLL稳定标志位可以稳定的检测到。
    * 更新建议：必须更新。
* **emi** 
  * (B91/B92/TL721X/TL321X/TL322X/TL751X)修复rf_emi_tx_burst_loop发包最大长度问题。(merge_requests/@1868)
    * 详细描述：EMI Demo中将变量rf_data_len定义为 unsigned char rf_data_len = emi_config_param.emi_tx_payload_len + 2导致payload无法支持254和255byte长度。
    * 修复效果：EMI Demo中将变量rf_data_len定义为 unsigned int类型payload最长可以支持到255
    * 更新建议：客户自行评估
* **rf**
  * (TL321x) 修复RX Sensitivity概率性下降问题。 (merge_requests/@1870)
    * 详细描述：修复RX部分参数估计值概率性不准确导致RX性能下降
    * 修复效果：修改估值算法方案，修改后RF性能恢复正常
    * 更新建议：必须更新
  * (TL322X)修复N22核使用RF Fast settle功能时进入异常中断问题。 (merge_requests/@1893)
    * 详细描述：
      * Fast settle功能中会用到浮点运算
      * N22不支持浮点运算且未包含浮点算法库，当N22使用浮点运算时会进入异常中断
    * 修复效果：不使用带有浮点运算的算法，N22核能够正常使用fast settle功能
    * 影响范围：N22核使用RF fast settle功能时会进入异常中断
    * 更新建议：使用到RF Fast settle功能，必须更新
  * (TL322X)修复频偏校准（rf_update_internal_cap）不生效问题 (merge_requests/@1893)
    * 详细描述：
      * rf_update_internal_cap函数用于调整芯片内晶振匹配电容值以校准频偏
      * 由于函数地址内部一个寄存器地址错误导致芯片内部电容值调整不生效
    * 修复效果：修复函数内部寄存器位置后使用rf_update_internal_cap调整频偏功能正常
    * 影响范围：TL322x使用内部电容时，使用rf_update_internal_cap校准频偏不生效
    * 更新建议：使用内部电容校准时，必须更新
  * (TL321X）修复RF概率性频率不锁定导致的通信失败问题(merge_requests/@1991)
    * 详细描述：由于之前LDO Trim电压处于临界值，导致RF会概率性出现频率未按照预期锁定到对应的频点
    * 修复效果：修改LDO Trim电压后频率锁定正常，RF TX/RX功能正常
    * 更新建议：必须更新
  * (TL721X/TL322X）修复BLE coded PHY S2/S8 RX少量丢包问题(merge_requests/@1998/merge_requests/@1859)
    * 详细描述：BLE coded PHY S2/S8 通信时当TX能量足够大时，RX端仍存在少量丢包的问题（0.1%~0.2%）
    * 修复效果：修改RX相关配置，当能量足够大时rx端丢包率为0
    * 更新建议：客户自行评估
  * (TL321X)修复rf_rx_performance_mode不同参数配置导致RSSI检测不准问题(merge_requests/@1999)
    * 详细描述：由于rf_rx_performance_mode不同参数下的配置对RSSI的检测产生了影响
    * 修复效果：修改后rf_rx_performance_mode所有参数下RSSI计算均准确。
    * 更新建议：客户自行评估
  * (TL321X)修复RF模块概率性无clock导致TX/RX异常问题(merge_requests/@1948)
    * 详细描述：由于上电顺序错误，导致RF模块概率出现无clock输入从而引发无法正常进行收发包
    * 修复效果：修改上电顺序后，RF模块clock正常，收发功能正常
    * 更新建议：必须更新
  * (TL322X) 修复RF 1M PHY模式RSSI检测不准问题 (merge_requests/@1928)
    * 详细描述：由于1M PHY的RSSI计算的相关配置错误导致RSSI计算不准确，涉及RF所有1M速率的模式
    * 修复效果：修改后RF1M PHY下RSSI计算准确。
    * 更新建议：客户自行评估
* **audio**
  * (TL751x）修复codec0 DAC采样率异常问题(merge_requests/@1934)
    * 详细描述：因audio_codec0_set_output_filter_mode 接口配置错误问题，导致使用该接口后DAC采样率异常
    * 更新建议：若使用 codec0 DAC，必须更新
* **interrupt**
  * (B91)修复使用 GCC 7 编译器时中断嵌套不生效问题(merge_requests/@1973)
    * 详细描述：`g_plic_preempt_en` 和 `g_clic_preempt_en` 变量在汇编代码强转后取值异常，导致配置到中断寄存器的数值错误，进而造成中断嵌套不生效
    * 影响范围： 使用 GCC7编译器且使能中断嵌套时，嵌套功能不生效；若不使能中断嵌套，中断功能正常
    * 更新建议：必须更新
* **USB_Demo**
  * (B91/B92/TL721X/TL321X/TL751X)修复USB_MIC demo 与USB_SPK  demo编译报错的问题(merge_requests/@1892)
    * 详细描述： 因`usb_alt_intf` 变量重复定义错误，导致 USB_MIC demo 和 USB_SPK demo编译报错
    * 更新建议：只影响demo层，不涉及底层驱动，由客户自行评估是否更新
* **adc**
  * (TL721X)修复ADC模块上下电导致ADC采样值不准确的问题。(merge_requests/@2002)
    * 详细描述：ADC模块上下电，会导致vref下降一点，导致采样越来越不准确。
    * 更新建议：必须更新

### Refactoring

* **pm**
  * 给pm demo调整代码框架, 删除了冗余的代码, 修改了宏格式。(merge_requests/@1919)
  * (TL321X/TL322X/TL721X/TL751X)添加注释说明不能用作pm唤醒源的一些gpio引脚。(merge_requests/@1913)
  * (TL721X)添加注释说明：当使用1.8V给gpio供电时，如果配置为上拉模式，睡眠电流将会增加十几uA。(merge_requests/@2006)
* **rf**
  * (TL751X)更新rf_get_rssi()接口命名为rf_get_latched_rssi()，同时更新内部获取RSSI方法，调整RSSI配置参数。(merge_requests/@1828)
  * (B91/B92/TL721X/TL321X/TL322X/TL751X)更新rf_get_rssi()接口命名为rf_get_latched_rssi(),使用宏定义兼容旧版本命名。(merge_requests/@1828)
  * (TL721X)更新 TX POWER 档位，相关枚举：rf_power_level_e/rf_power_level_index_e。(merge_requests/@1866)(merge_requests/@1922)
  * (TL721X)优化TX调制特性，相关接口：rf_mode_init/rf_ldo_pll_compensation/rf_tx_fast_settle_en/rf_tx_fast_settle_dis/rf_rx_fast_settle_en/rf_rx_fast_settle_dis/rf_get_ldo_trim_val/rf_set_ldo_trim_val。优化RX性能，相关接口：rf_ldot_ldo_rxtxlf_bypass_en/rf_ldot_ldo_rxtxlf_bypass_dis。(merge_requests/@1866)
  * (TL322X) 新增rf_turn_off_internal_cap 接口。(merge_requests/@1893)
  * (B91/B92/TL721X/TL321X)优化rf_ldot_ldo_rxtxlf_bypassing中fastsettle的判断标准,用于防止fastsettle模式下调用此接口出现异常。(merge_requests/@1893)
* **adc**
  * (TL721x)A3改版解决了部分老化问题，在使用A3芯片时，无需启用A2的防老化逻辑。(merge_requests/@2002)
* **start**
  * (TL751X/TL322X)修复因编译器优化导致改成使用外部工具时，trap_entry 弱定义出现没有重定义的问题。(merge_requests/@1912)
* **IR_LEARN_Demo**
  * (TL321X/TL721X/TL322X)用宏定义区分不同芯片对pwm_set_irq_mask的处理。(merge_requests/@1964)
* **EMI_BQB_Demo**
  * (B91/B92/TL721X/TL321X/TL751X)适配了swire through usb 功能。(merge_requests/@1906)
  * (TL751X)修改platform_init参数，适配DCDC供电模式。(merge_requests/@1906)
* **aiot_dk1**
  * (TL721x/TL321x)st7789 屏幕默认分辨率由 240x240 调整为 320x240。(merge_requests/@2000)
* **SPI_Demo**
  * (TL721x/TL321x/TL751x)修复编译报错问题，并更新3线模式代码注释。(merge_requests/@2000)

### BREAKING CHANGES

* **pm**
  * (TL751x)删除了dcdc供电模式下400mA和600mA的挡位。(merge_requests/@1876)
* **sys**
  * (TL321X)目前cclk只支持到最高为48MHz，当需要使用CCLK>48M时，为了提高高频的鲁棒性，需要添加flash下电保护功能，请参考clock.h中的限制。确认对应用无影响后如需使用CCLK>48M，请联系Telink FAE支持。(merge_requests/@1873)
* **gpio**
  * (TL721X)删除了PD4引脚的所有功能，与datasheet同步。(merge_requests/@2002)
  * (TL751X)删除了PANA0/1引脚的所有功能，与datasheet同步。(merge_requests/@1883)
* **clock**
  * (TL322x): 删除了180M和156M的PLL频率。(merge_requests/@1872)

### Performance Improvements

* **rf** 
  * (TL322X)优化了BLE S2 S8 per floor性能。(merge_requests/@1859)
  * (TL322X)优化BLE1M RSSI 小能量点检测不准的问题。(merge_requests/@1928)
  * (TL322X)RF的所有模式初始化接口（如RF_set_ble_1M_NO_PN_mode等）都添加了RF Rx DCOC软件校准方案(merge_requests/@1859)
    * 影响范围：TL322X的RF模块，涉及所有RF模式初始化的接口（如RF_set_ble_1M_NO_PN_mode/RF_set_ble_2M_NO_PN_mode/RF_set_ble_1M_mode等等）的执行时间将更长。

* **pm**
  * (TL322X) 优化功耗，配置24M rc在不使用的时候关闭。(merge_requests/@1984)(merge_requests/@1990)(merge_requests/@2001)

## 3.7.0

### Version

* SDK Version: tl_platform_sdk V3.7.0
* Chip Version
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2/A3),TL321X(A1/A2),TL322X
* Hardware EVK Version
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20 
  * TL721X: C1T315A20 
  * TL321X: C1T335A20 
  * TL322X: C1T371A20
* Hardware AIOT_DK1 Version
  * C1TXA104
* Demo Platform Requirements 
 
  | Demo Name       | Main Board | Sub-Board            |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC1/AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |
  
* Toolchain Version
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc))  ( IDE: [Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE: [Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL751x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE: [Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE: [Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc)) ( IDE: [Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL322x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE: [Telink IoT Studio](https://www.telink-semi.com/development-tools) )

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### Note
  
### Features
* **gpio**
  * (tl751X)Add gpio_ds_en() and gpio_ds_dis() API(merge_requests/@1772)
* **ir_learn_Demo**
  * (TL322x)Add ir_learn_Demo and users can develop infrared learning functionality.(merge_requests/@1814)
* **rf**
  * (TL751X) Added the rf_get_state() interface.
  * (TL751X) Added the rf_reset_baseband() interface.
  * (TL751X) Added the rf_get_pkt_rssi() interface.
  * (TL751X) Updated the method for obtaining RSSI in rf_get_rssi(), and adjusted the RSSI configuration parameters. (merge_requests/@1828)
  
### Bug Fixes

* **link**
  * (TL322x) Solve the problem that D25F ram_boot.link has no 4-byte alignment compilation error.(merge_requests/@1825)
* **rf**
  * (TL321x) Fixed an internal bug in the RF DCOC algorithm.(merge_requests/@1870)

### Refactoring
* **adc**
  * (TL751X) The VBAT was set to the VREF01 selection, with VBAT_DIV configured to 1/2 and the prescale set to 1/2, optimizing performance. The relevant configurations were updated accordingly.(merge_requests/@1826)
  * (TL721) The VBAT is set to the VREF01 selection, as it performs better under extreme condition sampling.(merge_requests/@1826)

### BREAKING CHANGES
* **adc**
  * (TL751X/TL721X) The second parameter of the adc_set_vbat_divider function has been removed because vbat and gpio share the same vref level, and there is no need to differentiate between them.(merge_requests/@1826)

### Performance Improvements
* **rf**
  * (TL721x)Optimize RX sensitivity for partial frequency points. Added related interfaces: rf_set_rxpara, rf_ldot_ldo_rxtxlf_bypass_en, rf_ldot_ldo_rxtxlf_bypass_dis. Modified related interfaces: rf_emi_rx_setup, rf_emi_rx_setup_v1.(merge_requests/@1795)
  * (TL721x) Adjust RSSI configuration to optimize RSSI accuracy.(merge_requests/@1795)


## 3.7.0

### 版本

* SDK 版本: tl_platform_sdk V3.7.0
* 芯片版本
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2/A3),TL321X(A1/A2),TL322X
* 硬件评估板版本
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20 
  * TL721X: C1T315A20
  * TL321X: C1T335A20
  * TL322X: C1T371A20
* 硬件AIOT_DK1版本
  * C1TXA104
* Demo平台要求
 
  | 示例名称        | 主板       | 子板                 |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |

* 工具链版本
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE: [Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE: [Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL751x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE: [Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE: [Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc)) ( IDE: [Telink IoT Studio](https://www.telink-semi.com/development-tools) )
  - TL322x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc)) ( IDE: [Telink IoT Studio](https://www.telink-semi.com/development-tools) )

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### Note
  
### Features
* **gpio**
  * (tl751X)新增 gpio_ds_en 和 gpio_ds_dis 接口。(merge_requests/@1772)
* **ir_learn_Demo**
  * (TL322x)新增ir_learn_Demo 用户可以开发红外学习功能.(merge_requests/@1814)
* **rf**
  * (TL751X)新增rf_get_state()接口。
  * (TL751X)新增rf_reset_baseband()接口。
  * (TL751X)新增rf_get_pkt_rssi()接口。
  * (TL751X)更新rf_get_rssi()获取RSSI方法，调整RSSI配置参数。
  (merge_requests/@1828)


  
### Bug Fixes

* **link**
  * (TL322x)解决D25F ram_boot.link存在没有4字节对齐编译报错问题。(merge_requests/@1825)
* **rf**
  * (TL321x) 修复RF DCOC算法内部bug(merge_requests/@1870)

### Refactoring
* **adc**
 * (TL751X) 将VBAT设置为VREF01档位，VBAT_DIV配置为1/2，prescale设置为1/2，从而了优化了性能,相关配置已进行相应修改。(merge_requests/@1826)
 * (TL721X) 将VBAT设置为VREF01档位，原因是在极端条件下，采样性能表现更优。(merge_requests/@1826)

### BREAKING CHANGES
* **adc**
  * (TL751X/TL721X) adc_set_vbat_divider 函数的第二个参数已被删除，因为 vbat 和 gpio 使用的是相同的 vref 电压档，因此无需对它们进行区分。(merge_requests/@1826)

### Performance Improvements
* **rf**
  * (TL721x)优化部分频点RX灵敏度，新增相关接口：rf_set_rxpara/rf_ldot_ldo_rxtxlf_bypass_en/rf_ldot_ldo_rxtxlf_bypass_dis；修改相关接口：rf_emi_rx_setup/rf_emi_rx_setup_v1。(merge_requests/@1795)
  * (TL721x)调整RSSI配置，优化RSSI准确度。(merge_requests/@1795)


## 3.6.0

### Version

* SDK Version: tl_platform_sdk V3.6.0
* Chip Version
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2),TL321X(A1/A2),TL322X
* Hardware EVK Version
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20 
  * TL721X: C1T315A20 
  * TL321X: C1T335A20 
  * TL322X: C1T371A20
* Hardware AIOT_DK1 Version
  * C1TXA104
* Demo Platform Requirements 
 
  | Demo Name       | Main Board | Sub-Board            |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC1/AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |
  
* Toolchain Version
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE: [telink_v323_rds](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IDE/telink_v323_rds_official_windows.zip) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )
  - TL751x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )
  - TL322x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### Note

### Bug Fixes
* **cpu**
  * (B91)Due to inconsistencies between the compilation configurations of CoreMark/Dhrystone and libdriver.a, disable the LTO (Link Time Optimization) compilation option to prevent build errors.(merge_requests/@1723)
* **uart**
  * (B91/tl751x) Fix the bug that the UART finite state machine reset but the software read/write pointer is not cleared.(merge_requests/@1800)

### BREAKING CHANGES
* **pll**
  * (B91/B92)The criteria for determining the stability of the PLL have become more stringent. Previously, it was considered passed if detected once; now, it is only considered passed if it is detected three times consecutively.(merge_requests/@1791)
* **flash**
  * (B92)Delete the 16M flash driver.(merge_requests/@1809)
  
### Features
* **aiot_dk1**
  * (TL721x/TL321x)Supports new screens with a resolution of 240x240 and supports the new codec module with the number nau8821.(merge_requests/@1731)
* **32k watchdog**
  * (TL321x)Add the interface wd_32k_feed for the dog-feeding function. Add the interface wd_32k_get_count_ms for obtaining the current 32k watchdog count value.(merge_requests/@1746)
* **audio**
  * (tl751X)Add audio_side_tone_ch_dis interface.(merge_requests/@1755)
* **adc**
  * (tl321X)Add adc_get_sample_status_dma() API.(merge_requests/@1741)
* **emi**
  * (B91/B92/TL721X/TL321X/TL751X):Add the emi_config_param_t structure, supporting configurable access code and tx payload length.(merge_requests/1792)
* **calibration**
  * (TL751X)Add user_calib_freq_offset and calibration_func interfaces(merge_requests/@1794)
* **rf**
  * (TL751X)Add rf_turn_off_internal_cap interface(merge_requests/@1794)
* **adc**
  * (B92)Added the function that PB0 can be used as ADC detection when the GPIO voltage is configured as 3.3V. Attention: PB0 cannot be used as ADC detection when the GPIO voltage is configured as 1.8V.(merge_requests/@1809)
* **pm**
  * (B92)Added a new api pm_set_probe_dcore_vol_to_pd7.(merge_requests/@1664)
* **ske**
  * (TL321X)Add drivers and demos for CBC-MAC, CMAC, and XTS algorithms.(merge_requests/@1741)
* **USB**
  * (TL721x) USB CDC demo support interrupt enumeration and data reception(merge_requests/@1766).
* **Timer**
  * (TL721x)Add input capture function driver and demo.(merge_requests/@1835)

### Refactoring
* **aiot_dk1**
  * (TL721x/TL321x)The app_config.h files in Codec_Demo/Sensor_Lcd_Demo/Camera_Demo folders have been relocated to the demo\vendor\common\common\app_config directory.(merge_requests/@1722)
* **RF_Demo**
  * (TL721x/TL321x)Fixed the compilation error issue of RF Demo RF_SAST_STTLE_TEST(merge_requests/@1732)
* **adc**
  * (tl751X)Optimized the large differential in ADC readings at the same voltage point across different temperatures.(merge_requests/@1803)
* **rf**
  * (TL721x) Optimized the fast settle calibration logic to reduce RAM usage, but this will increase calibration time. Modified related interfaces: rf_set_chn / rf_fast_settle_get_val, and the related structure rf_fast_settle_t (merge_requests/@1778).
  * (TL321x) Optimize RF initialization configuration to reduce RAM usage, though this will increase the initialization time. Modify the relevant interfaces: rf_mode_init/rf_set_chn, and the related structure rf_fast_settle_t (merge_requests/@1750)
* **link**
 * (b91/b92/tl321x/tl721x/tl751x): 1.flash_boot.link, in order to save the space of dram, put the srodata segment in the data segment in the rodata segment; 2. ram_boot.link, put the rodata segment in the .data uniformly; 3. Os need the specific segment .exec.italic, put the ramcode segment uniformly in the ramcode segment;(merge_requests/@1776) 
 * (tl751x): all link files to solve the problem when you want to move multiple segments together, to avoid inconsistency between LMA and VMA alignment, resulting in the handling of data or code does not correspond to the problem;(merge_requests/@1776)

### Performance Improvements

* N/A

## 3.6.0

### 版本

* SDK 版本: tl_platform_sdk V3.6.0
* 芯片版本
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2),TL321X(A1/A2),TL322X
* 硬件评估板版本
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20 
  * TL721X: C1T315A20
  * TL321X: C1T335A20
  * TL322X: C1T371A20
* 硬件AIOT_DK1版本
  * C1TXA104
* Demo平台要求
 
  | 示例名称        | 主板       | 子板                 |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |

* 工具链版本
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE: [telink_v323_rds](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IDE/telink_v323_rds_official_windows.zip) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )
  - TL751x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )
  - TL321x: gcc12(TL32 ELF MCULIB V5  GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )
  - TL322x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### Note

### Bug Fixes
* **cpu**
  * (B91)由于CoreMark/Dhrystone与libdriver.a的编译配置不一致，需禁用LTO（链接时优化，Link Time Optimization）编译选项以避免构建错误。(merge_requests/@1723)
* **uart**
  * (B91/tl751x) 修复 UART 有限状态机复位但是软件读写指针没清零的 bug。(merge_requests/@1800)

### BREAKING CHANGES
* **pll**
  * (B91/B92)判断PLL稳定的标志位的标准更加严格，以前检测到一次就通过，改为连续三次检测到才算通过。(merge_requests/@1791)
* **flash**
  * (B92)删除16M flash驱动。(merge_requests/@1809)
  
### Features
* **aiot_dk1**
  * (TL721x/TL321x)支持新的分辨率为240x240的屏幕以及支持新型号为nau8821的codec模块.(merge_requests/@1731)
* **32k watchdog**
  * (TL321x)添加接口wd_32k_feed，用于喂狗功能。添加接口wd_32k_get_count_ms，用于获取当前32k watchdog 计数值。(merge_requests/@1746)(merge_requests/@1791)
* **adc**
  * (tl321X)添加adc_get_sample_status_dma() API.(merge_requests/@1741)
* **emi**
  * (B91/B92/TL721X/TL321X/TL751X) 添加了emi_config_param_t结构体，支持access code 和payload length可配置(merge_requests/1792)
* **calibration**
  * (TL751X)添加 user_calib_freq_offset和calibration_func接口(merge_requests/@1794)
* **rf**
  * (TL751X)添加 rf_turn_off_internal_cap 接口(merge_requests/@1794)
* **adc**
  * (B92)添加了GPIO电压配置为3.3V时，PB0可作为ADC检测的功能，需注意：GPIO电压配置为1.8V时，PB0不可作为ADC检测功能。(merge_requests/@1809)
* **pm**
  * (B92)新增接口pm_set_probe_dcore_vol_to_pd7.(merge_requests/@1664)
* **audio**
  * (tl751X)新增audio_side_tone_ch_dis接口.(merge_requests/@1755)
* **ske**
  * (TL321X)新增 cbc_mac,cmac,xts算法驱动和Demo。(merge_requests/@1741)
* **USB**
  * (TL721x) USB CDC demo 支持中断枚举和数据接收(merge_requests/@1766).
* **Timer**
  * (TL721x)添加input capture功能驱动和demo。(merge_requests/@1835)

### Refactoring
* **aiot_dk1**
  * (TL721x/TL321x)Codec_Demo/Sensor_Lcd_Demo/Camera_Demo文件夹中的app_config.h文件被移动到demo\vendor\common\common\app_config 路径下.(merge_requests/@1722)
* **RF_Demo**
  * (TL721x/TL321x)修复了RF Demo RF_FAST_SETTLE_TEST编译报错问题(merge_requests/@1732)
* **ADC_Demo**
  * (TL751x) 优化了不同温度下ADC采集同一电压点的差值过大的问题。(merge_requests/@1803)
* **rf**
  * (TL721x)优化fast settle校准逻辑，以减小RAM占用，但会增加校准时间。修改相关接口:rf_set_chn/rf_fast_settle_get_val,相关结构体rf_fast_settle_t(merge_requests/@1778)
  * (TL321x)优化RF初始化配置，以减小RAM占用，但会增加初始化时间。修改相关接口:rf_mode_init/rf_set_chn,相关结构体rf_fast_settle_t(merge_requests/@1750)
* **link**
 * (b91/b92/tl321x/tl721x/tl751x): 1.flash_boot.link,为了节省dram空间，将data段中的srodata段放在rodata段中; 2. ram_boot.link,将rodata段统一放在.data中; 3.Os需要的特定的段.exec.itable，统一放在ramcode段中;(merge_requests/@1776)
 * (tl751x):所有link文件解决当想要一起搬移多个段，避免LMA和VMA对齐方式不一致，导致搬运的数据或者代码不对应的问题；(merge_requests/@1776)

### Performance Improvements

* N/A

---

## V3.5.0

### Version

* SDK Version: tl_platform_sdk V3.5.0
* Chip Version
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2),TL321X(A1/A2)
* Hardware EVK Version
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20 
  * TL721X: C1T315A20 
  * TL321X: C1T335A20 
* Hardware AIOT_DK1 Version
  * C1TXA104
* Demo Platform Requirements 
 
  | Demo Name       | Main Board | Sub-Board            |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |
  
* Toolchain Version
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE: [telink_v323_rds](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IDE/telink_v323_rds_official_windows.zip) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )
  - TL321x: gcc12(TL32 ELF MCULIB V5 GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )



<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### Note

### Bug Fixes
* **ema**
  * (TL721x)Fix the possibility of analog register read/write conflicts caused by incorrect judgment methods for completing DMA transmission in EMA.(merge_requests/@1524)
* **adc**
  * (TL721x) Modify the perscale and divider configurations in the VBAT sampling mode to address ADC sampling anomalies in extreme environments.(merge_requests/@1499)
  * (TL721x) Delete the multi-channel sampling function.(merge_requests/@1499)
  * (TL721x) Fixed issue with verf voltage dropping over time.(merge_requests/@1499)
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x/TL721x/TL321x) Fixed trap INTERRUPT_MTIME_DEMO compile.(merge_requests/@1633)
  * (B91/B92/TL721x/TL321x)Fix adc_calculate_voltage() interface to prevent abnormal output voltage values when sampling voltage is close to 0V.(merge_requests/@1606)
* **rf**
  * (TL321x)Modify rf_set_zigbee_250K_mode, rf_set_hybee_1M_mode, rf_set_hybee_2M_mode, rf_set_hybee_500K_mode related configuration to fix the problem of non-returning of per to 0 in zigbee and hybee modes with large energy.(merge_requests/@1548)
  * (B91/B92)Fixed the issue with the incorrect value of RF_CHANNEL_ALL in the rf_channel_e enumeration.(merge_requests/@1545)
  * (TL321x) Fix abnormal RF TX delta f2. (merge_requests/@1577)
* **audio**
  * (TL721x)Fixed i2s can not receive data in slave mode.(merge_requests/@1574)
  * (TL321x)Fixed i2s can not receive data in slave mode.(merge_requests/@1585)
* **emi**
  * (B91/B92/TL721X/TL321X)Fixed potential waveform transmission anomalies in the rf_emi_tx_continue_update_data TX interface.(merge_requests/@1642)
* **clock**
  * (TL721X):When powered by 1.8v low voltage, there are read and write errors in the analog register. Fix this problem.
* **EMI_BQB_DEMO**
  * (TL721x/TL321x)Fixed compilation errors caused by macro configuration errors.(merge_requests/@1616)
### Features
* **PM**
  * (TL721x/TL321x)Supports USB and 32K XTAL to wake-up MCU.(merge_requests/@1552,merge_requests/@1598)
* **adc**
  * (TL721x)Call the otp_calib_adc_vref() interface in calibration_func() to calibrate adc gpio mode and vbat mode.(merge_requests/@1659)
  * (TL321x)Call the efuse_calib_adc_vref() interface in calibration_func() to calibrate adc gpio mode and vbat mode.(merge_requests/@1700)
* **Codec_Demo**
  * (TL721x/TL321x)Add Codec_Demo and users can develop external or internal codec according to their own needs.(merge_requests/@1705)
* **Sensor_Lcd_Demo**
  * (TL721x/TL321x)Add Sensor_Lcd_Demo and users can develop sensors and LCD according to their own needs.(merge_requests/@1705)
* **Camera_Demo**
  * (TL721x)Add Camera_Demo and display camera image on LCD.(merge_requests/@1705)
### Refactoring
* **adc**
  * (TL721x) According to ATE big data, ADC_GPIO_VREF_DEFAULT_VALUE is changed from 1220 to 1260, ADC_GPIO_VREF_OFFSET_DEFAULT_VALUE is changed from 8 to 0, ADC_VBAT_VREF_DEFAULT_VALUE is changed from 1220 to 1260. ADC_VBAT_VREF_OFFSET_DEFAULT_VALUE was changed from 15 to 0 to be more consistent with most chips.(merge_requests/@1499)
  * (TL721x/TL321x) Some optimization adjustments were made to the adc driver without affecting the functionality: 1.The interface adc_ana_clk_dis was deleted;2.the adc_clk_dis interface was newly added; 3. adc_clk_en was optimized;(merge_requests/@1688)
  * (TL321x)Updating vref/offset defaults for gpio and vbat based on ATE's latest big data.(merge_requests/@1700)
* **license**
  * (B91/B92/TL321X/TL721x)clean up some licenses in the project.(merge_requests/@1531)
* **audio**
  * (TL721x)Fix comment error in declaration of audio_set_i2s_clock function, fix inconsistency in name of formal parameter in declaration and definition of audio_rx_dma_add_list_element function.(merge_requests/@1543)
* **cpu**
  * (TL721x)switch the compilation toolchain for coremark and dhrystone demo from gcc7.4 to gcc12.2.(merge_requests/@1568)
* **sys**
  * (TL321X)Solves the problem that the 1.25V voltage is too high when the VBAT is supplied with low-voltage power in DCDC mode.(merge_requests/@1623)
* ​**rf**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x/TL321x/TL721X) Optimize fast settle setting logic to reduce memory usage and time consumption. 
    Related structure modified: rf_fast_settle_t; 
    New interface added: rf_cali_linear_fit(only for TL721X/TL321X); 
    Related interfaces modified: rf_fast_settle_setup/rf_fast_settle_get_val/rf_fast_settle_set_val 
    (merge_requests/@1577)
* **RF_Demo**
  * (TL721x/TL321x)Remove macro definitions and associated code for non-ready RF modes.(merge_requests/@1617)
### BREAKING CHANGES
* **adc**
  * (TL721x/TL321X):Rename adc_get_code() to adc_get_raw_code().
* **pm**
  * (TL721X):The usage of pm_set_dvdd must ensure that the voltage is restored to 0.8V before entering deep/deep ret sleep mode.(merge_requests/@1628)
* ​**rf**
  * (TL321x) Correct the comment for rf_set_rx_settle_time: the rx_stl_us parameter must be greater than or equal to 93 µs. (merge_requests/@1577)

### Performance Improvements
* **rf**
  * (TL321x)Modify rf_set_zigbee_250K_mode, rf_set_hybee_1M_mode, rf_set_hybee_2M_mode, rf_set_hybee_500K_mode related configuration to improve rx sensitivity performance.(merge_requests/@1609)
  * (TL721x)Modify the configuration related to rf_set_zigbee_250K_mode to enhance the ability of Zigbee mode to resist interference from similar data packets.(merge_requests/@1617)
* **gpio**
  * (all) To prevent leakage, all GPIOs are set to High-impedance and also enable the pull-down resistor except the MSPI pins and SWS in gpio_init(1),additionally, the app_config.h files in all demo folders have been relocated to the demo\vendor\common\common\app_config directory and renamed accordingly.(merge_requests/@1665)
## V3.5.0

### 版本

* SDK 版本: tl_platform_sdk V3.5.0
* 芯片版本
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL751X(A1),TL721X(A2),TL321X(A1/A2)
* 硬件评估板版本
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL751X: C1T368A20 
  * TL721X: C1T315A20
  * TL321X: C1T335A20

* 硬件AIOT_DK1版本
  * C1TXA104
* Demo平台要求
 
  | 示例名称        | 主板       | 子板                 |
  |-----------------|------------|----------------------|
  | Codec_Demo      | AIOT_DK1   | C1TXA8(AIOT-CODEC2)  |
  | Sensor_Lcd_Demo | AIOT_DK1   | C1TXA99              |
  | Camera_Demo     | AIOT_DK1   | C1TXA99 + OV7670     |
  | Other demos     | EVK        | —                    |

* 工具链版本
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE: [telink_v323_rds](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IDE/telink_v323_rds_official_windows.zip) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )
  - TL321x: gcc12(TL32 ELF MCULIB V5 GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### Note

### Bug Fixes
* **ema**
  * (TL721x)修复ema使用dma传输完成的判断方法有误可能导致的模拟寄存器读写冲突。(merge_requests/@1524)
* **adc**
  * (TL721x) 修改VBAT采样模式中的perscale和divider配置，以解决在极端环境下ADC采样异常的问题。(merge_requests/@1499)
  * (TL721x) 删除多通道采样功能。(merge_requests/@1499)
  * (TL721x) 修复了随时间推移verf电压下降的问题。(merge_requests/@1499)
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x/TL721x/TL321x) 修复了trap INTERRUPT_MTIME_DEMO的编译问题.(merge_requests/@1633)
  * (B91/B92/TL721x/TL321x)修复了adc_calculate_voltage()接口，防止采样电压接近0V时，输出电压值异常。(merge_requests/@1606)
* **rf**
  * (TL321x)修改 rf_set_zigbee_250K_mode、rf_set_hybee_1M_mode、rf_set_hybee_2M_mode、rf_set_hybee_500K_mode 相关配置，以修复 zigbee 和 hybee 模式大能量下per不归0问题。(merge_requests/@1548)
  * (B91/B92)修复了 rf_channel_e枚举中 RF_CHANNEL_ALL值错误的问题(merge_requests/@1545)
* **audio**
  * (TL721x)修复了i2s在slave模式下无法接收数据的问题。(merge_requests/@1574)
  * (TL321x)修复了i2s在slave模式下无法接收数据的问题。(merge_requests/@1585)
* **emi**
  * (B91/B92/TL721X/TL321X)修复了rf_emi_tx_continue_update_data tx接口中可能存在的波形传输异常的问题(merge_requests/@1642)
* **rf**
  * (TL321x) 修复 RF TX delta f2 异常。(merge_requests/@1577)
* **clock**
  * (TL721X)当1.8v低压供电，存在模拟寄存器读写错误，修复该问题。
* **EMI_BQB_DEMO**
  * (TL721x/TL321x)修复了由于宏配置错误导致的编译报错。(merge_requests/@1616)
### Features
* **PM**
  * (TL721x/TL321x)支持通过USB和外部32K晶振唤醒MCU。(merge_requests/@1552,merge_requests/@1598)
* **adc**
  * (TL721x)在calibration_func()中调用otp_calib_adc_vref()接口校准adc gpio模式和vbat模式。(merge_requests/@1659)
  * (TL321x)在calibration_func()中调用efuse_calib_adc_vref()接口校准adc gpio模式和vbat模式。(merge_requests/@1700)
* **Codec_Demo**
  * (TL721x/TL321x)新增Codec_Demo，用户可以根据需要开发外置或内置codec模块。(merge_requests/@1705)
* **Sensor_Lcd_Demo**
  * (TL721x/TL321x)新增Sensor_Lcd_Demo，用户可以根据需要开发各类sensor和屏幕。(merge_requests/@1705)
* **Camera_Demo**
  * (TL721x)新增Camera_Demo，可以在屏幕上显示摄像头图像数据。(merge_requests/@1705)
### Refactoring
* **adc**
  * (TL721x) 根据ATE大数据，ADC_GPIO_VREF_DEFAULT_VALUE从1220更改为1260，ADC_GPIO_VREF_OFFSET_DEFAULT_VALUE从8更改为0，ADC_VBAT_VREF_DEFAULT_VALUE从1220更改为1260。ADC_VBAT_VREF_OFFSET_DEFAULT_VALUE从15更改为0，以更符合大多数芯片。(merge_requests/@1499)
  * (TL321x/TL721x):对adc驱动做了一些优化调整，对功能没有影响:1.删除了接口 adc_ana_clk_dis;2.新增了 adc_clk_dis 接口;3,优化了 adc_clk_en。（merge_requests/@1688)
  * (TL321x)根据ATE最新的大数据，更新gpio和vbat的vref/offset默认值。(merge_requests/@1700)
* **license**
  * (B91/B92/TL321X/TL721x)清理工程里的部分license.(merge_requests/@1531)
* **audio**
  * (TL721x)修正audio_set_i2s_clock函数声明中的注释错误，修正audio_rx_dma_add_list_element函数在声明和定义中形参名称不一致的问题。(merge_requests/@1543)
* **cpu**
  * (TL721x)将coremark和dhrystone demo的编译工具链从gcc7.4切换到gcc12.2。(merge_requests/@1568)
* **sys**
  * (TL321X)解决了DCDC模式下，VBAT低压供电时，1.25V电压偏高的问题。(merge_requests/@1623)
* **rf**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x/TL321x/TL721X)优化fast settle设置逻辑，减少内存占用及时间消耗。相关结构体修改：rf_fast_settle_t，新增接口rf_cali_linear_fit(仅TL321x/TL721X)，相关接口修改：rf_fast_settle_setup/rf_fast_settle_get_val/rf_fast_settle_set_val(merge_requests/@1577)
* **RF_Demo**
  * (TL721x/TL321x)删除未ready的rf 模式的宏定义及相关代码(merge_requests/@1617)
### BREAKING CHANGES
* **adc**
  * (TL721x/TL321X):adc_get_code() 改名为 adc_get_raw_code().
* **pm**
  * (TL721x):进入deep/deep ret睡眠之前必须调用pm_set_dvdd将电压恢复到0.8V。(merge_requests/@1628)
* **rf**
  * (TL321x) 修正rf_set_rx_settle_time注释，rx_stl_us参数必须大于等于93us。(merge_requests/@1577)

### Performance Improvements
* **rf**
  * (TL321x)修改 rf_set_zigbee_250K_mode、rf_set_hybee_1M_mode、rf_set_hybee_2M_mode、rf_set_hybee_500K_mode 相关配置，以提高接收灵敏度性能。(merge_requests/@1609)
  * (TL721x)修改rf_set_zigbee_250K_mode相关配置，以增强Zigbee模式抵抗同类数据包干扰的能力。(merge_requests/@1617)
* **gpio**
* (all)为防止漏电流在gpio_init函数中除​​MSPI引脚​​和​​SWS​​外，所有GPIO均设置为​高阻态​​并启用​​下拉电阻，同时所有demo文件夹中app_config.h已经存放到demo\vendor\common\common\app_config目录下并进行重命名处理​。(merge_requests/@1665)
---

## V3.4.1(PR)

### Version

* SDK Version: tl_platform_sdk V3.4.1
* Chip Version
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL721X(A2),TL321X(A1/A2)
* Hardware EVK Version
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL721X: C1T315A20
  * TL321X: C1T335A20
* Toolchain Version
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE: [telink_v323_rds](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IDE/telink_v323_rds_official_windows.zip) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )
  - TL321x: gcc12(TL32 ELF MCULIB V5 GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### Note
 * N/A

### Bug Fixes

* **calibration**
  * (B91/B92/TL721X/TL321X) Modified the logic of judging frequency_offset_value in user_calib_freq_offset interface to ensure that it is consistent with the logic of RF frequency calibration value written to flash by the chip fixture frequency calibration value, in order to solve the problem that the chip fixture frequency calibration value does not take effect. This issue affects all SDKs and applications that require RF frequency calibration.

### BREAKING CHANGES

* N/A
  
### Features

* N/A

### Refactoring

* N/A

### Performance Improvements

* N/A

## V3.4.1(PR)

### 版本

* SDK 版本: tl_platform_sdk V3.4.1
* 芯片版本
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL721X(A2),TL321X(A1/A2)
* 硬件评估板版本
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL721X: C1T315A20
  * TL321X: C1T335A20
* 工具链版本
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE: [telink_v323_rds](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IDE/telink_v323_rds_official_windows.zip) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )
  - TL321x: gcc12(TL32 ELF MCULIB V5 GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### Note
 * N/A

### Bug Fixes

* **calibration**
  * (B91/B92/TL721X/TL321X) 修改了user_calib_freq_offset接口中判断frequency_offset_value的逻辑，使其保证和芯片夹具频偏校准值写入flash中的RF频偏校准值逻辑一致，以解决芯片夹具频偏校准值不生效的问题。此问题影响所有需要进行RF频偏校准的SDK和应用。

### BREAKING CHANGES

* N/A

### Features

* N/A

### Refactoring

* N/A

### Performance Improvements

* N/A

---

## V3.4.0(PR)

### Version

* SDK Version: tl_platform_sdk V3.4.0
* Chip Version
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL721X(A2),TL321X(A1/A2)
* Hardware EVK Version
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL721X: C1T315A20
  * TL321X: C1T335A20
* Toolchain Version
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE: [telink_v323_rds](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IDE/telink_v323_rds_official_windows.zip) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )
  - TL321x: gcc12(TL32 ELF MCULIB V5 GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### Note

* **adc**
  * (TL321X)Only the M channel is reserved, the L/R channel is not open for public use.(merge_requests/@1509)
* **ALL**
  * (TL321X)Features are compatible on A1/A2, switch to A2 if you need to test performance.(merge_requests/@1517)
  
### Bug Fixes

* **IR_Learn**
  * (TL321x/TL721x)Fix the issue where the IR_Learn module's idle level is low during IR_Learn simulation reception, resulting in the first edge not being captured.(merge_requests/@1494)
* **rf** 
  * (tl321x)Fixed an issue that could cause RF to work abnormally when PA2 is used as an input function.(merge_requests/@1489)
* **UART** 
  * (TL721x/TL321x)Fixed bug where the uart_receive_dma interface rx done did not take effect.(merge_requests/@1507)
* **ADC** 
  * (TL321x)Disable dwa, because enabling dwa affects adc performance.(merge_requests/@1516)
  * (TL321x)Add a comment reminding that in vbat mode 192k, the first code needs to be discarded.(merge_requests/@1516)
  * (TL321x)Clear the fifo before starting adc sampling to prevent residual values in the fifo from affecting the sampling results.(merge_requests/@1516)
  
### Features

* **USB audio demo**
  * (TL321X/TL721x) Add USB audio microphone and speaker demo.(merge_requests/@1496)
* **USB**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x/TL721x/TL321x) Add usb_hardware_remote_wakeup() and usb_software_remote_wakeup() interface to wakeup the host in sleep state.(merge_requests/@1502)
* **USB mouse/keyboard demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x/TL721x/TL321x) Add remote wakeup function in mouse and keyboard demo.(merge_requests/@1502)
* **calibration**
  * (TL321X) Add interface user_check_ieee_addr() to check the legitimacy of ieee address, interface user_get_efuse_ieee_addr() to get the ieee address in efuse, and interface user_get_ieee_addr() to get the address in flash or efuse, calibration_func() add read ieee address in flash or efuse function.(merge_requests/@1505)
* **efuse**
  * (TL321x) Add the interface efuse_get_ieee_addr().(merge_requests/@1505)
* **rf**
  * (TL721X) Added rf_set_rx_dcoc_cali_by_sw interface to switch rx DCOC software calibration to optimise rf_mode_init execution time(This interface is only available in scenarios where only tx is used, not rx)(merge_requests/@1506)
* **adc**
  * (TL721X)PB0 works fine and is open. PD0 and PD1 are open for public use, but not recommended, with an error of 50-100mv, and are still being debugged internally.(merge_requests/@1509)

### BREAKING CHANGES

* **rf**
  * (TL321X)Update rf_power_Level_list to adapt to the latest RF configuration(merge_requests/@1495)
  * (TL721X)The rf_mode_init() function has added an RF Rx DCOC software calibration scheme to solve the problem of poor Rx sensitivity 
            performance in some chips with large DC-offset.The execution time of this function will be longer, you can check the function 
            comment for the specific time.Due to the use of software DCOC's calibration scheme, it is not necessary and not allowed to use 
            rf_get_dcoc_cal_val and rf_set_dcoc_cal_val for processing in the fast settle function,Therefore, the above two interfaces were 
            deleted.(merge_requests/@1506)
  * (TL721X/TL321X)In order to fix TX drift and bandedge issues; the preamble len for all modes has been updated, and the 
                   'rf_tx_fast_settle_time_e' has been modified to update the settling time for each level of TX fastsettle. 
                    (merge_requests/@1511)

### Performance Improvements

* **rf**
  * (TL721X)rf_mode_init() function uses dcoc software calibration to minimize the DC-offset of the chip, in order to improve the chip's out-of-band immunity (interference including DC-offset). 
            DC-offset will be larger chip sensitivity performance back to the normal range.(merge_requests/@1506)


## V3.4.0(PR)

### 版本

* SDK 版本: tl_platform_sdk V3.4.0
* 芯片版本
  - TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL721X(A2),TL321X(A1/A2)
* 硬件评估板版本
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL721X: C1T315A20
  * TL321X: C1T335A20
* 工具链版本
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc)) ( IDE: [telink_v323_rds](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IDE/telink_v323_rds_official_windows.zip) )
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )
  - TL321x: gcc12(TL32 ELF MCULIB V5 GCC12.2 (riscv32-elf-gcc))( IDE: [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### Note

* **adc**
  * (TL321X)仅保留M通道，L/R通道不对外开放。(merge_requests/@1509)
* **ALL**
  * (TL321X)功能可以在 A1/A2 上兼容，如果需要测试性能，请切换到 A2。(merge_requests/@1517)
  
### Bug Fixes

* **IR_Learn**
  * (TL321x/TL721x)修复IR_Learn模拟接收的时候，IR_Learn模块的空闲电平是低电平，导致第一个沿无法捕获的问题。(merge_requests/@1494)
* **rf** 
  * (tl321x)修复了PA2作为输入功能使用时，可能导致RF工作异常的问题。(merge_requests/@1489)
* **UART** 
  * (TL721x/TL321x)修复了 uart_receive_dma 接口 rx done 不生效的 bug。(merge_requests/@1507)
* **ADC** 
  * (TL321x)禁用dwa，因为启用dwa会影响adc性能。(merge_requests/@1516)
  * (TL321x)添加注释提醒在vbat模式192k下，需要丢弃第一个code。(merge_requests/@1516)
  * (TL321x)在启动adc采样之前清fifo，防止fifo中残留的值影响采样结果。(merge_requests/@1516)
  
### Features

* **USB audio demo**
  * (TL321X/TL721x) 添加USB audio microphone和speaker demo。(merge_requests/@1496)
* **USB**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x/TL721x/TL321x) 新增 usb_hardware_remote_wakeup() 和 usb_software_remote_wakeup()接口来唤醒睡眠中的主机。(merge_requests/@1502)
* **USB mouse/keyboard demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x/TL721x/TL321x) 在 mouse 和 keyboard demo中增加远程唤醒功能。(merge_requests/@1502)
* **calibration**
  * (TL321x) 添加检查ieee地址合法性接口user_check_ieee_addr()，获取efuse中的ieee地址接口user_get_efuse_ieee_addr()和获取flash或efuse地址的接口user_get_ieee_addr()，calibration_func()添加读flash或efuse中ieee地址功能。(merge_requests/@1505)
* **efuse**
  * (TL321x) 添加接口efuse_get_ieee_addr()。(merge_requests/@1505)
* **rf**
  * (TL721X) 添加了rf_set_rx_dcoc_cali_by_sw接口开关rx DCOC软件校准，以优化rf_mode_init执行时间（该接口在只用tx，不用rx的场景，才可以使用）(merge_requests/@1506)
* **adc**
  * (TL721X)PB0可以正常使用，已开放。PD0、PD1已对外开放，但不建议使用，误差在50-100mv，内部还在debug中。(merge_requests/@1509)

### BREAKING CHANGES

* **rf**
  * (TL321X)更新rf_power_Level_list以适配最新RF配置(merge_requests/@1495)
  * (TL721X)rf_mode_init()函数中新增了rf rx dcoc软件校准方案来解决部分DC-offset较大的芯片 rx sensitivity性能差的问题，该函数执行时间会变长，具体时间可以查看函数注释。因为使用了软件dcoc的校准方案，
           所以在fast settle功能中，不需要并且也不允许再用rf_get_dcoc_cal_val和rf_set_dcoc_cal_val进行处理，固删除了上述两个接口。(merge_requests/@1506)
  * (TL721X/TL321X) 为了修复TX drift 以及bandedge问题，更新所有模式的preamble len;同时修改'rf_tx_fast_settle_time_e',更新TX fastsettle 各个档位的settle时间(merge_requests/@1511)

### Performance Improvements

* **rf**
  * (TL721X)rf_mode_init()函数使用dcoc 软件校准来使芯片获得最小的DC-offset,以此来提高芯片的带外抗干扰能力（干扰包括DC-offset）。将DC-offset较大的芯片sensitivity性能恢复到正常范围。(merge_requests/@1506)

## V3.3.3

### Version

* SDK version: tl_platform_sdk V3.3.3
* This version of the SDK supports TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL721X(A2),TL321X(A1) chips.
* Hardware EVK Version
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL721X: C1T315A20
  * TL321X: C1T335A20
* Toolchain version
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc))
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL321x: gcc12(TL32 ELF MCULIB V5 GCC12.2 (riscv32-elf-gcc))

### Bug Fixes

* **calibration**
  * (B91/B92/TL721X/TL321X) Modified the logic of judging frequency_offset_value in user_calib_freq_offset interface to ensure that it is consistent with the logic of RF frequency calibration value written to flash by the chip fixture frequency calibration value, in order to solve the problem that the chip fixture frequency calibration value does not take effect. This issue affects all SDKs and applications that require RF frequency calibration.

### BREAKING CHANGES

* N/A
  
### Features

* N/A

### Refactoring

* N/A

### Performance Improvements

* N/A

### 版本

* SDK版本: tl_platform_sdk V3.3.3
* 此版本SDK支持 TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL721X(A2),TL321X(A1) 芯片。
* 硬件评估板版本
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL721X: C1T315A20
  * TL321X: C1T335A20
* 工具链版本
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc))
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL321x: gcc12(TL32 ELF MCULIB V5 GCC12.2 (riscv32-elf-gcc))

### Bug Fixes

* **calibration**
  * (B91/B92/TL721X/TL321X) 修改了user_calib_freq_offset接口中判断frequency_offset_value的逻辑，使其保证和芯片夹具频偏校准值写入flash中的RF频偏校准值逻辑一致，以解决芯片夹具频偏校准值不生效的问题。此问题影响所有需要进行RF频偏校准的SDK和应用。

### BREAKING CHANGES

* N/A

### Features

* N/A

### Refactoring

* N/A

### Performance Improvements

* N/A

---

## V3.3.2

### Version

* SDK version: tl_platform_sdk V3.3.2
* This version of the SDK supports TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL721X(A2),TL321X(A1) chips.
* Hardware EVK Version
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL721X: C1T315A20
  * TL321X: C1T335A20
* Toolchain version
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc))
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL321x: gcc12(TL32 ELF MCULIB V5 GCC12.2 (riscv32-elf-gcc))

### Bug Fixes

* **rf**
  * (B92)Fixed the configuration error of the rf_rx_fast_settle_dis interface.(merge_requests/@1493)

### Features

* N/A

### Refactoring

* N/A

### BREAKING CHANGES

* N/A

### Performance Improvements

* N/A

### 版本

* SDK版本: tl_platform_sdk V3.3.2
* 此版本SDK支持 TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL721X(A2),TL321X(A1) 芯片。
* 硬件评估板版本
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL721X: C1T315A20
  * TL321X: C1T335A20
* 工具链版本
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc))
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL321x: gcc12(TL32 ELF MCULIB V5 GCC12.2 (riscv32-elf-gcc))

### Bug Fixes

* **rf**
  * (B92)修复rf_rx_fast_settle_dis接口配置错误。(merge_requests/@1493)

### Features

* N/A

### Refactoring

* N/A

### BREAKING CHANGES

* N/A

### Performance Improvements

* N/A

---

## V3.3.1

### Version

* SDK version: tl_platform_sdk V3.3.1
* This version of the SDK supports TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL721X(A2),TL321X(A1) chips.
* Hardware EVK Version
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL721X: C1T315A20
  * TL321X: C1T335A20
* Toolchain version
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc))
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL321x: gcc12(TL32 ELF MCULIB V5 GCC12.2 (riscv32-elf-gcc))

### Bug Fixes

* N/A

### Features

* N/A

### Refactoring

* **code format**
  * (B91/B92/TL321X/TL721x)For the sake of consistency in the code style of the company's projects, all .c and .h code is formatted uniformly, except for the 3rd-patry directory.(merge_requests/@1487)


### BREAKING CHANGES

* N/A

### Performance Improvements

* N/A

### 版本

* SDK版本: tl_platform_sdk V3.3.1
* 此版本SDK支持 TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL721X(A2),TL321X(A1) 芯片。
* 硬件评估板版本
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL721X: C1T315A20
  * TL321X: C1T335A20
* 工具链版本
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc))
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL321x: gcc12(TL32 ELF MCULIB V5 GCC12.2 (riscv32-elf-gcc))

### Bug Fixes

* N/A

### Features

* N/A

### Refactoring

* **code format**
  * (B91/B92/TL321X/TL721x)为了公司项目代码风格保持一致，除 3rd-patry 目录外，将所有 .c 和 .h 代码统一格式化.(merge_requests/@1487)

### BREAKING CHANGES

* N/A

### Performance Improvements

* N/A

---

## V3.3.0

### Version

* SDK version: tl_platform_sdk V3.3.0
* This version of the SDK supports TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL721X(A2),TL321X(A1) chips.
* Hardware EVK Version
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL721X: C1T315A20
  * TL321X: C1T335A20
* Toolchain version
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc))
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL321x: gcc12(TL32 ELF MCULIB V5 GCC12.2 (riscv32-elf-gcc))

### Bug Fixes

* **aes**
  * (B91/B92)Solved the problem that the aes modified the e0 address pointer, causing the BT communication to be abnormal.(merge_requests/@1273)
* **pm**
  * (TL721X)Solves an issue where users cannot sleep and wake up normally when all interrupt priorities such as PM are initialized to 0 during initialization.(merge_requests/@1332)
  * (TL321x)Solved the issue of possible SRAM loss when entering suspend sleep after deep retention sleep. (merge_requests/@1480)
* **sys** 
  * (TL721X)The problem of frequency deviation caused by too short reservation of crystal starting time is solved.(merge_requests/@1332)
* **ske** 
  * (TL321X/TL721x)Addressed the issue where the software did not check the busy signal bit before writing to the SKE register, leading to data errors caused by repeated software triggering of calculations before the SKE computation was complete.（merge_requests/@1331, merge_requests/@1340）
* **audio**
  * (B91)Fixed the problem that i2s pin input function could not be used because gpio_shutdown(GPIO_ALL) was called during initialization.(merge_requests/@1351)
  * (TL721x/TL321x)Fix BUFFER_TO_LINEOUT demo waveform distortion issue.(merge_requests/@1472)
* **rf**
  * (B91/B92)Fixed an issue where incorrect configuration during the enable and disable of fast settle caused the settle process to deviate from the expected behavior, potentially leading to a degradation in RF performance.(merge_requests/@1354)
* **adc**
  * (TL721x)1.A2 test PB0 PD1 PD2 three pins capture voltage performance slightly worse than other pins, so remove. 2.Test found that enabling dwa affects adc performance so don't use this feature. 3.pre_scale = 1/4 Fixed on A2, already open.(merge_requests/@1428,merge_requests/@1445)
* **clock**
  * (B91/B92)Fixed PLL crash caused by failure to vibrate. If the PLL starts abnormally, restart it. Use PM_ANA_REG_POWER_ON_CLR_BUF0[bit3-6] to check whether the reset caused by abnormal PLL starts occurs. Use drv_get_error_code to query the exception source. Note that the exception source is lost after each reset. You need to read and save the error source at the application layer in advance.(merge_requests/@1268)(merge_requests/@1438)
* **sys** 
  * (tl721x)The problem is solved because the efuse load is not completed, which leads to the instability of ram limit and the error of program handling.(merge_requests/@1454)
* **spi**
  * (B91/B92/TL721x/TL321x)Fix spi_master_write_read_full_duplex function exception issue. (merge_requests/@1465)

### Features

* **pm**
  * (TL721x)Add pm_set_dvdd function to support core and sram voltage adjustment.(merge_requests/@1276)
* **pke**
  * (TL721x)Add ed25519 algorithm driver and demo.(merge_requests/@1289)
* **audio**
  * (TL721x)Add TL721x audio dmic to i2s case.(merge_requests/@1345)
  * (B91)Added audio i2sin to i2sout case.(merge_requests/@1351)
  * (TL721x)Add audio_reset_audio_clk interface to change codec clk.(merge_requests/@1418)
  * (TL321x) Add audio driver and demo.(merge_requests/@1367)
  * (TL721x/TL321x) Add spi_txdma_req_after_cmd_en,spi_txdma_req_after_cmd_dis interface.(merge_requests/@1472)。
* **hash**
  * (TL321x)Add HASH_Demo_v1.1.8 for TL321x.(merge_requests/@1349)
* **pke**
  * (TL321x)Add ed25519 and c25519 algorithm and PKE_Demo_v1.1.8 for TL321x.(merge_requests/@1340, merge_requests/@1349)
* **ske**
  * (TL321x)Update v1.1.9 for SKE_Demo.(merge_requests/@1364)
  * (TL721x)SKE_Demo is changed to v1.1.9.(merge_requests/@1364)
* **rf**
  * (B91/B92/TL7518)Added "rf_set_tx_wait_time" and "rf_set_rx_wait_time" interfaces to configure tx wait time and rx wait time.(merge_requests/@1403)
  * (B91/B92/TL721x/TL321x) Adapted the fast settle mode switching feature, added the following interfaces: rf_tx_fast_settle_get_cal_val, rf_tx_fast_settle_set_cal_val, rf_rx_fast_settle_get_cal_val, and rf_rx_fast_settle_set_cal_val. Removed the global variable g_fast_settle_cal_val and introduced the global pointer variable g_fast_settle_cal_val_ptr.(merge_requests/@1416)(merge_requests/@1432)(merge_requests/@1439)
  * (TL321X) Enable software dcoc and add rf_set_rx_dcoc_cali_by_sw interfaces for customers to control the software dcoc on/off.(merge_requests/@1435)
  * (TL721X/TL321X) Add interfaces "rf_dma_chn_en" and "rf_dma_chn_dis"(merge_requests/@1483)
* **pke**
  * (TL721x)Add x25519 algorithm driver and demo.(merge_requests/@1421)
* **lpc**
  * (TL721X/TL321X) Add lpc driver and demo.(merge_requests/@1279)
* **adc**
  * (TL321x/TL721x)Add the ADC_GPIO_SAMPLE_VBAT mode to indirectly sample vbat voltage through gpio.(merge_requests/@1445)
* **calibration**
  * (TL721x) Add interface user_check_ieee_addr() to check the legitimacy of ieee address, interface user_get_otp_ieee_addr() to get the ieee address in otp, and interface user_get_ieee_addr() to get the address in flash or otp, calibration_func() add read ieee address in flash or otp function.(merge_requests/@1440)
* **otp**
  * (TL721x)Add the interface otp_get_ieee_addr().(merge_requests/@1440)
* **DUT_Demo** 
  * (B92)Add DUT_Demo and users can develop fixture test programs according to their own needs.(merge_requests/@1384)
* **EMI_BQB_DEMO**
  * (B91/B92/TL721x/TL321x) Adapted the fast settle mode switching feature.(merge_requests/@1416)(merge_requests/@1432)(merge_requests/@1439)
* **RF_DEMO**
  * (B91/B92/TL721x/TL321x) Adapted the fast settle mode switching feature.(merge_requests/@1416)(merge_requests/@1432)(merge_requests/@1439)

### Refactoring

* **usb**
  * (B91/B92/TL721X/TL321X)Add enum type-casting to GPIO pin in usb_set_pin() to prevent compilation errors.(merge_requests/@1321)
  * (B91) tinyusb port file add parameter checking.(merge_requests/@1472)
* **uart**
  * (B92)uart_get_dma_rev_data_len: Optimize the interface logic to return the dma-configured receive length when the transmit length is greater than the receive length. (merge_requests/@1338)
* **adc**
  * (TL721X/TL321X)Revert adc_input_pin_e to adc_input_pin_def_e for compatibility with B92.(merge_requests/@1339)
* **plic** 
  * (B91/B92/TL721x/TL321x)Remove the clock_32k_init and calibration interfaces from the mtime_clk_init interface and put them in the demo to be called as needed.（merge_requests/@1394）
* **rf**
  * (TL721X/TL321X)Optimized the interfaces of "rf_set_tx_wait_time" and "rf_set_rx_wait_time" and updated relevant comments.(merge_requests/@1403)
  * (B91/B92/TL721x/TL321x) Adapted the fast settle mode switching feature and updated the following interfaces: rf_set_chn, rf_rx_fast_settle_update_cal_val, rf_tx_fast_settle_update_cal_val and rf_set_rccal_cal_val(Excluding B91/B92).(merge_requests/@1416)(merge_requests/@1432)(merge_requests/@1439)
* **audio**
  * (TL721x)Adjust the audio sample rate arrays and enum, remove 8.02k sample rate.(merge_requests/@1415)
  * (TL721X)Modify reg_fifo_th_irq register bit comments.(merge_requests/@1401)
* **adc**
  * (TL721x)According to ATE Big Data, ADC_GPIO_VREF_DEFAULT_VALUE was changed from 1175 to 1220, ADC_GPIO_VREF_OFFSET_DEFAULT_VALUE was changed from 0 to 8, ADC_VBAT_VREF_DEFAULT_VALUE was changed from 1175 to 1220. ADC_VBAT_VREF_OFFSET_DEFAULT_VALUE was changed from 0 to 15 to be more in line with most chips.(merge_requests/@1445)
  * (TL321x)According to ATE Big Data, ADC_GPIO_VREF_DEFAULT_VALUE was changed from 1175 to 1202, ADC_GPIO_VREF_OFFSET_DEFAULT_VALUE was changed from 0 to 7, ADC_VBAT_VREF_DEFAULT_VALUE was changed from 1175 to 1207. ADC_VBAT_VREF_OFFSET_DEFAULT_VALUE was changed from 0 to -7, which is more in line with most chips.(merge_requests/@1445)
* **pke**  
  * (TL321X)Remove duplicate declarations, delete the pke_utility.h file.(merge_requests/@1444)
* **lib**
  * (B92)The file analog.c and the interface sys_set_dcdc_1pP4_ldo_2p0() are encapsulated into library files.(merge_requests/@1195,merge_requests/@1268)
* **gpio**
  * (B91/B92/TL721x/TL321x)add comments: Do not recommended that two or more GPIOs be set to the same interrupt source, as the interrupt is uncertain if triggered at the same time.(merge_requests/@1470)

### BREAKING CHANGES 

* **uart**
  * (TL721x/TL321x)uart_set_rx_timeout: For compatibility, change it to uart_set_rx_timeout_with_exp.(merge_requests/@1338)
* **audio**
  * (TL721X)Adjusted the parameter's position of audio_rx_dma_chain_init and audio_tx_dma_chain_init to make their function prototypes consistent with other chips.(merge_requests/@1342)
  * (B91)Fixed i2s pin definition in audio_i2s_set_pin interface. Swapped adc_dat and dac_dat, adc_lr and dac_lr.(merge_requests/@1351)
  * (TL721X)Change the name of the audio_i2s_set_mclk interface to audio_set_codec_clk_as_mclk, and the name of the audio_aclk_debug_set_mclk interface to audio_set_debug_clk_as_mclk, and add the following function to gpio_func_e function in gpio_func_e.(merge_requests/@1401)
* **spi**  
  * (TL321x)gspi_cs_pin_en: Interface formal parameter type changed from gpio_pin_e to gpio_func_pin_e.(merge_requests/@1320)
  * (TL321x)In order to keep the value of GSPI_MODULE in enumeration variable spi_sel_e consistent with other chips, GSPI_MODULE=0 is modified to GSPI_MODULE=1, involving the interface as follows:spi_hw_fsm_reset/spi_set_error_timeout/ spi_get_error_timeout_code/gspi_timeout_handler/spi_master_send_cmd/spi_write/spi_read/spi_master_write/spi_master_write_read/spi_master_write_plus/spi_master_write_repeat/spi_master_write_repeat_plus/spi_master_read_plus/spi_master_write_read_plus.(merge_requests/@1355)
* **rf**
  * (TL721X):In order to fix the issue of TX drift failure in 2M mode under high TX power, increase the preamble length of 2M mode to 7 bytes.(merge_requests/@1431)
* **sys**
  * (TL721x/TL321x)In the new version, after calling sys_init(), if you want to get the value of g_pm_status_info.mcu_status or call pm_get_reboot_event() to get related information, you won't be able to. The application layer needs to call pm_update_status_info() to obtain it. The new usage method is as follows:After calling sys_init(), call pm_update_status_info(), and you can get the value of g_pm_status_info.mcu_status. Additionally, the reboot classifications have been changed as follows:1.Two new statuses have been added to g_pm_status_info.mcu_status: MCU_HW_REBOOT_TIMER_WATCHDOG and MCU_HW_REBOOT_32K_WATCHDOG.2.The meaning of MCU_STATUS_REBOOT_BACK has changed. Previously, it included both software reboots and watchdog reboots. In the new version, MCU_STATUS_REBOOT_BACK only represents software reboots. The functions pm_get_reboot_event() and pm_get_deep_retention_flag() have been removed.(merge_requests/@1268)
* **adc**
  * (TL721x)The A2 chip changes the adc reference voltage 0p9 to 1p2 for gpio sampling, so the enumeration name is changed: ADC_VREF_0P9V->ADC_VREF_GPIO_1P2V,ADC_VREF_1P2V->ADC_VREF_VBAT_1P2V.(merge_requests/@1445)
  * (TL721x)A2 chip multi-channel sampling has the problem of inter-channel interference, so this function is not open to the public.(merge_requests/@1445)

### Performance Improvements
* **rf**
  * (TL321X)Modify the rf_set_xx_xx_mode() function configuration to improve the bandage performance of 2M phy mode.(merge_requests/@1296)
  * (TL721X)Modify the configuration of the rf_mode_init() function to improve the performance of fdev.(merge_requests/@1326)


### 版本

* SDK版本: tl_platform_sdk V3.3.0
* 此版本SDK支持 TLSR921x/TLSR951x(B91)(A0/A1/A2),TLSR922x/TLSR952x(B92)(A3/A4),TL721X(A2),TL321X(A1) 芯片。
* 硬件评估板版本
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL721X: C1T315A20
  * TL321X: C1T335A20
* 工具链版本
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc))
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL321x: gcc12(TL32 ELF MCULIB V5 GCC12.2 (riscv32-elf-gcc))

### Bug Fixes

* **aes** 
  * (B91/B92)解决了因为aes修改了e0的地址指针，导致BT通信异常的问题。(merge_requests/@1273)
* **pm** 
  * (TL721X)解决了当用户在初始化中，把PM等所有中断优先级初始化成0时，不能正常睡眠唤醒的问题。(merge_requests/@1332)
  * (TL321x)解决了deep retention模式唤醒后再进入suspend模式可能造成的RAM未完全保持问题。 (merge_requests/@1480)
* **sys** 
  * (TL721X)解决了因为晶体起振时间预留太短导致的频偏问题。(merge_requests/@1332)
* **ske** 
  * (TL321X/TL721x)解决了ske在写寄存器之前没有查看busy信号位，导致的ske计算还未完成时软件重复触发计算从而数据出错的问题。（merge_requests/@1331, merge_requests/@1340）
* **audio**
  * (B91)修复了初始化调用gpio_shutdown(GPIO_ALL)后，i2s pin输入功能无法使用问题。(merge_requests/@1351)
  * (TL721x/TL321x)修复 BUFFER_TO_LINEOUT demo 波形失真的问题。(merge_requests/@1472)
* **rf**
  * (B91/B92)修复了由于fast settle使能和退出时的错误配置，导致settle过程与预期不符，从而可能引发RF性能下降的问题。(merge_requests/@1354)
* **adc**
  * (TL721x)1.A2测试PB0 PD1 PD2三引脚采集电压性能略差于其他引脚，因此删除。2.测试发现使能dwa影响adc性能，所以不使用此特性。3.pre_scale = 1/4 在A2 上修复，已开放。(merge_requests/@1428,merge_requests/@1445)
* **clock** 
  * (B91/B92)解决PLL起振失败导致死机的问题。 PLL起振异常则重启，占用PM_ANA_REG_POWER_ON_CLR_BUF0[bit3-6]查询是否发生过PLL起振异常等导致的复位。通过接口drv_get_error_code查询异常来源，注意异常来源每次复位后会丢失，需要应用层提前读取保存。(merge_requests/@1268)(merge_requests/@1438)
* **sys** 
  * (tl721x)解决了因为efuse load未完成，导致ram限制不稳定，程序搬运出错，导致的死机隐患。(merge_requests/@1454)
* **spi**
  * (B91/B92/TL721x/TL321x)修复spi_master_write_read_full_duplex功能异常问题。 (merge_requests/@1465)

### Features

* **pm**
  * (TL721x)添加pm_set_dvdd接口以支持CORE和SRAM电压调节。(merge_requests/@1276)
* **pke**
  * (TL721x)添加ed25519算法驱动和demo。(merge_requests/@1289)
* **audio**
  * (TL721x)增加了TL721x audio dmic in i2s out的case。(merge_requests/@1345)
  * (B91)新增了audio i2sin to i2sout的用例。(merge_requests/@1351)
  * (TL721x)增加了audio_reset_audio_clk接口，用于改变codec的时钟。(merge_requests/@1418)
  * (TL321x) 添加audio相关驱动和demo.(merge_requests/@1367)。
  * (TL721x/TL321x) 添加spi_txdma_req_after_cmd_en,spi_txdma_req_after_cmd_dis接口。(merge_requests/@1472)。
* **hash**
  * (TL321x)添加HASH_Demo_v1.1.8。(merge_requests/@1349)
* **pke**
  * (TL321x)添加ed25519和c25519算法驱动以及PKE_Demo_v1.1.8。(merge_requests/@1340, merge_requests/@1349)
* **ske**
  * (TL321x)更新v1.1.9 SKE_Demo.(merge_requests/@1364)
  * (TL721x)将SKE_Demo更新到v1.1.9.(merge_requests/@1364)
* **rf**
  * (B91/B92/TL7518)增加了"rf_set_tx_wait_time" 和"rf_set_rx_wait_time"接口配置tx wait时间和rx wait时间(merge_requests/@1403)
  * (B91/B92/TL721x/TL321x)适配fast settle模式切换功能，新增接口rf_tx_fast_settle_get_cal_val、rf_tx_fast_settle_set_cal_val、rf_rx_fast_settle_get_cal_val、rf_rx_fast_settle_set_cal_val；删除全局变量g_fast_settle_cal_val，新增全局指针变量g_fast_settle_cal_val_ptr。(merge_requests/@1416)(merge_requests/@1432)(merge_requests/@1439)
  * (TL321X)使能软件dcoc并添加rf_set_rx_dcoc_cali_by_sw接口供客户控制软件dcoc开关。(merge_requests/@1435)
  * (TL721X/TL321X)增加了"rf_dma_chn_en" 和 "rf_dma_chn_dis"接口(merge_requests/@1483)
* **pke**
  * (TL721x)添加ed25519算法驱动和demo。(merge_requests/@1421)
* **lpc**
  * (TL721X/TL321X) 添加LPC相关驱动和demo。(merge_requests/@1279)
* **adc**
  * (TL321x/TL721x)增加ADC_GPIO_SAMPLE_VBAT模式通过gpio间接采样vbat电压。(merge_requests/@1445)
* **calibration**
  * (TL721x)添加检查ieee地址合法性接口user_check_ieee_addr()，获取otp中的ieee地址接口user_get_otp_ieee_addr()和获取flash或otp地址的接口user_get_ieee_addr()，calibration_func()添加读flash或otp中ieee地址功能。(merge_requests/@1440)
* **otp**
  * (TL721x)添加接口otp_get_ieee_addr()。(merge_requests/@1440)
* **DUT_Demo** 
  * (B92)新增DUT_Demo并且用户可根据自身需要开发夹具测试程序。(merge_requests/@1384) 
* **EMI_BQB_DEMO**
  * (B91/B92/TL721x/TL321x)fast settle 适配模式切换功能。(merge_requests/@1416)(merge_requests/@1432)(merge_requests/@1439)
* **RF_DEMO**
  * (B91/B92/TL721x/TL321x)fast settle 适配模式切换功能。(merge_requests/@1416)(merge_requests/@1432)(merge_requests/@1439)

### Refactoring

* **usb**
  * (B91/B92/TL721X/TL321X)在usb_set_pin()中增加GPIO pin的枚举类型转换防止编译报错。(merge_requests/@1321)
  * (B91) tinyusb 移植文件添加参数检查。(merge_requests/@1472)
* **uart**
  * (B92)uart_get_dma_rev_data_len: 优化接口逻辑，当发送长度大于接收长度时，则返回dma配置的接受长度。(merge_requests/@1338)
* **adc**
  * (TL721X/TL321X)将 adc_input_pin_e 恢复为 adc_input_pin_def_e，以便与 B92 兼容。(merge_requests/@1339)
* **plic** 
  * (B91/B92/TL721x/TL321x)将mtime_clk_init接口中的clock_32k_init和clock_cal接口移除，放到demo按需要调用。（merge_requests/@1394）
* **rf**
  * (TL721X/TL321X)优化了"rf_set_tx_wait_time"和"rf_set_rx_wait_time"接口并更新了相关注释(merge_requests/@1403)
  * (B91/B92/TL721x/TL321x)适配fast settle模式切换功能，更新接口rf_set_chn、rf_rx_fast_settle_update_cal_val、rf_tx_fast_settle_update_cal_val、rf_set_rccal_cal_val(B91/TLSR922x/TLSR952x除外)。(merge_requests/@1416)(merge_requests/@1432)(merge_requests/@1439)
* **audio**
  * (TL721x)调整audio采样率数组和枚举，删除了8.02k采样率。(merge_requests/@1415)
  * (TL721X)修改reg_fifo_th_irq寄存器bit位注释。(merge_requests/@1401)
* **adc**
  * (TL721x)根据ATE大数据统计，ADC_GPIO_VREF_DEFAULT_VALUE由1175改为1220，ADC_GPIO_VREF_OFFSET_DEFAULT_VALUE由0改为8，ADC_VBAT_VREF_DEFAULT_VALUE由1175改为1220，ADC_VBAT_VREF_OFFSET_DEFAULT_VALUE由0改为15，更符合大多数芯片的要求。(merge_requests/@1445)
  * (TL321x)根据ATE大数据统计，ADC_GPIO_VREF_DEFAULT_VALUE由1175改为1202，ADC_GPIO_VREF_OFFSET_DEFAULT_VALUE由0改为7，ADC_VBAT_VREF_DEFAULT_VALUE由1175改为1207，ADC_VBAT_VREF_OFFSET_DEFAULT_VALUE由0改为-7，更符合大多数芯片的要求。(merge_requests/@1445)
* **pke**  
  * (TL321X)去掉重复的声明，删掉pke_utility.h文件。(merge_requests/@1444)
* **lib**
  * (B92)文件analog.c和接口sys_set_dcdc_1pP4_ldo_2p0()封装成库文件。(merge_requests/@1195,merge_requests/@1268)
* **gpio**
  * (B91/B92/TL721x/TL321x)添加注释: 不推荐两个或多个GPIO设置成同一种中断源，如果同时触发了中断，中断的情况是不确定的。(merge_requests/@1470)

### BREAKING CHANGES 

* **uart**
  * (TL721x/TL321x)uart_set_rx_timeout: 为了兼容,将其改为uart_set_rx_timeout_with_exp。(merge_requests/@1338)
* **audio**
  * (TL721X)调整了audio_rx_dma_chain_init和audio_tx_dma_chain_init的参数位置，使其函数原型与其他芯片一致。(merge_requests/@1342)
  * (B91)在audio_i2s_set_pin接口中，修正了i2s pin定义，互换了adc_dat和dac_dat，adc_lr和dac_lr。（merge_requests/@1351）
  * (TL721X)将audio_i2s_set_mclk接口名称修改为audio_set_codec_clk_as_mclk，将audio_aclk_debug_set_mclk接口名称修改为audio_set_debug_clk_as_mclk， 并在gpio_func_e添加相应的function 。(merge_requests/@1401)
* **spi**  
  * (TL321x)gspi_cs_pin_en: 接口形参类型修改，从gpio_pin_e类型修改为gpio_func_pin_e类型 。(merge_requests/@1320)
  * (TL321x) 为了枚举变量spi_sel_e中 GSPI_MODULE的和其他芯片保持一致，将GSPI_MODULE=0修改成GSPI_MODULE=1，相应的修改涉及如下接口：spi_hw_fsm_reset/spi_set_error_timeout/spi_get_error_timeout_code/gspi_timeout_handler/spi_master_send_cmd/spi_write/spi_read/spi_master_write/spi_master_write_read/spi_master_write_plus/spi_master_write_repeat/spi_master_write_repeat_plus/ spi_master_read_plus/spi_master_write_read_plus。(merge_requests/@1355)
* **rf**
  * (TL721X):为修复高 tx power下 2M 模式 tx drift 测试failed 问题,将2M模式的preamble length增加到7byte(merge_requests/@1431)
* **sys**
  * (TL721x/TL321x)新的版本调用sys_init()之后，如果想要获取g_pm_status_info.mcu_status的值，或者调用pm_get_reboot_event（）获取相关信息，获取不到了。需要应用层自己调用pm_update_status_info()获取。新的使用方法如下：调用sys_init()后再调用pm_update_status_info()，即可获得g_pm_status_info.mcu_status的值。同时，之前的reboot分类也做了如下变更：1.g_pm_status_info.mcu_status新增两个状态：MCU_HW_REBOOT_TIMER_WATCHDOG 、MCU_HW_REBOOT_32K_WATCHDOG2.MCU_STATUS_REBOOT_BACK的含义和以前不一样了，以前是包含软件重启和watchdog重启。现在的版本MCU_STATUS_REBOOT_BACK仅仅代表软件重启。删除了pm_get_reboot_event()/pm_get_deep_retention_flag()函数。(merge_requests/@1268)
* **adc**
  * (TL721x)A2芯片将adc的参考电压0p9档位修改为专供gpio采样使用的1p2档位,所以将枚举名进行修改：ADC_VREF_0P9V->ADC_VREF_GPIO_1P2V,ADC_VREF_1P2V->ADC_VREF_VBAT_1P2V。(merge_requests/@1445)
  * (TL721x)A2芯片多通道采样存在通道间干扰的问题，所以不对外开放此功能(merge_requests/@1445)

### Performance Improvements

* **rf**
  * (TL321X)修改rf_set_xx_xx_mode()函数的配置以提升2M phy下模式的bandage性能。(merge_requests/@1296)
  * (TL721x)修改 rf_mode_init()函数的配置，以提高 fdev 的性能。（merge_requests/@1326）

---
## V3.2.1

### Version

* SDK version: tl_platform_sdk V3.2.1
* Chip version
  * TLSR921x/TLSR951x(B91) (A0/A1/A2), TLSR922x/TLSR952x(B92) (A3/A4), TL721X (A1), TL321X (A1)
* Hardware EVK Version
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL721X: C1T315A20
  * TL321X: C1T335A20
* Toolchain version
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc))
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL321x: gcc12(TL32 ELF MCULIB V5 GCC12.2 (riscv32-elf-gcc))

### Bug Fixes

* **calibration**
  * (B91/B92/TL721X/TL321X) Modified the logic of judging frequency_offset_value in user_calib_freq_offset interface to ensure that it is consistent with the logic of RF frequency calibration value written to flash by the chip fixture frequency calibration value, in order to solve the problem that the chip fixture frequency calibration value does not take effect. This issue affects all SDKs and applications that require RF frequency calibration.

### BREAKING CHANGES

* N/A
  
### Features

* N/A

### Refactoring

* N/A

### Performance Improvements

* N/A

### 版本

* SDK版本: tl_platform_sdk V3.2.1
* 芯片版本
  * TLSR921x/TLSR951x(B91) (A0/A1/A2), TLSR922x/TLSR952x(B92) (A3/A4), TL721X (A1), TL321X (A1)
* 硬件评估板版本
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL721X: C1T315A20
  * TL321X: C1T335A20
* 工具链版本
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc))
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL321x: gcc12(TL32 ELF MCULIB V5 GCC12.2 (riscv32-elf-gcc))

### Bug Fixes

* **calibration**
  * (B91/B92/TL721X/TL321X) 修改了user_calib_freq_offset接口中判断frequency_offset_value的逻辑，使其保证和芯片夹具频偏校准值写入flash中的RF频偏校准值逻辑一致，以解决芯片夹具频偏校准值不生效的问题。此问题影响所有需要进行RF频偏校准的SDK和应用。

### BREAKING CHANGES

* N/A

### Features

* N/A

### Refactoring

* N/A

### Performance Improvements

* N/A

---

## V3.2.0

### Version

* SDK version: tl_platform_sdk V3.2.0
* Chip version
  * TLSR921x/TLSR951x(B91) (A0/A1/A2), TLSR922x/TLSR952x(B92) (A3/A4), TL721X (A1), TL321X (A1)
* Hardware EVK Version
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL721X: C1T315A20
  * TL321X: C1T335A20
* Toolchain version
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc))
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL321x: gcc12(TL32 ELF MCULIB V5 GCC12.2 (riscv32-elf-gcc))

### Note
* (B92/TL721x/TL321x) Update toolchains from V5.3.0 to V5.3.x(merge_requests/@1175)
* (B91/B92/TL721X/TL321X) Add usb_set_pin() interface, in USB application can choose to enable or disable dp_through_swire function, for compatibility usb_set_pin_en() is defined as usb_set_pin(1) and comments were added to cstartup.S.(merge_requests/@1249)

### BREAKING CHANGES

* **sys**
  * (TL321X)Add power_mode parameter into sys_init(A0 version only support LDO, A1 version support both LDO and DCDC_LDO) and update sys_init to adapt the chip A1 version.(merge_requests/@1218)
  * (TL721x/TL321x)In the new version, after calling sys_init(), if you want to get the value of g_pm_status_info.mcu_status or call pm_get_reboot_event() to get related information, you won't be able to. The application layer needs to call pm_update_status_info() to obtain it. The new usage method is as follows:After calling sys_init(), call pm_update_status_info(), and you can get the value of g_pm_status_info.mcu_status and call pm_get_sw_reboot_event to check the reason for the software reboot.Additionally, the reboot classifications have been changed as follows:1.Two new statuses have been added to g_pm_status_info.mcu_status: MCU_HW_REBOOT_TIMER_WATCHDOG and MCU_HW_REBOOT_32K_WATCHDOG.2.The meaning of MCU_STATUS_REBOOT_BACK has changed. Previously, it included both software reboots and watchdog reboots. In the new version, MCU_STATUS_REBOOT_BACK only represents software reboots. If you want to know the specific reason for a software reboot, you can call pm_get_sw_reboot_event to check. The functions pm_get_reboot_event() and pm_get_deep_retention_flag() have been removed.(merge_requests/@1195,merge_requests/@1213)
  * (TL721x/TL321x)Previously, the reasons for software reboots could coexist in multiple situations. To save register bits for future expansion, the new version only saves the reason for the most recent software reboot. Therefore, if you want to save all software reboot reasons, the upper application needs to save them after each initialization to prevent losing the history of reboot reasons.(merge_requests/@1195,merge_requests/@1213)
  * (TL721x/TL321x)Function name changes:sys_set_power_mode -> pm_set_power_mode, sys_set_vbat_type -> pm_set_vbat_type.(merge_requests/@1195,merge_requests/@1213)
* **dma**
  * (B92/TL321x/TL721x) Change the interface for setting the interrupt mode of linked list DMA from dma_set_llp_int_mode to dma_set_llp_irq_mode, and unify the enumeration type of the interrupt mode to dma_llp_irq_mode_e.(merge_requests/@1229)
* **audio**
  * (B92) Change audio_set_i2s_align_en,audio_set_i2s_align_dis interface name to audio_i2s_align_en,audio_i2s_align_dis.(merge_requests/@1144).
* **emi**
  * (B91/B92/TL721X/TL321X)Modify the emi. c rf_comtinue_made_run interface to add configurable packet data types and adjust the correspondence between command values and data types from (0: pbrs9 1: 0xf0 2:0x55) to (0: pbrs9 1: 0x0f 2:0x55 3: 0xaa 4:0xf0 5:0x00 6:0xff)(merge_requests/@1247)
  * (B91/B92/TL721X/TL321X)Renaming the original supported mode of the rf_mode parameter of the functions rf_emi_tx_continue_update_data rf_emi_rx_setup rf_emi_tx_burst_loop and rf_emi_tx_burst_setup RF_MODE_BLE_2M to RF_MODE_BLE_2M_NO_PN (the new name is closer to its mode)(merge_requests/@1247)
* **adc**
  * (TL721x/TL321x)ADC DMA mode is optimized from round-robin mode to DMA interrupt mode to read data, which improves the efficiency of code running, and at the same time rename adc_get_sample_status_dma()/adc_clr_sample_status_dma()/adc_set_dma_trig_num() to adc_get_irq_status_dma()/adc_clr _irq_status_dma()/adc_set_rx_fifo_trig_cnt(), deleted adc_get_code_dma().(merge_requests/@1246)

### Features

* **Secure_Boot_Demo**
  * (TL721x/TL321x) Add Secure_Boot_Demo, compile the demo to generate runtime descriptors, etc. bin.(merge_requests/@1184)
* **Toolchain**
  * (B91/B92/TL321x/TL721x):In order to support open source toolchains compilation (if using an open source toolchain, this macro 'STD_GCC' needs to be opened, and currently support Zephyr toolchain compilation), the following modifications are made:
    1. Use assembler language to implement interfaces for reading and writing CSR registers, without using the functions in nds_intrinsic.h (which is a header file in the Andes toolchain);
    2. Add a new file core_reg.h and copy CSR registers from nds_intrinsic.h to core_reg.h.(merge_requests/@1181)
* **Trap**
  * (B91/B92/TL321x/TL721x)Add new interfaces plic_irqs_preprocess_for_wfi() and plic_irqs_postprocess_for_wfi() to configure the interrupts related to entering and exiting WFI mode, respectively, and provide sample code(merge_requests/@1186).
* **efuse**
  * (B92):Added efuse_get_chip_status interface to read the status of JTAG, SWS, and boot mode.(merge_requests/@1223)
  * (TL321x) Added efuse_get_chip_id interface.(merge_requests/@1075)
* **IR_LEARN_Demo**
  * (TL721x/TL321x) Add IR_LEARN_Demo and driver files.(merge_requests/@1214).
* **audio**
  * (TL721x) Adding audio related drivers and demos.(merge_requests/@1144)。
* **USB Demo**
  * (B91/B92/TL321x/TL721x) added print demo into USB_Demo.(merge_requests/@1230)
* **link**
  * (TL721x/TL321x)Add flash code segment for link and _attribute_flash_code_sec_noinline_ into compiler.h.(merge_requests/@1243)
  * (B91/B92/TL721X/TL321X)Added the rf_certification_cfg data segment for rf certification related configuration.(merge_requests/@1175)
* **common**
  * (B91/B92/TL721x/TL321X):To prevent power leakage, add gpio_shutdown(GPIO_ALL) to platform_init() to configure all GPIOs (except SWS and MSPI) to a high resistance state.(merge_requests/@1226)
* **Jtag**
  * (B92/TL321x/TL721x): Add jtag configuration interface jtag_sdp_set_pin(), two-wire and four-wire enable interfaces jtag_set_pin_en() and sdp_set_pin_en().(merge_requests/@1226)
* **emi**
  * (B91/B92/TL721X/TL321X)Added rf_phy_test_prbs15() interface for generating prbs15 type data(merge_requests/@1247)
* **calibration**
  * (TL721X/TL321X)Added calibration_func(),user_calib_freq_offset() calibration interface.(merge_requests/@1247)
* **rf**
  * (B91/B92/TL721X/TL321X)Add rf_set_power_level_singletone interface, remove rf_set_power_level_index_singletone interface from emi.c(merge_requests/@1247)
* **S**
  * (B91/B92/TL721X/TL321X)Added the starting address 0x10 related to RF_Certification configuration and defined the starting address of _RF_CCERTIFICATION_CFG_LMA_START(merge_requests/@1175)
* **adc**
  * (TL721x/TL321x):add adc_start_sample_nodma() , adc_stop_sample_nodma(), adc_get_irq_status(), adc_clr_irq_status() and adc_set_scan_chn_dis().(merge_requests/@1246)

### Bug Fixes

* **flash**
  * (TL721x)Fix flash default protected area(Changed from unprotected to protect half of the flash area).(merge_requests/@1188)
* **rf**
  * (TL321x)Fix rf_power_level_index_e enumeration value error problem.(merge_requests/@1194)
  * (TL721x/TL321x)Due to the removal of reg_bb_dma_rx_rptr, the interface rf_get_rx_packet_addr in rf_common.c has been updated to replace reg_bb_dma_rx_rptr with reg_rf_dma_rx_rptr.(merge_requests/@1207)
  * (TL721x/TL321x)Fixed the issue of inaccurate RSSI values obtained by RF.(merge_requests/@1261)
* **pm**
  * (B91/B92/TL721x/TL321x)Fixed an issue where calling function pm_set_vbat_type or sys_init to modify parameter vbat_v failed. (This is only a problem when changing VBAT_MAX_VALUE_LESS_THAN_3V6 to VBAT_MAX_VALUE_GREATER_THAN_3V6)(merge_requests/@1195,merge_requests/@1213)
* **dma** 
  * (TL721x/TL321x)Due to invalid or duplicate definitions, the following interfaces have been deleted: In dma_reg.h: reg_dma_rx_wptr, reg_dma_tx_wptr, reg_dma_rx_rptr, reg_dma_tx_rptr. In rf_reg.h: reg_bb_dma_rx_wptr, reg_bb_dma_tx_wptr, reg_bb_dma_rx_rptr, reg_bb_dma_tx_rptr. Users should now use the following register definitions: reg_rf_dma_rx_wptr, reg_rf_dma_rx_rptr, reg_rf_dma_tx_rptr, reg_rf_dma_tx_wptr. (merge_requests/@1207)(merge_requests/@1235)
* **spi**
  * (B92/TL721x/TL321x) Change the type of word_len in the spi_write/spi_read interface from unsigned char to unsigned int.(merge_requests/@1144).
* **gpio**
  * (TL721x/TL321X)Fix the problem of not setting gpio to low level in gpio_init(), preventing that gpio cannot be initialized to low level after calling gpio_init().(merge_requests/@1226)  
 * **gpio**
  * (B91)Fix the problem of no initialization PF group (MSPI) in gpio_init() to prevent the MSPI port from not being initialized after calling gpio_init().(merge_requests/@1226)  
* **Jtag**
  * (B91): The jtag two-wire and four-wire enable interfaces jtag_set_pin_en() and sdp_set_pin_en() add analog pull-ups and drop-downs to prevent the jtag hardware from being abnormal when not connected.(merge_requests/@1226)
* **usb**
  * (TL321X)Fix the problem of setting usbhw_enable_hw_feature() would clear other features exceptionally.(merge_requests/@1249)
* **adc**
  * (TL721x/TL321x):adc_get_code() is changed from reading analog registers to reading adc rx fifo to prevent repeated fetching of the same code in multiple consecutive calls to adc_get_code().(merge_requests/@1246)
* **adc**
  * (TL721x/TL321x): Modify the sample cycle configuration for each sampling frequency, and delay 30us after adc_power_on() to wait for adc to stabilize, fix the problem of the first code exception after adc_power_on().(merge_requests/@1246)
* **flash**
  * (B91/B92/TL721X/TL321X):Add macro in platform_init() not to add protection to the flash of the chip running ram bin to prevent the chip with no flash on board from getting stuck.(merge_requests/@1255)
* **uart**
  * (TL721X/TL321X):Fixed dma uart rx data loss issue by changing the length parameter passed to uart_receive_dma to the maximum value that can be received.(merge_requests/@1257)

### Refactoring

* **trap**
  * (B91/B92/TL721X/TL321X) Define the trap_entry function as a weak function so that applications can reimplement it.(merge_requests/@1212).
* **ADC**
  * (B91/B92/TL721X/TL321X)The ADC temperature detection function is an internal test function, not opened to the public, and the function is disabled by default.(merge_requests/@1227)
* **pm**
  * (TL721x/TL321x)Encapsulated clock.c, stimer.c, mspi.c, and core.c into library files.(merge_requests/@1195,merge_requests/@1213)
  * (TL721X)Modify the PM-related interfaces to use the O2 optimization option.(merge_requests/@1238)
* **usb**
  * (TL721x/TL321x)Remove unused header file (wchar.h) from usbhw.c. (merge_requests/@1237)
* **calibration**
  * (B91/B92)Add a range limit of frequency_offset_value to the user_calib_freq_offset interface(merge_requests/@1247)
* **rf**
  * (TL721x/TL321x)the function rf_clr_dig_logic_state and rf_reset_register_value have been updated with the _attribute_ram_code_sec_noinline_ attribute. The function rf_dma_reset has been updated to static _always_inline.(merge_requests/@1251)

### Performance Improvements

* **clock**
  * (TL721x/TL321x)To save power, the 24M RC and PLL are turned off separately when not in use.(merge_requests/@1195,merge_requests/@1213)
* **S**
  * (TL721x/TL321x)To save power, the GPIO input functionality is turned off during initialization.(merge_requests/@1195,merge_requests/@1213)
* **rf**
  * (TL721x)Add configuration related to optimising TX power consumption inside rf_mode_init().(merge_requests/@1234)
  * (TL321x):Optimise power consumption in tx vant mode, increase vant maximum output power, 
  and update the rf_power_level_list table with the latest driver configuration.
  (merge_requests/@1213,merge_requests/@1234)
  * (TL321x): optimise RX sensitivity performance, add rf_rx_performance_mode interface and rf_rx_performance_e to select RX sensitivity configurations, default configuration is RF_RX_LOW_POWER; select RF_RX_HIGH_PERFORMANCE to increase the performance by 1dbm, but it will increase the RX power consumption.(merge_requests/@1213,merge_requests/@1234,merge_requests/@1265)
  * (TL721x/TL321x)Improve BLE500K and BLE125K per floor performance.(merge_requests/@1232)(merge_requests/@1260)
  
### 版本

* SDK版本: tl_platform_sdk V3.2.0
* 芯片版本
  * TLSR921x/TLSR951x(B91) (A0/A1/A2), TLSR922x/TLSR952x(B92) (A3/A4), TL721X (A1), TL321X (A1)
* 硬件评估板版本
  * TLSR951x(B91): C1T213A20
  * TLSR952x(B92): C1T266A20
  * TL721X: C1T315A20
  * TL321X: C1T335A20
* 工具链版本
  - TLSR921x/TLSR951x(B91): gcc7(TL32 ELF MCULIB V5F GCC7.4 (riscv32-elf-gcc))
  - TLSR922x/TLSR952x(B92): gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL721x: gcc12(TL32 ELF MCULIB V5F GCC12.2 (riscv32-elf-gcc))
  - TL321x: gcc12(TL32 ELF MCULIB V5 GCC12.2 (riscv32-elf-gcc))

### Note
* (B92/TL721x/TL321x)编译工具链从V5.3.0升级为V5.3.x。(merge_requests/@1175)
* (B91/B92/TL721X/TL321X) 新增usb_set_pin()接口，在USB应用中可以选择使能或不使能dp_through_swire功能，为了兼容性usb_set_pin_en()定义为 usb_set_pin(1)，并在cstartup.S 添加相应注释。(merge_requests/@1249)

### BREAKING CHANGES 

* **sys**
  * (TL321X)sys_init新增power_mode参数（A0只支持LDO模式，A1支持LDO和DCDC_LDO）同时更新sys_init内容以适配A1芯片。(merge_requests/@1218)
  * (TL721x/TL321x)新的版本调用sys_init()之后，如果想要获取g_pm_status_info.mcu_status的值，或者调用pm_get_reboot_event（）获取相关信息，获取不到了。需要应用层自己调用pm_update_status_info()获取。新的使用方法如下：调用sys_init()后再调用pm_update_status_info()，即可获得g_pm_status_info.mcu_status的值并且可以调用pm_get_sw_reboot_event查看软件重启原因。同时，之前的reboot分类也做了如下变更：1.g_pm_status_info.mcu_status新增两个状态：MCU_HW_REBOOT_TIMER_WATCHDOG 、MCU_HW_REBOOT_32K_WATCHDOG2.MCU_STATUS_REBOOT_BACK的含义和以前不一样了，以前是包含软件重启和watchdog重启。现在的版本MCU_STATUS_REBOOT_BACK仅仅代表软件重启，如果想要知道软件重启的具体原因，可以调用pm_get_sw_reboot_event进行查看。删除了pm_get_reboot_event()/pm_get_deep_retention_flag()函数。(merge_requests/@1195,merge_requests/@1213)
  * (TL721x/TL321x)之前的软件reboot原因，可以多种情况共存，为了节省寄存器bit以便将来扩展使用，现在的版本只会保存最新一次软件reboot的原因。所以如果想要保存所有软件reboot的原因的话，上层应用需要每次初始化后自行保存，以防看不到历史的reboot原因。(merge_requests/@1195,merge_requests/@1213)
  * (TL721x/TL321x)函数名字变更：sys_set_power_mode->pm_set_power_mode，sys_set_vbat_type->pm_set_vbat_type。(merge_requests/@1195,merge_requests/@1213)
* **dma**
  * (B92/TL321x/TL721x)设置链表DMA的中断模式的接口由dma_set_llp_int_mode改成dma_set_llp_irq_mode, 将中断模式的枚举类型统一为dma_llp_irq_mode_e。(merge_requests/@1229)
* **dma**
  * (B92/TL721x/TL321x) 将dma_set_spi_burst_size接口名称修改为dma_set_burst_size。(merge_requests/@1144).
* **audio**
  * (B92) 将audio_set_i2s_align_en,audio_set_i2s_align_dis接口名称修改为audio_i2s_align_en,audio_i2s_align_dis。(merge_requests/@1144).
* **emi**
  * (B91/B92/TL721X/TL321X)修改emi.c rf_continue_mode_run 接口，增加了可配置发包数据类型，调整命令值与数据类型的对应关系，由（0:pbrs9 1:0xf0 2:0x55）调整为（0:pbrs9 1:0x0f 2:0x55 3:0xaa 4:0xf0 5:0x00 6:0xff）(merge_requests/@1247)
  * (B91/B92/TL721X/TL321X)将 rf_emi_tx_continue_update_data,rf_emi_rx_setup,rf_emi_tx_burst_loop,rf_emi_tx_burst_setup函数的rf_mode参数的原支持模式RF_MODE_BLE_2M更名为RF_MODE_BLE_2M_NO_PN（新名字更贴近其模式）(merge_requests/@1247)
* **adc**
  * (TL721x/TL321x)ADC DMA模式从轮巡方式优化成DMA中断方式读取数据，提高代码运行效率，同时将adc_get_sample_status_dma()/adc_clr_sample_status_dma()/adc_set_dma_trig_num()改名为adc_get_irq_status_dma()/adc_clr_irq_status_dma()/adc_set_rx_fifo_trig_cnt(),删除了adc_get_code_dma()。(merge_requests/@1246)

### Features

* **Secure_Boot_Demo**
  * (TL721x/TL321x) 添加Secure_Boot_Demo, 编译demo生成运行描述符等bin.(merge_requests/@1184)
* **Toolchain**
  * (B91/B92/TL321x/TL721x):为了支持开源工具链编译(若使用开源工具链，需要打开这个宏'STD_GCC'，目前支持Zephyr工具链编译)，做如下修改：
    1. 使用汇编语言实现CSR寄存器的读写等接口，不使用nds_intrinsic.h内的函数(这是一个在Andes工具链里的头文件)；
    2. 添加一个新文件core_reg.h, 将nds_intrinsic.h里面CSR寄存器拷贝到core_reg.h。(merge_requests/@1181)
* **Trap**
  * (B91/B92/TL321x/TL721x)新增接口 plic_irqs_preprocess_for_wfi() 和 plic_irqs_postprocess_for_wfi() ，分别用于配置进入和退出 WFI 模式的相关中断并提供示例代码(merge_requests/@1186)。
* **efuse**
  * (B92):增加efuse_get_chip_status接口，用于读取JTAG、SWS 和启动模式的状态。(merge_requests/@1223)
  * (TL321x) 增加efuse_get_chip_id接口。(merge_requests/@1075)
* **IR_LEARN_Demo**
  * (TL721x/TL321x) 新增IR_LEARN_Demo和driver files.(merge_requests/@1214)。
* **audio**
  * (TL721x) 添加audio相关驱动和demo.(merge_requests/@1144)。
* **USB Demo**
  * (B91/B92/TL321x/TL721x)在USB_Demo中添加print demo。(merge_requests/@1230)
* **link**
  * (TL721X/TL321X)link文件中新增flash_code段,complier.h中新增_attribute_flash_code_sec_noinline_(merge_requests/@1243)
  * (B91/B92/TL721X/TL321X)添加rf_certification_cfg段，用于rf certification的相关配置(merge_requests/@1175)
* **common**
  * (B91/B92/TL721x/TL321X)为防止漏电，在platform_init()中添加gpio_shutdown(GPIO_ALL)将所有gpio（除SWS和MSPI外）配置为高阻态。(merge_requests/@1226)
* **Jtag**
  * (B92/TL321x/TL721x)添加jtag配置接口jtag_sdp_set_pin()，两线和四线使能接口jtag_set_pin_en()和sdp_set_pin_en()。(merge_requests/@1226)
* **emi**
  * (B91/B92/TL721X/TL321X)新增rf_phy_test_prbs15()接口用于生成prbs15类型数据(merge_requests/@1247)
* **calibration**
  * (TL721X/TL321X)新增calibration_func(),user_calib_freq_offset()校准接口(merge_requests/@1247)
* **rf**
   * (B91/B92/TL721X/TL321X)新增rf_set_power_level_singletone接口，删除emi.c 中的rf_set_power_level_index_singletone接口(merge_requests/@1247)
* **S**
  * (B91/B92/TL721X/TL321X)添加RF_Certification配置相关的起始地址 0x10 并定义 RF_Certification 配置的起始地址 _RF_CERTIFICATION_CFG_ADDR_OFFSET(merge_requests/@1175)
* **adc**
  * (TL721x/TL321x):添加adc_start_sample_nodma(), adc_stop_sample_nodma(), adc_get_irq_status(),adc_clr_irq_status()和adc_set_scan_chn_dis().(merge_requests/@1246)  
### Bug Fixes

* **flash**
  * (TL721x)修复flash默认保护区域（从无保护改为保护flash的一半区域）。(merge_requests/@1188)
* **rf**
  * (TL321x)修复 rf_power_level_index_e 枚举值错误问题。(merge_requests/@1194)
  * (TL721x/TL321x)由于删除了 reg_bb_dma_rx_rptr，在 rf_common.c 中，接口 rf_get_rx_packet_addr 中的 reg_bb_dma_rx_rptr 已替换为 reg_rf_dma_rx_rptr。(merge_requests/@1207)
  * (TL721x/TL321x)修复了RF获取RSSI值不准的问题(merge_requests/@1261)
* **pm**
  * (B91/B92/TL721x/TL321x)解决了调用函数pm_set_vbat_type或者sys_init修改参数vbat_v不成功的问题。（仅仅当将VBAT_MAX_VALUE_LESS_THAN_3V6修改为VBAT_MAX_VALUE_GREATER_THAN_3V6会有问题）(merge_requests/@1195,merge_requests/@1213)
* **dma** 
  * (TL721x/TL321x)由于定义无效或重复，删除了以下寄存器定义：dma_reg.h中reg_dma_rx_wptr、reg_dma_tx_wptr、reg_dma_rx_rptr、reg_dma_tx_rptr；rf_reg.h中reg_bb_dma_rx_wptr、reg_bb_dma_tx_wptr、reg_bb_dma_rx_rptr、reg_bb_dma_tx_rptr;用户请使用如下寄存器定义：reg_rf_dma_rx_wptr、reg_rf_dma_rx_rptr、reg_rf_dma_tx_rptr、reg_rf_dma_tx_wptr。(merge_requests/@1207)(merge_requests/@1235)
* **spi**
  * (B92/TL721x/TL321x) 将spi_write/spi_read接口中的word_len类型从unsigned char修改为unsigned int。(merge_requests/@1144).
* **gpio**
  * (TL721x/TL321X)修复gpio_init()中无法设置gpio为低电平的问题，防止调用gpio_init()后不能将gpio初始化为低电平。(merge_requests/@1226)  
 * **gpio**
  * (B91)修复gpio_init()中无法初始化PF组(MSPI)的问题，防止调用gpio_init()后不能初始化MSPI口。(merge_requests/@1226)  
* **Jtag**
  * (B91)jtag两线和四线使能接口jtag_set_pin_en()和sdp_set_pin_en()添加模拟上下拉，防止jtag硬件在未连接时出现异常。(merge_requests/@1226)  
* **usb**
  * (TL321X)修复了设置usbhw_enable_hw_feature()时会将其他feature异常清除的问题.(merge_requests/@1249)
* **adc**
  * (TL721x/TL321x): adc_get_code()由读模拟寄存器方式改为读adc rx fifo方式，防止连续多次调用adc_get_code()时重复取的是同一个code。(merge_requests/@1246)
* **adc**
  * (TL721x/TL321x):修改各个采样频率的sample cycle配置，且在adc_power_on()后delay 30us 等待adc稳定，修复adc_power_on()后第一个code异常的问题。(merge_requests/@1246)
* **flash**
  * (B91/B92/TL721X/TL321X):在platform_init()中添加宏不对跑ram bin的芯片的flash加保护，防止无搭载flash的芯片卡死。(merge_requests/@1255)
* **uart**
  * (TL721X/TL321X):修复了dma uart rx数据丢失问题,将传递给uart_receive_dma的长度参数修改为可以接收到的最大值。(merge_requests/@1257)

### Refactoring

* **trap**
  * (B91/B92/TL721X/TL321X) 将 trap_entry 函数定义为弱函数，以便应用程序重新可以实现该函数。(merge_requests/@1212).
* **ADC**
  * (B91/B92/TL721X/TL321X)ADC温度检测功能属于内部测试功能，不对外开放，默认禁用该功能。(merge_requests/@1227)
* **pm**
  * (TL721x/TL321x)clock.c stimer.c mspi.c core.c 封装成库文件。(merge_requests/@1195,merge_requests/@1213)
  * (TL721X)修改PM相关的接口都使用O2优化选项。(merge_requests/@1238)
* **usb**
  * (TL721x/TL321x)删除 usbhw.c 中未使用的头文件 wchar.h。(merge_requests/@1237)
* **calibration**
  *  (B91/B92)给user_calib_freq_offset接口添加frequency_offset_value范围限制(merge_requests/@1247)
* **rf**
  * (TL721x/TL321x)函数rf_clr_dig_logic_state、rf_reset_register_value类型修改为_attribute_ram_code_sec_noinline_；函数rf_dma_reset类型修改为static _always_inline。(merge_requests/@1251)

### Performance Improvements

* **clock**
  * (TL721x/TL321x)为了节省功耗，在不使用24M RC和PLL的时候，分别关闭24M RC/PLL。(merge_requests/@1195,merge_requests/@1213)
* **S**
  * (TL721x/TL321x)为了节省功耗，初始化时关掉gpio输入功能。(merge_requests/@1195,merge_requests/@1213)
* **rf**
  * (TL721x)rf_mode_init()内部添加优化TX功耗的相关配置，并根据最新的驱动配置更新rf_power_Level_list表。(merge_requests/@1234)
  * (TL321x)优化 tx vant 模式下的功耗，提高 vant 最大输出功率，并根据最新的驱动配置更新rf_power_Level_list表(merge_requests/@1213,merge_requests/@1234)
  * (TL321x)优化RX sensitivity 性能，添加rf_rx_performance_mode接口及rf_rx_performance_e选择RX灵敏度配置，默认配置为RF_RX_LOW_POWER；选择RF_RX_HIGH_PERFORMANCE性能会提升1dbm,但会增加RX功耗(merge_requests/@1213,merge_requests/@1234,merge_requests/@1265)
  * (TL721x/TL321x)提升 BLE500K 和 BLE125K per floor 性能。(merge_requests/@1232)(merge_requests/@1260)
  
---

## V3.1.0

### Version

* SDK version: tl_platform_sdk V3.1.0
* This version of the SDK supports TLSR921x/TLSR951x(A0/A1/A2),TLSR922x/TLSR952x(A3/A4),TL721X(A1),TL321X(A0) chips.
* Toolchain version
  - TLSR921x/TLSR951x: gcc7
  - TLSR922x/TLSR952x: gcc12
  - TL721x: gcc12
  - TL321x: gcc12


### Bug Fixes

* **pm**
  * (TL721x)Solved the problem of exiting the sleep function or causing a reset due to the incorrect position of the clear wake source state operation.Clear the wake source status after setting the wake tick.The process of setting the wake up tick value may generate an intermediate value. If the intermediate value is the same as the 32k tick value, the state of the timer wake up source will be set, causing the exit of the sleep function or a reset.[2b4ddd52](merge_requests/@1147/commits?commit_id=2b4ddd52a79331bd344548bd5bed1d5f1847f6f8)
  * (B91/B92)Solved the problem that pm_set_wakeup_time_param and pm_set_xtal_stable_timer_param interfaces calculate the early wake time of sleep incorrectly. If you call either of these interfaces, you may not be able to sleep properly.[2f9b7be4](merge_requests/@1159/commits?commit_id=2f9b7be4ff8e2c0018180a9df7d85d6b4c1f0db3)
* **i2c1_m** 
  * (TLSR922x/TLSR952x/TL721X/TL321X)I2C1_M_WAIT:xxx_timeout_handler error passing parameter.[5fbb0b](merge_requests/@1162/commits?commit_id=5fbb0bc295c5a7e9e1b976a48dea8dc72333ac61)
* **RF_Demo** 
  * (TL721X/TL321X)Fixed data overflow during header variable assignment in app_pri_generic_mode.c[0d5bc4](merge_requests/@1160/commits?commit_id=0d5bc466a3c121324dee848c4f245b1080d592ae)
  * (TL721x/TL321x)Fixed rf_set_irq_mask parameter passing error in app_pri_generic_mode.c[0d5bc4](merge_requests/@1160/commits?commit_id=0d5bc466a3c121324dee848c4f245b1080d592ae)
* **rf** 
  * (TL721X/TL321X)Fixed issue where switching between different RF modes using rf_set_xx_mode could be unsuccessful (in cases where the rf_reset_register_value interface was not called before switching modes)[0d5bc4](merge_requests/@1160/commits?commit_id=0d5bc466a3c121324dee848c4f245b1080d592ae)
  * (TL321x) Fix the rf_mode_init configuration error to avoid triggering RF DMA and state machine reset during invocation.[373c5d](merge_requests/@1149/commits?commit_id=373c5dd45fc45afab5b38f5ea572afadcd7428a0)

### BREAKING CHANGES 

* **rf**
  * (TL321x) Close the stimer_bb module in `rf_rode_init`interface; Delete the interfaces `rf_bb_timer_sync_to_stimer_en`, `rf_bb_timer_sync_to_stimer_trig`, `rf_bb_timer_get_tick`and `rf_set_timer_source`.
* **flash**
  * (B91/B92/TL721x/TL321X)Removed flash_read_data()/flash_read_data_decrypt_check(), and changed the default single-wire of flash_read_page() interface in flash.c to default two-wire to prevent the mismatch between the maximum frequency supported by flash single-wire read and the frequency configured by the chip from leading to flash read error. 

### Features

* **TL321X**
  * PKE/PM
* **pm**
  * (TL721x) Added interface pm_set_cfg_for_os_compile_opt(), added enumeration pm_optimize_sel_e, and added code related to os optimization options.
  * (TL721X) In the return value of the pm_sleep_wakeup interface, add two bit definitions, indicating that the stimer tick value is greater than the maximum value and less than the minimum value respectively.
* **sys**
  * (TL721x) Added the DCDC_0P94_LDO_1P8 and DCDC_0P94_DCDC_1P8 modes.
* **pm demo**
  * Added 24M RC calibration and 32K clock recommended usage.
* **core**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x/TL721X/TL321X) The core_mie_disable interface adds a return value to return the value of the MIE register before interrupts were disabled.
* **trap**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x/TL721X/TL321X) Added plic_all_interrupt_save_and_disable interface to save and disable all interrupt sources of PLIC, plic_all_interrupt_restore interface to restore all PLIC interrupt sources.
* **flash**
  * (B91/B92/TL721x/TL321X)add flash_4line_en() and flash_4line_dis().

### Refactoring

* **USB_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x/TL721X/TL321X)The usb_cdc_tx_data_to_host function supports sending data of arbitrary length in a blocking fashion. usb_cdc_tx_data_to_host_non_block is added as a new non-blocking function, and sample code is provided.
* **rf**
  * (TL721x) Switch stimer_bb to manual mode in `rf_rode_init`, which triggers tick earlier.
* **aes**
  * (TL721x/TL321X)The AES section was deleted because it was not needed.

### Performance Improvements

* N/A

### Note

* N/A

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">


### 版本

* SDK版本: tl_platform_sdk V3.1.0
* 此版本SDK支持 TLSR921x/TLSR951x(A0/A1/A2),TLSR922x/TLSR952x(A3/A4),TL721X(A1),TL321X(A0) 芯片。
* 工具链版本
  - TLSR921x/TLSR951x: gcc7
  - TLSR922x/TLSR952x: gcc12
  - TL721x: gcc12
  - TL321x: gcc12


### Bug Fixes

* **pm**
  * (TL721X)解决了因为清唤醒源状态操作的位置不对引发的退出睡眠函数或者产生复位的问题。清唤醒源状态的操作需要放在设置唤醒tick之后。设置唤醒tick值的过程可能会产生中间值，如果中间值和32k tick值相同会把timer唤醒源的状态置起来，从而引发退出睡眠函数或者产生复位。[2b4ddd52](merge_requests/@1147/commits?commit_id=2b4ddd52a79331bd344548bd5bed1d5f1847f6f8)
  * (B91/B92)解决了pm_set_wakeup_time_param和pm_set_xtal_stable_timer_param接口对于睡眠的提前唤醒时间计算错误的问题。如果调用过这两个接口中的任意一个，可能会导致不能正常睡眠。[2f9b7be4](merge_requests/@1159/commits?commit_id=2f9b7be4ff8e2c0018180a9df7d85d6b4c1f0db3)
* **i2c1_m** 
  * (TLSR922x/TLSR952x/TL721X/TL321X)I2C1_M_WAIT:xxx_timeout_handler传参错误.[5fbb0b](merge_requests/@1162/commits?commit_id=5fbb0bc295c5a7e9e1b976a48dea8dc72333ac61)
* **RF_Demo** 
  * (TL721X/TL321X)修复了app_pri_generic_mode.c中header变量赋值过程中的数据溢出问题[0d5bc4](merge_requests/@1160/commits?commit_id=0d5bc466a3c121324dee848c4f245b1080d592ae)
  * (TL721x/TL321x)修复了app_pri_generic_mode.c中rf_set_irq_mask传参错误[0d5bc4](merge_requests/@1160/commits?commit_id=0d5bc466a3c121324dee848c4f245b1080d592ae)
* **rf**
  * (TL721x/TL321x)修复了使用rf_set_xx_mode切换不同RF模式可能不成功的问题（在切换模式之前没有调用rf_reset_register_value接口的情况）[0d5bc4](merge_requests/@1160/commits?commit_id=0d5bc466a3c121324dee848c4f245b1080d592ae)
  * (TL321x) 修复了rf_mode_init配置错误，避免调用时触发RF DMA和状态机复位。[373c5d](merge_requests/@1149/commits?commit_id=373c5dd45fc45afab5b38f5ea572afadcd7428a0)

### BREAKING CHANGES

* **rf**
  * (TL321x) `rf_mode_init`接口中关闭stimer_bb模块；删除`rf_bb_timer_sync_to_stimer_en`、`rf_bb_timer_sync_to_stimer_trig`、`rf_set_timer_source`、`rf_bb_timer_get_tick`接口。
* **flash**
  * (B91/B92/TL721x/TL321X)删除了flash_read_data()/flash_read_data_decrypt_check()，同时将flash.c中的flash_read_page()接口默认单线更改为默认两线，防止flash单线读支持的最大频率和芯片配置的频率不匹配导致flash读错误。

### Features

* **TL321X**
  * PKE/PM
* **pm**
  * (TL721x)添加接口pm_set_cfg_for_os_compile_opt()，添加枚举pm_optimize_sel_e，添加os优化选项相关的代码。
  * (TL721X)在pm_sleep_wakeup接口的返回值中，增加两个bit的定义，分别表示stimer tick值大于最大值和小于最小值。
* **sys**
  * (TL721X)新增DCDC_0P94_LDO_1P8模式和DCDC_0P94_DCDC_1P8模式。
* **pm demo**
  * 添加24M RC校准和32K时钟推荐使用方法。
* **core**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x/TL721X/TL321X) core_mie_disable 接口增加一个返回值，用来返回中断禁止前 MIE 寄存器的值。
* **trap**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x/TL721X/TL321X) 添加 plic_all_interrupt_save_and_disable 接口保存和禁止 PLIC 所有中断源，plic_all_interrupt_restore 接口恢复所有 PLIC 中断源。
* **flash**
  * (B91/B92/TL721x/TL321X)新增了flash_4line_en()/flash_4line_dis()。

### Refactoring

* **USB_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x/TL721X/TL321X)usb_cdc_tx_data_to_host 函数支持以阻塞的方式发送任意长度数据，新增非阻塞发送函数 usb_cdc_tx_data_to_host_non_block 并提供示例代码。
* **rf**
  * (TL721x) `rf_mode_init`中切换stimer_bb为手动模式，手动模式更早触发tick。
* **aes**
  * (TL721x/TL321X)删掉了AES段，因为不需要这个段。

### Performance Improvements

* N/A

### Note

* N/A

----

  
## V3.0.0

### Version

* SDK version: tl_platform_sdk V3.0.0
* This version of the SDK supports TLSR921x/TLSR951x(A0/A1/A2),TLSR922x/TLSR952x(A3/A4),TL721X(A1),TL321X(A0) chips.
* Toolchain version
  - TLSR921x/TLSR951x: gcc7
  - TLSR922x/TLSR952x: gcc12
  - TL721x: gcc12
  - TL321x: gcc12

### Note
* (TLSR922x/TLSR952x)Update toolchains from V5.1.1 to V5.3.0
  - The compilation options for warnings are uniformly configured as follows: -Wall -Wextra -Wshadow -Wimplicit-fallthrough -Wpointer-arith -Wredundant-decls -Wcast-qual -Wsign-compare -Wunused-parameter -Wunused-variable -Wswitch -Wstrict-prototypes -Wmissing-field-initializers -Wdeprecated-declarations -Wenum-conversion -Wpacked-not-aligned -Waddress-of-packed-member -Wundef
  - The compilation options for compiling, assembling and linking are configured uniformly as follows: -mcpu=d25f -mext-dsp -fomit-frame-pointer -fno-strict-aliasing -std=c99 -fno-jump-tables -fno-fat-lto-objects -fuse-ld=bfd
  - Solve the following file compilation error problem:
      - demo/vendor/PKE_Demo/B91_B92_PKE_Demo_v1.0.1/PKE_Demo/app_ecdsa.c, app_rsa.c
      - demo/vendor/UART_DEMO/app_dma.c
      - demo/vendor/I2C_Demo/app.c, app_dma.c
* Cleared the annotation for the following driver files:
  - chip/B91/drivers: aes.c/aes.h, core.h
  - chip/B92/drivers: aes.c/aes.h, core.h
* (TLSR921x/TLSR951x/TLSR922x/TLSR952x)In order to deal with the portability issues caused by the -fpack-struct compilation option, the following file has been modified by adding the compilation option `__attribute__((packed))` to structures:
    - demo/vendor/USB_Demo/application/usbstd/CDCClassCommon.h
    - demo/vendor/USB_Demo/application/rf_frame.h
    - common/usb_dbg/myudb_usbdesc.h
* (TLSR921x/TLSR951x/TLSR922x/TLSR952x)To make the watchdog coverage more extensive and the code more secure, enable the timer watchdog in the .S file and disable it in the platform_init() function.
* (TLSR922x/TLSR952x)the following modules add a timeout mechanism,clock/analog/mspi/ic/uart/spi/aes/trng,
       for compatibility,the timeout is set to a large value (0xffffffff us) by default, if want to use the timeout mechanism:
       - modify the timeout via the xxx_set_error_timeout interface (refer to the interface notes for a description of the timeout);
       - the application can override xxx_timeout_handler to get exception details as appropriate(for details, refer to the comments of the interface description);
* Cleaned up the Chinese characters in the code, involving the following files:
  - 3rd-party\freertos-V5\include: task.h.
  - chip\B92\drivers\lib\include: sys.h
  - demo\vendor\AUDIO_Demo\AUDIO_V1.1\AUDIO_Demo: app_codec_0581.c
  - demo\vendor\SPI_Demo\SPI_V1.1\SPI_Demo: app_dma_llp.c

### Bug Fixes
* **audio**
  * (TLSR922x/TLSR952x)Fixed the problem of amic and line mono input data anomaly under 44.1k and 48k sample rate, involving interface audio_codec_swap_stream0_data. [3d3f31d9](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@1034/diffs?commit_id=3d3f31d94888af0f2242fcef7e8107e729ca6776)
  * (TLSR922x/TLSR952x)Solved the problem of inconsistent volume between the left and right channels of 20bit audio data in stereo mode. [716ead90](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@944/diffs?commit_id=716ead90a4e0184169b082395715481ac358a1bb)
  * (TLSR922x/TLSR952x)Solved the problem of abnormal dac output after dynamically switching the codec dac sampling rate. [d755dae7](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@1086/diffs?commit_id=d755dae7d81454617c3ddc0290cf07cf4a30b17f)
* **SPI_Demo**
  * (TLSR922x/TLSR952x)Repair SPI_PROTOCOL in spi no dma mode is configured as B91M_SLAVE_PROTOCOL, and the master side sends data in wrong format, modify SPI_MODE_WR_DUMMY_WRITE to SPI_MODE_WR_WRITE_ONLY. [e171fa06](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@1013/diffs?commit_id=e171fa060b221eac87bef74edadb3e296890bca2)
* **pm**
  * (TLSR922x/TLSR952x)Solved several problems that may occur when the sleep time set by the function pm_sleep_wakeup() is less than 1.62ms: 1. Entered sleep, but the sleep time did not meet expectations, and it can be awakened after about 37 hours. 2. If it happens to be after the pm_clr_all_irq_status() in the processing of pm_sleep_wakeup() and the time is up, it will cause the plic_clr_all_request() to not be cleared, triggering a software reboot. 3. If it happens to be at the moment of sleep and the time was out, it will result in not entering sleep and continuing to execute (when sleep mode is suspend/sleep retention) or software reboot (when sleep mode is deep). [bd44c301](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@769/diffs?commit_id=bd44c3017fd31dbb3c0808b5c8bbcb6645f38ea2)
  * (TLSR922x/TLSR952x)Solved the problem that may be caused by treating the VBUS flag bit as a wake-up source flag bit in pm_sleep_wakeup(): If jitter occurs on the VBUS pin after the pm_clr_all_irq_status() in the processing of pm_sleep_wakeup(), it will cause the plic_clr_all_request() to not be cleared, triggering a software reboot. [bd44c301](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@769/diffs?commit_id=bd44c3017fd31dbb3c0808b5c8bbcb6645f38ea2)
  * (TLSR921x/TLSR951x)Solved the crash problem caused by the failure of the crystal oscillator stability flag. The program determines whether to switch from 24M rc to 24M xtal by reading the stable flag of the hardware crystal oscillator. If the crystal used starts slowly and the flag of the crystal oscillator is ready, but the actual crystal oscillator does not start normally, the program will crash after switching to 24M XTAL. [3aa5ca13](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@936/diffs?commit_id=3aa5ca1363a8805e274dccf03320f584ab75e477)
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Restore the default value of register system_up_32k before sleep, which solves the problem of inaccurate sleep time. If the default value is not restored, the system tick updates every 32k edge. Because the system tick is not updated in a timely manner, the XTAL may be misjudged that it is not stable. If the system tick executes 40us more than once, the reserved waiting time may be exceeded, resulting in inaccurate sleep time. [e8dc8082](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@1078/diffs?commit_id=e8dc80828f0d9050833b55be48764dcce8733a0a)
* **sys**
  * (TLSR922x/TLSR952x)The A3 chip has a problem (the A4 doesn't) : If the hardware board has a 1.4V dcdc inductor component and uses 1.8V GPIO, it is necessary to set 1P4V to DCDC mode as soon as possible after the chip is powered on, otherwise there is a voltage pulse on vdd1v2 and vddo3. Before moving code operations in the S file, configure the DCDC mode to solve this problem. [875a487e](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@910/diffs?commit_id=875a487edbb3191372e255369c566f4222d0b74c)
* **USB_Demo**
  * (TLSR922x/TLSR952x)Solved the problem that DMIC0_DMIC1_IN cannot transfer DMIC0 data in USB_MICROPHONE mode. [716ead90](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@944/diffs?commit_id=716ead90a4e0184169b082395715481ac358a1bb)
 * **link**
   * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)make _BSS_VMA_END four-byte alignment to resolve when using the S file _FILL_STK function,due of the _BSS_VMA_END may not have four-byte alignment, there is an out-of-bounds access beyond _STACK_TOP, resulting in a store access fault. [0e732bce](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@972/diffs?commit_id=0e732bcea2887804489ad6db251a281f26796218)
* **Timer_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Wd_clear() must be executed before each call to wd_start() to avoid abnormal watchdog reset time because the initial count value is not 0. [20a065ec](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@1000/diffs?commit_id=20a065ece53185549c748bf99d5780029def6180)
* **spi demo** 
  * (TLSR922x/TLSR952x)Fix lspi duplicate call to gspi_reset in interrupt dma_irq_handler. [bfadf96e](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@1009/diffs?commit_id=bfadf96ed151e483bbbbf0da00d9831c8f25d2ef)
* **qdec_Demo**
  * (TLSR922x/TLSR952x)qdec_get_count_value: If the interface is called continuously (with very short intervals), it is possible that the data read is not updated in time and the result is read from the last time. [ecf387fa](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@1064/diffs?commit_id=ecf387fab552255396dd584107535693c01a617d)
* **rf**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Add the missing active state of the reg_rf_ll_2d_sclk register bit<0-2>. [d7ef39ba](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@1087/diffs?commit_id=d7ef39ba526cdf736cf4ea5b75c79c86366b609c)
* **Coremark_demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Fix the compilation options for the project to ensure that the CPU runs properly. [791247df](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@894/diffs?commit_id=791247df9dba930661b988a44fc55f3898d3c718)
* **Dhrystone_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Fix the compilation options for the project to ensure that the CPU runs properly. [791247df](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@894/diffs?commit_id=791247df9dba930661b988a44fc55f3898d3c718)
* **flash**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Fix the problem that multiple calls to flash_write_status_midxxx() result in wrong return value. [0634358a](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@984/diffs?commit_id=0634358ade7aaedb2939b14c8b4ebb49dfe131ce)
* **RF_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Fixed a compilation error caused by undefined TX_DELAY_US in the rf demo. [3fc3d848](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@904/diffs?commit_id=3fc3d848715b84cdcd763af3613aa4fb99477a86)

### BREAKING CHANGES 
* **sys**
  * (TLSR922x/TLSR952x)Refactor the nop related macro definition to avoid stack overflow in GCC. Simultaneously updated the names of nop related macro definitions to make them more reasonable.
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Add the cap argument to the sys_init function to configure whether the internal capacitor needs to be turned off. If the development board has already welded the capacitor on the outside, then the internal capacitor needs to be turned off; If the development board does not weld the capacitor on the outside, then the internal capacitor needs to be opened. If the corresponding operation is not possible, there may be two capacitors in parallel, or no capacitors. This has a great impact on the starting time and frequency of crystal vibration, which may cause reset and crash.
* **pm/clock**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Replace the method of obtaining microsecond level delay before the system timer starts working with core_cclk_delay_tick() instead of nop delay.
* **pm**
  * (TLSR921x/TLSR951x)Deleted DCDC_1P4_DCDC_1P8 from the enumeration power_mode_e. When the power supply voltage exceeds 3.8V and the DCDC_1P8 configuration is used, the flash voltage may exceed the power supply range when the LDO is switched to the DCDC.
  * (TLSR921x/TLSR951x)PM_ANA_REG_WD_CLR_BUF0(0x38), PM_ANA_REG_POWER_ON_CLR_BUF0(0x39) register all bits are for driver use only.
  * (TLSR922x/TLSR952x)PM_ANA_REG_WD_CLR_BUF0(0x35), PM_ANA_REG_POWER_ON_CLR_BUF0(0x3a) register all bits are for driver use only.
* **rf**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)The rf_mode_init() function has added an RF Rx DCOC software calibration scheme to solve the problem of poor Rx sensitivity performance in some chips with large DC-offset.
         The execution time of this function will be longer, you can check the function comment for the specific time.
         Due to the use of software DCOC's calibration scheme, it is not necessary and not allowed to use rf_get_dcoc_cal_val and rf_set_dcoc_cal_val for processing in the fast settle function,
         Therefore, the above two interfaces were deleted, and the structure rf_dcoc_cal_t was also deleted;
* **flash**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Add the return value for the flash_write_status_midxxxxxx,flash_lock_midxxxxxx and flash_unlock_midxxxxxx interface.
* **stimer**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Delete interface stimer_enable/stimer_disable.
* **USB_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x) Since the -fshort-wchar compilation option was removed, using wide characters to return usb string descriptors no longer works, so use the usbdesc_get_str()/myudb_usbdesc_get_str() function to get the usb string descriptor and remove the associated usb string descriptor constants.
* **flash**
  * (TLSR922x/TLSR952x)Add the return value for the flash_write_status_midxxxxxx,flash_lock_midxxxxxx and flash_unlock_midxxxxxx interface.
* **stimer**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Delete interface stimer_enable/stimer_disable。
* **USB_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x) Since the -fshort-wchar compilation option was removed, using wide characters to return usb string descriptors no longer works, so use the usbdesc_get_str()/myudb_usbdesc_get_str() function to get the usb string descriptor and remove the associated usb string descriptor constants.
* **rf**
  * (TLSR921x/TLSR951x) For the convenience of users, the fast settle-related interfaces have been re-encapsulated. The new code will affect compatibility. Please refer to rf_demo and app_fast_settle_test.c for usage instructions. (Interfaces rf_get_ldo_trim_val, _set_ldo_trim_val, rf_get_hpmc_cal_val, rf_set_hpmc_cal_val, rf_get_dcoc_cal_val, rf_set_dcoc_cal_val, rf_tx_fast_settle_init, and rf_rx_fast_settle_init have been removed; interfaces rf_fast_settle_config, rf_tx_fast_settle_update_cal_val, and rf_rx_fast_settle_update_cal_val have been added.)
  * (TLSR922x/TLSR952x) For the convenience of users, the fast settle-related interfaces have been re-encapsulated. The new code will affect compatibility. Please refer to rf_demo and app_fast_settle_test.c for usage instructions. (Interfaces rf_rx_fast_settle_dis, rf_get_ldo_trim_val, rf_set_ldo_trim_val, rf_get_hpmc_cal_val, rf_tx_fast_settle_init, and rf_rx_fast_settle_init have been removed; interfaces rf_fast_settle_config, rf_tx_fast_settle_update_cal_val, and rf_rx_fast_settle_update_cal_val have been added.)
* **calibration**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Deleted the operation on enabling the internal capacitor in the user_read_flash_value_calib (TLSR921x/TLSR951x) /calibration_func(TLSR922x/TLSR952x) interface. The calibration interface will adjust the voltage and capacitance values, so it will be called most of the time, but for 24M crystals using an external capacitor,if the internal capacitor is opened when the calibration interface is called, the two capacitors will be in parallel, affecting the crystal vibration, so this operation is deleted.
* **error_handler**              
  * drv_set_error_timeout: Delete TIMEOUT_US and change it to global variable g_drv_api_error_timeout_us, add the above interfaces for modification to avoid dynamic modification of the lib library due to macro definition.
  * error_code_e: Change the value to drv_api_error_code_e to prevent the same name.
  * get_error_code/timeout_handler: Change it to drv_get_error_code/drv_timeout_handler to prevent the same name.
* **flash_demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x):In order to realize the bin firmware protection in driver sdk, delete the flash_lock/flash_unlock swtich implementation scheme maintained by flash_demo, for the sake of code simplicity and easy maintenance, add the flash hal layer to realize the scheme with structure, add the hal_flash.c/.h file and add the bin firmware protection function in platform_init. platform_init to add the bin firmware protection function.

### Features
* **TL721X**
  * ADC/Analog/CHACHA20_POLY1305/Debug/Flash/GPIO/HASH/I2C/PKE/PM/PWM/QDEC/RF/SKE/SPI/STIMER/TIMER/TRAP/TRNG/UART/USB
* **TL321X**
  * ADC/Analog/Debug/Flash/GPIO/I2C/PWM/QDEC/RF/SKE/SPI/STIMER/TIMER/TRAP/TRNG/UART/USB
* **alg_reg**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Delete the following interfaces: analog_write_reg32_dma, analog_read_reg32_dma, analog_write_buff_dma, analog_read_buff_dma, analog_write_addr_data_dma. This is because dma is not used in real applications, and other interfaces already meet the requirements.
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Limit the analog_write_buff interface data length cannot exceed 8 bytes.
* **spi** 
  * (TLSR922x/TLSR952x)Fix the compilation warning problem caused by the mismatch of gspi_change_csn_pin and spi_master_config enumeration parameters, which does not affect the function.
* **rf**  
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x) Added rf_set_rx_dcoc_cali_by_sw interface to switch rx DCOC software calibration to optimise rf_mode_init execution time(This interface is only available in scenarios where only tx is used, not rx)
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x) Added the user_calid_rf_rx_dcoc interface to obtain the dcoc calibration values in flash
* **flash**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Added interfaces: flash_4line_en, flash_4line_dis.
* **USB**
  * (TLSR921x/TLSR951x)Add usbhw_set_ep_addr() interface to set endpoint buffer allocation; usbhw_set_eps_max_size() interface to set the maximum buffer size of the IN endpoints.
  * (TLSR922x/TLSR952x)Add usbhw_set_eps_max_size() interface to set the maximum buffer size of the IN endpoints.
* **SDK VERSION**  
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Added 'tl_Check_Fw.sh' script, print SDK version information after compiling the code.
* **stimer**
  * (TLSR921x/TLSR951x)Added the interface pm_clr_irq_status/pm_set_wakeup_src/stimer_set_32k_track_cnt/stimer_get_32k_track_cnt/stimer_get_tracking_32k_value.
  * (TLSR922x/TLSR952x)Added the interface pm_set_wakeup_src/stimer_set_32k_track_cnt/stimer_get_32k_track_cnt/stimer_get_tracking_32k_value.
* **core**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Add a new core.c file, which includes the core_cclk_delay_tick interface; Add rdmcycle and core_cclk_delay_tick interfaces.
* **drivers**
  * (TLSR922x/TLSR952x)Add a new folder error_handler, including the error_handler.c/error_handler.h file, which includes the get_error_code and timeout_handler interfaces.
* **sys**
  * (TLSR922x/TLSR952x)Added the interface sys_set_dcdc_1pP4_ldo_2p0 to solve the issue on A3(A4 not have) that if there is a 1.4V dcdc inductor component on the hardware board and a 1.8V GPIO is used will cause a voltage pulse on vdd1v2 and vddo3.
  * (TLSR922x/TLSR952x) Added efuse_get_chip_id interface. Note: Only A3 and later are written as chip id values.
* **sys**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Add crystal_manual_settle() function into sys_init() and pm_sleep_wakeup() in order to quickly start the crystal oscillator.
* **pm**
  * (TLSR921x/TLSR951x)Added pm_set_xtal_stable_timer_param() to set crystal related parameters when the crystal starts to vibrate relatively slowly.
* **flash**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)add flash_get_capacity() and check flash capacity demo. 
* **core**
  * wait_condition_fails_or_timeout/wait_condition_fails_or_timeout_with_param:Added the above interface to provide uniform timeout handling for all modules;
* **error_handler**              
  * drv_api_status_e:Added enumeration to provide a uniform return state for the new interface;
* **trng**
  * Added timeout mechanism, corresponding new interface trng_hw_reset/trng_set_error_timeout/trng_timeout_handler;
* **aes**
  * Added timeout mechanism, corresponding new interface aes_hw_fsm_reset/aes_set_error_timeout/aes_timeout_handler;
* **i2c**
  * Added timeout mechanism, corresponding new interface i2c_hw_fsm_reset/i2c_set_error_timeout/i2c_get_error_timeout_code/i2c_timeout_handler;
* **i2c1_m**
  * Added timeout mechanism, corresponding new interface i2c1_m_hw_fsm_reset/i2c1_m_set_error_timeout/i2c1_m_get_error_timeout_code/i2c1_m_timeout_handler;
* **uart**
  * Added timeout mechanism, corresponding new interface uart_set_error_timeout/uart_get_error_timeout_code/uart0_timeout_handler/uart1_timeout_handler;
* **spi**
  * Added timeout mechanism, corresponding new interface,spi_set_error_timeout/spi_get_error_timeout_code/lspi_timeout_handler/gspi_timeout_handler/spi_hw_fsm_reset; 
* **EMI_BQB_Demo** 
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Add frequency hopping function for emi_con_tx55(); and emi_con_tx0f();

### Refactoring
* **GPIO_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Optimized GPIO_Demo, merged shared interfaces and added comments.
* **gpio**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Updated gpio_shutdown() comment: gpio_shutdown(GPIO_ALL) is not recommended to be used in applications, if it is used it needs to be called with the appropriate pins enabled after the call depending on the application.
* **aes**
  * (TLSR922x/TLSR952x)Removed declaration of aes_rpa_match() from aes.h.
* **rf**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)The default values for all masks of chip RF are open. For user convenience, It will be turned off in the sys_init function and configured by the user afterwards
* **RF_DEMO** 
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Replace the call to stimer_get_tick() in RF_Demo with rf_stimer_get_tick().
* **AES_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Optimized AES_Demo and standardizes the macro definition names for different modes of AES, added AES_ECB,AES_CBC mode, removed AES_RPA mode.
* **USB_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)CDC endpoints are configurable and default to USB_EDP4_IN and USB_EDP5_OUT.The CDC sends data using the endpoint busy bit instead of the delay_us to determine if the data is sent to completion.
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Use usb_init() instead of usb_init_interrupt() to initialize the USB. (usbhw_set_eps_en() is required to enable the used endpoints if using the usb_init() interface.)
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Optimized mouse demo and keyboard demo, using matrix keys to trigger the hid report.
* **I2C_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Optimized I2C_Demo, standardize the differentiation of different patterns and supplement annotations.
* **flash**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Adjusted the parameter type of flash_write_status_midxxxxxxxx() and added parameter error return value for TLSR922x/TLSR952x.
  * (TLSR922x/TLSR952x)Modify the mspi busy wait code in the flash_send_cmd and flash_is_busy interfaces to call the mspi_wait interface instead.
* **mspi**
  * (TLSR922x/TLSR952x)Modify the mspi_is_busy interface to the mspi_wait interface; Modify the mspi busy waiting code in the mspi_write, mspi_read, and mspi_stop_xip interfaces to call the mspi_wait interface instead.
* **analog** 
  * (TLSR922x/TLSR952x)Add timeout handling in the analog_wait interface.
* **clock**
  * (TLSR922x/TLSR952x)Add timeout handling in clock_cal_24m_rc and clock_cal_32k_rc interface.
* **project**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Remove the -fshort-wchar compilation option.
* **GPIO_DEMO**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x) Set the default GPIO_MODE to GPIO_IRQ; Modify the GPIO_HIGH_RESISTOR mode logic to stop while(1).
* **EMI_BQB_DEMO**
  * (TLSR921x/TLSR951x)Since the dcdc mode has been deleted, the relevant codes of dcdc are masked.
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Adjust the fast settle configuration code in bqb to adapt to the new interface.
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x) Optimise emi, bqb main.c initialisation part of the code, and also optimise app_emi.c code to adapt to different chips.
* **emi**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x) Optimise rf_emi_tx_burst_loop and rf_emi_tx_burst_setup interfaces by replacing the payload len in the interface with the macro EMI_TX_PKT_PAYLOAD
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Move emi.c and emi.h to lib file.
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Standardized comments for emi-related functions.
* **rf**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Optimize the rf_tx_fast_settle_en、rf_tx_fast_settle_dis、rf_rx_fast_settle_en、rf_rx_fast_settle_dis、rf_set_chn related interface.
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Standardized comments for rf-related functions.
* **RF_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)add fast settle test demo.
* **trng**
  * (TLSR922x/TLSR952x)trng_init: for timeout mechanism, added a return value in the above interface;
* **aes**
  * (TLSR922x/TLSR952x)aes_encrypt/aes_encrypt_bt_en/aes_decrypt/aes_decrypt_bt_en:for timeout mechanism, added a return value(DRV_API_TIMEOUT) in the above interface;
* **i2c**
  * (TLSR922x/TLSR952x)i2c_master_write/i2c_master_read/i2c_master_write_read:for timeout mechanism, added a return value(DRV_API_TIMEOUT) in the above interface;
* **i2c1_m**
  * (TLSR922x/TLSR952x)aes_encrypt/aes_encrypt_bt_en/aes_decrypt/aes_decrypt_bt_en:for timeout mechanism, added a return value(DRV_API_TIMEOUT) in the above interface;
* **uart**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)uart_reset: To better fit the function, name the interface uart_hw_fsm_reset. For compatibility, use the redefine #define uart_reset uart_hw_fms_reset;
  * (TLSR922x/TLSR952x)uart_send_byte/uart_send_hword/uart_send_word: for timeout mechanism, added a return value in the above interface;
* **spi**
  * (TLSR922x/TLSR952x)spi_master_send_cmd/spi_write/spi_read/spi_master_write/spi_master_write_read/spi_master_write_plus/spi_master_write_repeat/spi_master_write_repeat_plus/spi_master_read_plus/spi_master_write_read_plus: for timeout mechanism, added a return value in the above interface;
* **spi demo** 
  * (TLSR922x/TLSR952x)replace the spi_is_busy() interface in no_dma and dma modes with the timeout mechanism spi interface SPI_WAIT_BUSY, and modify the processing logic that uses the spi_master_get_slave_ready() interface (add a timeout condition and handle it);
* **display demo** 
  * (TLSR922x/TLSR952x)replace lcd_st7796h2,oledmr69330 spi_is_busy() interface with timeout mechanism spi interface SPI_WAIT_BUSY;
* **audio**
  * (TLSR921x/TLSR951x)The audio codec registers have been changed from using the default value directly to writing the default value again to prevent any functional issues caused by the default value being changed in abnormal situations.
* **ALL**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Replace tabs with spaces in all .c and .h files except the chip directory.
* **GPIO**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Correct the gpio_get_level() comment.
* **ALL_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)In order to improve the flexibility of use, the form #if is no longer used to distinguish between different chips, but #if defined.
* **ALG_REG_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x) optimizes the variable definition in analog_write_halfword_test() to ensure that halfword data is read and written consistently.

### Performance Improvements

* **rf**
  * (TLSR921x/TLSR951x)The rf_mode_init() function uses DCOC software calibration to minimize the DC offset of the chip.
         At the same time, turn on the RX secondary filter in BLE S2 and S8 modes to filter out DC offset and noise as much as possible, in order to improve the chip's out of band anti-interference ability (including DC offset).
         These two operations can restore the sensitivity performance of chips with larger DC offset to the normal range.
         But it should be noted that opening the secondary filter will reduce the frequency offset resistance range of the chip to within ± 150kHz.

  * (TLSR922x/TLSR952x)The rf_mode_init() function uses dcoc software calibration to achieve the minimum DC offset for the chip. 
         At the same time, turn on the RX secondary filter in RF modes other than private 250k and 500k to filter out DC offset and noise as much as possible, in order to improve the chip's out of band anti-interference ability (including DC offset). 
         By performing these two operations, the sensitivity performance of chips with larger DC offset can be restored to the normal range, but it is important to note that opening the secondary filter will reduce the frequency offset resistance range of the chip to within ± 150kHz.

### Note
* (TLSR922x/TLSR952x)编译工具链从V5.1.1升级为V5.3.0。
  - 警告的编译选项统一配置为：-Wall -Wextra -Wshadow -Wimplicit-fallthrough -Wpointer-arith -Wredundant-decls -Wcast-qual -Wsign-compare -Wunused-parameter -Wunused-variable -Wswitch -Wstrict-prototypes -Wmissing-field-initializers -Wdeprecated-declarations -Wenum-conversion -Wpacked-not-aligned -Waddress-of-packed-member -Wundef
  - 编译，汇编和链接的编译选项统一配置为：-mcpu=d25f -mext-dsp -fomit-frame-pointer -fno-strict-aliasing -std=c99 -fno-jump-tables -fno-fat-lto-objects -fuse-ld=bfd
  - 解决以下的文件编译报错问题：
      - demo/vendor/PKE_Demo/B91_B92_PKE_Demo_v1.0.1/PKE_Demo/app_ecdsa.c, app_rsa.c
      - demo/vendor/UART_DEMO/app_dma.c
      - demo/vendor/I2C_Demo/app.c, app_dma.c
* 清理了以下驱动文件的注释：
    - chip/B91/drivers: aes.c/aes.h, core.h
    - chip/B92/drivers: aes.c/aes.h, core.h
* (TLSR921x/TLSR951x/TLSR922x/TLSR952x)为了处理编译选项 -fpack-struct 带来的代码移植性问题, 以下文件已经通过向结构体添加编译选项 `__attribute__((packed))` 进行了修改：
    - demo/vendor/USB_Demo/application/usbstd/CDCClassCommon.h
    - demo/vendor/USB_Demo/application/rf_frame.h
    - common/usb_dbg/myudb_usbdesc.h
* (TLSR921x/TLSR951x/TLSR922x/TLSR952x)为了让看门狗覆盖的范围更广，代码更安全，在 .S 文件中使能 timer 看门狗，并在 platform_init() 函数中关闭。
* (TLSR922x/TLSR952x)以下模块添加了超时机制:clock/analog/mspi/ic/uart/spi/aes/trng,为兼容起见,如果要使用超时机制,超时默认设置为较大值 (0xffffffff us):
    - 通过 xxx_set_error_timeout 接口修改超时(有关超时的说明,请参阅接口说明);
    - 应用程序可以重载 xxx_timeout_handler,以获取相应的异常详细信息(详情请参阅接口说明的注释);
* 清理了代码中存在的中文字符，涉及到以下文件：
  - 3rd-party\freertos-V5\include: task.h.
  - chip\B92\drivers\lib\include: sys.h
  - demo\vendor\AUDIO_Demo\AUDIO_V1.1\AUDIO_Demo: app_codec_0581.c
  - demo\vendor\SPI_Demo\SPI_V1.1\SPI_Demo: app_dma_llp.c

### Bug Fixes
* **audio**
  * (TLSR922x/TLSR952x)修复在44.1k和48k采样率下, amic和line单声道输入数据异常问题，涉及接口 audio_codec_swap_stream0_data。 [3d3f31d9](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@1034/diffs?commit_id=3d3f31d94888af0f2242fcef7e8107e729ca6776)
  * (TLSR922x/TLSR952x)解决了立体声模式时 20bit 音频数据左右声道音量不一致的问题。 [716ead90](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@944/diffs?commit_id=716ead90a4e0184169b082395715481ac358a1bb)
  * (TLSR922x/TLSR952x)解决了动态切换codec dac采样率后，dac输出异常问题。 [d755dae7](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@1086/diffs?commit_id=d755dae7d81454617c3ddc0290cf07cf4a30b17f)
* **SPI_Demo**
  * (TLSR922x/TLSR952x)修复spi no dma模式下SPI_PROTOCOL配置为B91M_SLAVE_PROTOCOL，master端发送数据格式错误，将SPI_MODE_WR_DUMMY_WRITE修改成SPI_MODE_WR_WRITE_ONLY。 [e171fa06](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@1013/diffs?commit_id=e171fa060b221eac87bef74edadb3e296890bca2)
* **pm**
  * (TLSR922x/TLSR952x)解决了当函数pm_sleep_wakeup()设置的睡眠时间小于1.62ms时，可能会引起的以下几种问题： 1.进入了睡眠，但睡眠时间不符合预期，约37小时后可以唤醒。 2.如果正好在pm_sleep_wakeup()函数中的pm_clr_all_irq_status()之后，时间到了，会导致plic_clr_all_request()清除不掉，触发软件reboot。 3.如果正好在睡眠的瞬间，时间到了，会导致不进入睡眠，继续执行（当sleep_mode是suspend/deep retention）或者软件reboot（当sleep_mode是deep）。 [bd44c301](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@769/diffs?commit_id=bd44c3017fd31dbb3c0808b5c8bbcb6645f38ea2)
  * (TLSR922x/TLSR952x)解决了由于在pm_sleep_wakeup()中把VBUS标志位当成唤醒源标志位一样处理可能会引起的问题：即如果在pm_sleep_wakeup()函数中的pm_clr_all_irq_status()之后，VBUS引脚上产生抖动，会导致plic_clr_all_request()清除不掉，触发软件reboot。 [bd44c301](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@769/diffs?commit_id=bd44c3017fd31dbb3c0808b5c8bbcb6645f38ea2)
  * (TLSR921x/TLSR951x)解决了因为晶振稳定标志位失效导致的死机问题。程序通过读硬件晶振稳定标志位判断是否从24M rc切换到24M xtal，如果使用的晶体起振较慢，晶振标志位ready但是实际晶振没有正常起震，切换到24M XTAL后，程序就会发生死机问题。 [3aa5ca13](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@936/diffs?commit_id=3aa5ca1363a8805e274dccf03320f584ab75e477)
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)进睡眠前恢复寄存器system_up_32k默认值，解决了睡眠时间不准的问题。如果不恢复默认值，system tick会在每个32k沿更新，由于system tick更新不及时，可能会误判XTAL还没有稳定，多判断一次，多执行40us，可能会超过预留的等待时间，而导致睡眠时间不准确。 [e8dc8082](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@1078/diffs?commit_id=e8dc80828f0d9050833b55be48764dcce8733a0a)
* **sys** 
  * (TLSR922x/TLSR952x)A3芯片有个issue（A4没有这个问题）：如果硬件板子上有1.4V dcdc inductor component，并且用1.8V GPIO，则需要在芯片上电之后，尽快设置1P4V为DCDC模式，否则在vdd1v2和vddo3上有个电压脉冲。在S文件中搬代码操作前，配置为DCDC模式，解决这个问题。 [875a487e](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@910/diffs?commit_id=875a487edbb3191372e255369c566f4222d0b74c)
* **USB_Demo**
  * (TLSR922x/TLSR952x)解决了 USB_MICROPHONE 模式下 DMIC0_DMIC1_IN 无法传输 DMIC0 数据的问题。 [716ead90](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@944/diffs?commit_id=716ead90a4e0184169b082395715481ac358a1bb)
* **link**
   * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)将_BSS_VMA_END四字节对齐，解决使能S文件中的_FILL_STK功能后，由于_BSS_VMA_END可能没有四字节对齐，存在越界访问超出_STACK_TOP，导致store access fault。 [0e732bce](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@972/diffs?commit_id=0e732bcea2887804489ad6db251a281f26796218)
* **Timer_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)Wd_clear()需要在每次调用wd_start()之前执行，避免因为初始计数值不为0导致watchdog复位时间异常。 [20a065ec](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@1000/diffs?commit_id=20a065ece53185549c748bf99d5780029def6180)
* **spi demo** 
   * (TLSR922x/TLSR952x)修复lspi在中断dma_irq_handler中重复调用gspi_reset。 [bfadf96e](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@1009/diffs?commit_id=bfadf96ed151e483bbbbf0da00d9831c8f25d2ef)
* **qdec_Demo**
  * (TLSR922x/TLSR952x)qdec_get_count_value: If the interface is called continuously (with very short intervals), it is possible that the data read is not updated in time and the result is read from the last time。 [ecf387fa](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@1064/diffs?commit_id=ecf387fab552255396dd584107535693c01a617d)
* **rf** 
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)添加reg_rf_ll_2d_sclk寄存器 bit<0-2>缺失的active状态。 [d7ef39ba](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@1087/diffs?commit_id=d7ef39ba526cdf736cf4ea5b75c79c86366b609c)
* **Coremark_demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)修复工程的编译选项，保证CPU跑分正常。 [791247df](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@894/diffs?commit_id=791247df9dba930661b988a44fc55f3898d3c718)
* **Dhrystone_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)修复工程的编译选项，保证CPU跑分正常。 [791247df](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@894/diffs?commit_id=791247df9dba930661b988a44fc55f3898d3c718)
* **flash**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)修复多次调用flash_write_status_midxxx()导致返回值错误的问题。 [0634358a](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@984/diffs?commit_id=0634358ade7aaedb2939b14c8b4ebb49dfe131ce)
* **RF_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)修正了 rf demo 中由于未定义 TX_DELAY_US 而导致的编译报错。 [3fc3d848](http://192.168.48.36/src/driver/telink_b91m_platform_src/merge_requests/@904/diffs?commit_id=3fc3d848715b84cdcd763af3613aa4fb99477a86)

### BREAKING CHANGES 
* **sys**
  * (TLSR922x/TLSR952x)重构了nop相关的宏定义避免GCC出现堆栈溢出。同时更新了nop相关宏定义的名字，使其更为合理。
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)在sys_init函数中添加cap参数，用于配置是否需要关闭内部电容。如果开发板已经在外部焊接了电容，那么就需要关掉内部电容；如果开发板没有在外部焊接电容，那么就需要打开内部电容。如果不能对应操作的话，就可能会出现两个电容并联，或者没有电容的情况。这样对晶振的起振时间和晶振的频率影响很大，可能会造成复位、死机等情况发生。
* **pm/clock**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)将系统计时器工作前获取微秒级延迟的方法由nop延迟替换为core_cclk_delay_tick()接口.
* **pm**
  * (TLSR921x/TLSR951x)删除了枚举power_mode_e中的DCDC_1P4_DCDC_1P8。因为供电电压超过3.8V的情况下，使用DCDC_1P8配置，在LDO切换到DCDC时，flash的电压有超出供电范围的风险。
  * (TLSR921x/TLSR951x)PM_ANA_REG_WD_CLR_BUF0(0x38)，PM_ANA_REG_POWER_ON_CLR_BUF0(0x39)寄存器的所有bit仅供驱动程序使用。
  * (TLSR922x/TLSR952x)PM_ANA_REG_WD_CLR_BUF0(0x35)，PM_ANA_REG_POWER_ON_CLR_BUF0(0x3a)寄存器的所有bit仅供驱动程序使用。
* **rf**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)rf_mode_init()函数中新增了rf rx dcoc软件校准方案来解决部分DC-offset较大的芯片 rx sensitivity性能差的问题，该函数执行时间会变长，具体时间可以查看函数注释。因为使用了软件dcoc的校准方案，所以在fast settle功能中，不需要并且也不允许再用rf_get_dcoc_cal_val和rf_set_dcoc_cal_val进行处理，固删除了上述两个接口，同时删除了结构体rf_dcoc_cal_t;
* **flash**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)flash_write_status_midxxxxxxxx，flash_lock_midxxxxxx 和 flash_unlock_midxxxxxx接口增加返回值。
* **stimer**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)删除了接口stimer_enable/stimer_disable。
* **USB_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)由于 -fshort-wchar 编译选项移除，使用宽字符返回 usb 字符串描述符不再适用，所以用 usbdesc_get_str()/myudb_usbdesc_get_str() 函数获取 usb 字符串描述符并删除相关的 usb 字符串描述符常量。
* **flash**
  * (TLSR922x/TLSR952x)flash_write_status_midxxxxxxxx，flash_lock_midxxxxxx 和 flash_unlock_midxxxxxx接口增加返回值。
* **stimer**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)删除了接口stimer_enable/stimer_disable。
* **USB_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)由于 -fshort-wchar 编译选项移除，使用宽字符返回 usb 字符串描述符不再适用，所以用 usbdesc_get_str()/myudb_usbdesc_get_str() 函数获取 usb 字符串描述符并删除相关的 usb 字符串描述符常量。
* **rf**
  * (TLSR921x/TLSR951x)为了方便用户使用，重新封装了fast settle相关的接口，新的代码会影响兼容性，使用方法请注意参照rf_demo，app_fast_settle_test.c (删除rf_get_ldo_trim_val、_set_ldo_trim_val、rf_get_hpmc_cal_val、rf_set_hpmc_cal_val、rf_get_dcoc_cal_val、rf_set_dcoc_cal_val、rf_tx_fast_settle_init、rf_rx_fast_settle_init接口；新增rf_fast_settle_config、rf_tx_fast_settle_update_cal_val、rf_rx_fast_settle_update_cal_val接口)
  * (TLSR922x/TLSR952x)为了方便用户使用，重新封装了fast settle相关的接口，新的代码会影响兼容性，使用方法请注意参照rf_demo，app_fast_settle_test.c（删除rf_rx_fast_settle_dis、rf_get_ldo_trim_val、rf_set_ldo_trim_val、rf_get_hpmc_cal_val、rf_tx_fast_settle_init、rf_rx_fast_settle_init接口；新增rf_fast_settle_config、rf_tx_fast_settle_update_cal_val、rf_rx_fast_settle_update_cal_val接口)
* **calibration**  
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)删掉了user_read_flash_value_calib（B91）/calibration_func(TLSR922x/TLSR952x)接口中对于打开内部电容的操作。校准接口会调整电压和电容值，所以大多数时候都会调用，但是对于24M晶体使用了外部电容的情况下，如果在调用校准接口时打开内部电容，会造成两个电容并联的情况，影响晶振起振，所以删掉了这个操作。
* **error_handler**              
  * drv_set_error_timeout: 将TIMEOUT_US删除,改为全局变量g_drv_api_error_timeout_us,添加以上接口进行修改,避免使用宏定义导致lib库不能动态修改;
  * error_code_e:修改为drv_api_error_code_e,为了防止重名;
  * get_error_code/timeout_handler:修改为drv_get_error_code/drv_timeout_handler,为了防止重名;
* **flash_demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x):为了driver sdk实现bin固件保护,删除flash_demo维护的flash_lock/flash_unlock swtich实现方案,为代码简洁以及方便维护,改为添加flash hal层以结构体实现方案,添加hal_flash.c/.h文件,并在platform_init中添加bin固件保护功能.

### Features
* **TL721X**
  * ADC/Analog/CHACHA20_POLY1305/Debug/Flash/GPIO/HASH/I2C/PKE/PM/PWM/QDEC/RF/SKE/SPI/STIMER/TIMER/TRAP/TRNG/UART/USB
* **TL321X**
  * ADC/Analog/Debug/Flash/GPIO/I2C/PWM/QDEC/RF/SKE/SPI/STIMER/TIMER/TRAP/TRNG/UART/USB
* **alg_reg** 
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)删除如下接口：analog_write_reg32_dma、analog_read_reg32_dma、analog_write_buff_dma、analog_read_buff_dma，analog_write_addr_data_dma。因为实际应用不会这样使用dma，并且其他接口已经可以满足需求。
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)限制analog_write_buff接口数据长度不能超过8个字节。
* **spi** 
  * (TLSR922x/TLSR952x)修复gspi_change_csn_pin和spi_master_config枚举参数不匹配导致编译warning问题，不影响功能
* **rf** 
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)添加了rf_set_rx_dcoc_cali_by_sw接口开关rx DCOC软件校准，以优化rf_mode_init执行时间（该接口在只用tx，不用rx的场景，才可以使用）
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)添加了user_calib_rf_rx_dcoc接口来获取flash中的dcoc校准值
* **flash**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)新增接口：flash_4line_en，flash_4line_dis。
* **USB**
  * (TLSR921x/TLSR951x)新增 usbhw_set_ep_addr() 接口来设置端点 buffer 分配；usbhw_set_eps_max_size() 接口来设置 IN 端点最大 buffer 大小。
  * (TLSR922x/TLSR952x)新增 usbhw_set_eps_max_size() 接口来设置 IN 端点最大 buffer 大小。
* **SDK VERSION**  
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)新增'tl_check_fw.sh'脚本,编译完代码后打印sdk版本信息。
* **stimer**
  * (TLSR921x/TLSR951x)增加了接口pm_clr_irq_status/pm_set_wakeup_src/stimer_set_32k_track_cnt/stimer_get_32k_track_cnt/stimer_get_tracking_32k_value。
  * (TLSR922x/TLSR952x)增加了接口pm_set_wakeup_src/stimer_set_32k_track_cnt/stimer_get_32k_track_cnt/stimer_get_tracking_32k_value。
* **core**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)新增core.c文件，文件内包括core_cclk_delay_tick接口；新增rdmcycle、core_cclk_delay_tick接口。
* **drivers**
  * (TLSR922x/TLSR952x)新增文件夹error_handler，包括error_handler.c/error_handler.h文件,文件内包括get_error_code、timeout_handler接口。
* **sys**
  * (TLSR922x/TLSR952x)增加了接口sys_set_dcdc_1pP4_ldo_2p0，以解决A3上（A4没有）如果硬件板上有1.4V dcdc电感器件且使用1.8V GPIO，则会在vdd1v2和vddo3上产生电压脉冲的问题。
  * (TLSR922x/TLSR952x)新增efuse_get_chip_id接口。注：只有A3及以后版本被写入芯片id值。
* **sys**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)sys_init和pm_sleep_wakeup函数实现中新增crystal_manual_settle函数以辅助晶振快速起振。
* **pm**
  * (TLSR921x/TLSR951x)新增pm_set_xtal_stable_timer_param()用于在晶体起振相对较慢时调整设置晶体相关参数。
* **flash**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)添加flash_get_capacity()和检查flash容量demo。
* **core**
  * wait_condition_fails_or_timeout/wait_condition_fails_or_timeout_with_param:新增以上接口,为所有模块提供统一的超时处理;
* **error_handler**              
  * drv_api_status_e:新增枚举,为后面新增接口提供统一的返回状态;
* **trng**
  * 增加了超时机制,相应的新增了接口trng_hw_reset/trng_set_error_timeout/trng_timeout_handler;
* **aes**
  * 增加了超时机制,相应的新增了接口aes_hw_fsm_reset/aes_set_error_timeout/aes_timeout_handler;
* **i2c**
  * 增加了超时机制,相应的新增了接口i2c_hw_fsm_reset/i2c_set_error_timeout/i2c_get_error_timeout_code/i2c_timeout_handler;
* **i2c1_m**
  * 增加了超时机制,相应的新增了接口i2c1_m_hw_fsm_reset/i2c1_m_set_error_timeout/i2c1_m_get_error_timeout_code/i2c1_m_timeout_handler;
* **uart**
  * 增加了超时机制,相应的新增了接口uart_set_error_timeout/uart_get_error_timeout_code/uart0_timeout_handler/uart1_timeout_handler;
* **spi**
  * 增加了超时机制,相应的新增了接口spi_set_error_timeout/spi_get_error_timeout_code/lspi_timeout_handler/gspi_timeout_handler/spi_hw_fsm_reset;
* **EMI_BQB_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)emi_con_tx55();emi_con_tx0f();增加跳频功能

### Refactoring
* **GPIO_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)优化了GPIO_Demo，合并共用接口并补充注释。
* **gpio**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)更新了gpio_shutdown()的注释：gpio_shutdown(GPIO_ALL)不建议在应用程序中使用，如果使用需要在调用后根据应用启用相应的引脚。 
* **aes**
  * (TLSR922x/TLSR952x)删除了aes.h中的aes_rpa_match函数声明。
* **rf**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)芯片rf的所有mask的默认值是打开的，为了方便用户使用，sys_init函数中会将其关掉，后面由用户自行配置
* **RF_DEMO**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)将RF_Demo中调用stimer_get_tick()的地方替换为rf_stimer_get_tick()。
* **AES_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)优化了AES_Demo，规范了AES不同模式的宏定义名称，新增了AES_ECB、AES_CBC模式，删除了AES_RPA模式。
* **USB_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)CDC 端点可配置，默认为 USB_EDP4_IN 和 USB_EDP5_OUT。CDC 发送数据时使用端点忙位而不是 delay_us 来确定数据是否发送完毕。
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)使用 usb_init() 取代 usb_init_interrupt()来初始化 USB。(如果使用 usb_init() 接口，需要使用 usbhw_set_eps_en() 来使能用到的端点。)
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)优化mouse demo和keyboard demo, 使用矩阵按键触发上报hid report。
* **I2C_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)优化了I2C_Demo，规范不同模式区分并补充注释。
* **flash**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)调整了flash_write_status_midxxxxxxxx接口的参数类型，其中B92新增了参数错误返回值。
  * (TLSR922x/TLSR952x)修改flash_send_cmd、flash_is_busy接口中mspi忙碌等待代码，改为调用mspi_wait接口。
* **mspi**
  * (TLSR922x/TLSR952x)将mspi_is_busy接口修改为mspi_wait接口；修改mspi_write、mspi_read、mspi_stop_xip接口中mspi忙碌等待代码，改为调用mspi_wait接口。
* **analog** 
  * (TLSR922x/TLSR952x)analog_wait接口增加超时处理。
* **clock**
  * (TLSR922x/TLSR952x)clock_cal_24m_rc、clock_cal_32k_rc接口增加超时处理。
* **project**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)去除 -fshort-wchar 编译选项。
* **GPIO_DEMO**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)将GPIO_MODE默认值设为GPIO_IRQ;修改GPIO_HIGH_RESISTOR模式逻辑，使程序while(1)停住。
* **EMI_BQB_DEMO**
  * (TLSR921x/TLSR951x)由于已删除dcdc模式，所以注释dcdc相关代码。
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)调整bqb中fast settle配置代码，适配新的接口。
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)优化emi、bqb main.c初始化部分代码，同时优化app_emi.c代码，以适配不同芯片。
* **emi**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)优化rf_emi_tx_burst_loop和rf_emi_tx_burst_setup接口，将接口中的payload len替换成宏EMI_TX_PKT_PAYLOAD
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)将emi.c emi.h移动到lib文件中。
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)规范了emi相关函数的注释
* **rf**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)优化rf_tx_fast_settle_en、rf_tx_fast_settle_dis、rf_rx_fast_settle_en、rf_rx_fast_settle_dis、rf_set_chn相关接口。
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)规范了rf相关函数的注释.
* **RF_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)增加fast settle 测试demo。
* **trng**
  * (TLSR922x/TLSR952x)trng_init:为了超时机制,在以上接口中添加了返回值;         
* **aes**
  * (TLSR922x/TLSR952x)aes_encrypt/aes_encrypt_bt_en/aes_decrypt/aes_decrypt_bt_en:为了超时机制,在以上接口中新增了返回值DRV_API_TIMEOUT; 
* **i2c**
  * (TLSR922x/TLSR952x)i2c_master_write/i2c_master_read/i2c_master_write_read:为了超时机制,在以上接口中新增了返回值DRV_API_TIMEOUT;         
* **i2c1_m**
  * (TLSR922x/TLSR952x)i2c1_m_master_write/i2c1_m_master_read/i2c1_m_master_write_read:为了超时机制,在以上接口中新增了返回值DRV_API_TIMEOUT;
* **uart**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)uart_reset:为了更贴合功能，将该接口命名为uart_hw_fsm_reset,为了兼容性,使用重定义#define uart_reset uart_hw_fms_reset;
  * (TLSR922x/TLSR952x)uart_send_byte/uart_send_hword/uart_send_word:为了超时机制,在以上接口中增加了返回值;
* **spi** 
  * (TLSR922x/TLSR952x)spi_master_send_cmd/spi_write/spi_read/spi_master_write/spi_master_write_read/spi_master_write_plus/spi_master_write_repeat/spi_master_write_repeat_plus/spi_master_read_plus/spi_master_write_read_plus:为了超时机制,在以上接口中增加了返回值;
 * **spi demo** 
   * (TLSR922x/TLSR952x)将no_dma和dma模式下的spi_is_busy()接口替换成超时机制spi接口SPI_WAIT_BUSY,并修改使用到spi_master_get_slave_ready()接口的处理逻辑(添加超时情况并进行处理);
 * **display demo** 
   * (TLSR922x/TLSR952x)将lcd_st7796h2,oledmr69330 spi_is_busy()接口替换成超时机制spi接口SPI_WAIT_BUSY;  
* **audio**
  * (TLSR921x/TLSR951x)audio codec 相关寄存器,将原来直接使用默认值改成再写一下默认值,防止异常情况下,默认值被改导致功能出现问题。
* **ALL**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)除 chip 目录外，将其他所有 .c 和 .h 文件中的 tab 替换为 4 个空格。
* **GPIO**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)更正 gpio_get_level() 注释。
* **ALL_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x)为了提高使用的灵活性，区分不同芯片时不再使用#if的形式，改为#if defined。
* **ALG_REG_Demo**
  * (TLSR921x/TLSR951x/TLSR922x/TLSR952x) 优化了analog_write_halfword_test()中的变量定义，确保halfword数据读写一致。

### Performance Improvements

* **rf**
  * (TLSR921x/TLSR951x)rf_mode_init()函数使用dcoc 软件校准来使芯片获得最小的DC-offset,同时在BLE S2 S8模式下打开RX二级滤波器将DC-offset和噪声尽可能滤掉 ，以此来提高芯片的带外抗干扰能力（干扰包括DC-offset）。通过这两个操作可以将DC-offset较大的芯片sensitivity性能恢复到正常范围,但需要注意开二级滤波器会将芯片的抗频偏范围缩小到±150kHz以内。
  * (TLSR922x/TLSR952x)rf_mode_init()函数使用dcoc 软件校准来使芯片获得最小的DC-offset,同时在除了private 250k和500k的RF模式下打开RX二级滤波器，将DC-offset和噪声尽可能滤掉 ，以此来提高芯片的带外抗干扰能力（干扰包括DC-offset）。通过这两个操作可以将DC-offset较大的芯片sensitivity性能恢复到正常范围,但需要注意开二级滤波器会将芯片的抗频偏范围缩小到±150kHz以内。


## V2.3.0

### Version

* SDK version: telink_b91m_driver_sdk V2.3.0.
* This version of the SDK supports B91(A0/A1/A2),B92(A3) chips.

### Note

* To prevent program function exceptions caused by different compiler optimization levels, _always_inline/_attribute_ram_code_sec_optimize_o2_ are added to some functions in the following files. This change is described in this section instead of in the following modules.
  - chip/B92/drivers/lib/include: flash_base.h/plic.h/pm.h/rf.h/sys.h.
  - chip/B92/drivers: analog.h/analog.c/audio.h/audio.c//clock.h/clock.c/core.h/dma.h/gpio.h/mspi.h/stimer.h.
  - common: compiler.h.
  - common/B92: exception.c.
* Cleaned up the Chinese characters in the code, involving the following files:
  - chip/B92/drivers: audio.c/audio.h/i2c.c/i2c.h/spi.h.
  - chip/B91/drivers/lib/include: pm.h.
  - chip/B92/drivers/lib/include: pm.h.
  - demo/vendor/AUDIO_Demo/AUDIO_V1.1/AUDIO_Demo: app_codec_0581.c/app_i2s.c.
  - demo/vendor/DUT_Test: dut_rf_frequency_offset_calib_slave.c.
  - demo/vendor/Flash_Demo: app.c.
  - demo/vendor/OTP_Demo: app.c.
  - demo/vendor/TRAP_Demo: app.c.

### Bug Fixes
* **trap**
  * (B91/B92)plic_set_threshold, core_interrupt_enable, core_interrupt_disable and core_restore_interrupt interfaces, the operation of PLIC registers may not be successful, resulting in the interrupt priority function may be abnormal, add the fence instruction to fix the problem. [c97214d6](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@617/diffs?commit_id=c97214d640478e3dca1dd1b828b2cb490eab130c)
  * (B91/B92)Fixed an anomaly that caused the PLIC threshold to be set to 0 when the following configurations were enabled at the same time: [e0b8115b](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@613/diffs?commit_id=e0b8115be1d294c548ba1f56ae2e86abade31d88)
    - plic_set_threshold is set to a non-IRQ_PRI_NUM0 value.
    - plic_preempt_feature_en is called to enable interrupt preemption;
    - flash_plic_preempt_config has preempt_en set to 1.
* **flash**
  * (B92)flash_read_data_decrypt_check/flash_dread_decrypt_check/flash_4read_decrypt_check: After calling the above interface, the prefetch instruction is turned off by mistake, and this version fixes it to turn on. [2242c4e0](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@620/diffs?commit_id=2242c4e0815369707030eea6e2b20ff128dc64e2)
  * (B91/B92)flash_get_lock_block_midxxxx:get lock protected area error, this version fixes it. [c6395c73](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@622/diffs?commit_id=c6395c731d56d4419fe0f868e6c08d6c126fcb06)
* **pm**
  * (B92)pm_sleep_wakeup:Fixed a probabilistic crash caused by entering low power mode in an abnormal way:
    - Wait for the MCU to enter wfi mode before going to sleep and then enter low power mode. [d33fba65](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@580/diffs?commit_id=d33fba652f9848fed81d3d1db8d68af99b8c4896)
  * (B92)Fixed probabilistic crash caused by low retention ldo voltage. [d33fba65](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@580/diffs?commit_id=d33fba652f9848fed81d3d1db8d68af99b8c4896)
  * (B91/B92)Eliminates the risk that STATUS_GPIO_ERR_NO_ENTER_PM may be set to 1 in the return value of cpu_sleep_wakeup. [e503c4eb](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@719/diffs?commit_id=e503c4ebe3477ab15acaac67f8e45f95c55180a1) 
  * (B92)Fixed issue where pm_clr_irq_status()could mistakenly clear other interrupt flag bits. [69b24afa](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@717/diffs?commit_id=69b24afadb7e477214c194d69717e4a1d3249c3f)
* **audio**
  * (B92)Fixed an issue where the audio_set_stream0_dig_gain0() interface setting stream0 digital gain did not take effect. [f34468c2](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@660/diffs?commit_id=f34468c2bf3e26f98ef05a37bd4919538fd4ce7b)
  * (B92)Fixed an issue where repeated calls to the audio_power_on() interface resulted in audio function exceptions. [2f903fc6](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@715/diffs?commit_id=2f903fc61a8cb5b8b144c6e1c481513b86992de5)
* **clock**
  * (B91/B92)Fixed a risk that when users use clock_init() to switch between different clock frequencies, hclk/pclk/mspi_clk could exceed its maximum configurable frequency for a short time. [6a0b5cc2](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@668/diffs?commit_id=6a0b5cc277dc4ba4966ba53ea450a9c92882e67a)
  * (B92)Fixed a risk that when users use cclk_hclk_pclk_config() to switch cclk/hclk/pclk, hclk/pclk could exceed its maximum configurable frequency for a short time. [6a0b5cc2](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@668/diffs?commit_id=6a0b5cc277dc4ba4966ba53ea450a9c92882e67a)
  * (B92):pll_div_cclk_hclk_pclk_e: cclk/hclk/pclk has a certain multiple relationship, and unsupported relationships are masked. [2a1b07bd](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@687/diffs?commit_id=2a1b07bd6b20356b160ecdd74df1592cd50669f8)
* **uart**
  * (B91)When dma receives data, solve the problem that rxdone cannot be generated when the send length is greater than the receive length. [a853aaca](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@691/diffs?commit_id=a853aaca634913b7dbb559283e960febf5479871)
  * (B91)Solve the problem that DMA can't be sent after the program goes to suspend sleep and is awakened up. [b309dfbf](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@705/diffs?commit_id=b309dfbfd9bcb3c1c96984cea5ad09fa12f2c7f4)
  * (B91)Fixed issue where uart_clr_irq_status() could mistakenly clear other interrupt flag bits. [69b24afa](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@717/diffs?commit_id=69b24afadb7e477214c194d69717e4a1d3249c3f)
* **rf**
  * (B92)Fixed misconfiguration issue within the rf_set_ble_500K_mode driver interface. [46a18667](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@695/diffs?commit_id=46a18667e2dccef1c7add17893e66526089f20b6)
  * (B92)Fixed an issue where the rf_start_srx2tx parameter tick did not work resulting in an exception for sending and receiving packets. [f0cdfeb5](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@764/diffs?commit_id=f0cdfeb5dba0c4df171a0eaca544a3897bcf98ce)
  * (B91)Fixed the issue of incorrect return values for interfaces rf_aoa_aod_hdinfo_offset() and rf_aoa_aod_get_pkt_timestamp(). [04bd6d9c](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@770/diffs?commit_id=04bd6d9c1472433047ac243eb13353f6976ebbf8)
* **mdec**
  * (B91/B92)Fixed issue where mdec_clr_irq_status() could mistakenly clear other interrupt flag bits. [69b24afa](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@717/diffs?commit_id=69b24afadb7e477214c194d69717e4a1d3249c3f)
* **i2c**
  * (B92)Fixed issue where i2c_clr_irq_status() could mistakenly clear other interrupt flag bits. [69b24afa](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@717/diffs?commit_id=69b24afadb7e477214c194d69717e4a1d3249c3f)
* **pwm** 
  * (B92)Fixed issue where pwm_get_irq_status() could return incorrect interrupt status determination and could clear interrupt flag bits by mistake. [5a0e1014](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@700/diffs?commit_id=5a0e1014e2340b2a9c661ecc2d79c64247cbc48e)
* **gpio**
   * (B91)Fix the problem that the unneeded pin in uart_set_pin()/hspi_set_pin()/pspi_set_pin() is not initialized to NONE_PIN, which leads to abnormal PA0 function. [ef3ff6f1](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@753/diffs?commit_id=ef3ff6f194fc513802b98afd4263923445555e40)
* **flash**
  * (B91/B92)Fixed an exception issue in flash_write(), flash_write_otp(), flash_write_encrypt() functions that may be triggered by mistakenly setting the parameter len to 0. [291e8752](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@743/diffs?commit_id=291e8752e69460bc9d3d46e8629b9374d5348dcc)
* **adc**
  * (B92)Fix the problem that efuse_calib_adc_vref() interface didn't do the conversion when taking out offset as a negative number resulting in calibration error. [291e8752](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@743/diffs?commit_id=291e8752e69460bc9d3d46e8629b9374d5348dcc)
* **USB_Demo**
  * (B91/B92)Fixed a bug in USB enumeration where the device returned too much data when the host request length was less than the actual descriptor length. [4f97a6f1](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@762/diffs?commit_id=4f97a6f1f2be7b62310bc4061d194c8f9b0b5821)
  * (B91/B92)Fixed a bug where the HID descriptor returned too much data when the host requested an interface-specific descriptor. [4f97a6f1](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@762/diffs?commit_id=4f97a6f1f2be7b62310bc4061d194c8f9b0b5821)
* **TRAP_Demo**
  * (B91/B92)Fix compile error caused by case mixing in linux environment. [5131b7d0](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@612/diffs?commit_id=5131b7d09e0eb4e0cbea84c1ac9119da4018ce70)
  * (B91)Fix the issue that WFI mode can't be entered and woken up repeatedly when the global interrupt is turned off. [08c0ddab](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@595/diffs?commit_id=08c0ddabfb30e08ad2c50d0b7a33d1240ca4f600)
* **I2C_Demo**
  * (B92) When the slave  (I2C_STRETCH_MODE == I2C_STRETCH_DIS),interrupt is incorrectly enabled, sending or receiving messages is abnormal. [9ddf8348](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@589/diffs?commit_id=9ddf8348849f009574a4d5b7eee3edc6b927992c)
* **SPI_Demo**
  * (B92) spi_master_read_dma_plus()/spi_master_write_read_dma(): indicates whether to use dma_set_irq_mask instead. SPI_END_EN can only represent the completion of spi receiving, not the completion of dma work, to prevent abnormal situations. [7bdb43d4](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@598/diffs?commit_id=7bdb43d406e33ce6571372b0752b34a5df200d70)
* **UART_DEMO**
  * (B91/B92)When nodma receives data, uart_get_rxfifo_num() is used instead of uart_rx_trig_level to determine how much data is read at one time in the interrupt, which can solve the risk of data not being retrieved in time due to interrupt in the application and reduce the disturbance of fifo Pointers. [a853aaca](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@691/diffs?commit_id=a853aaca634913b7dbb559283e960febf5479871)

### BREAKING CHANGES 
* **i2c**
  * (B92) Merge clear related interfaces i2c_clr_fifo(i2c_buff_clr_e clr) and i2c_clr_irq_status(i2c_irq_clr_e status) into interface i2c_clr_irq_status(i2c_irq_status_e status). Correspondingly, delete interface i2c_clr_irq_status, delete enumerations i2c_buff_clr_e and i2c_irq_clr_e, and merge them into i2c_irq_status_e.
* **trap**
  * (B91/B92) The core_interrupt_enable() function calls the new interface core_mie_enable to enable MEI, and it no longer enables MTI and MSI.
  * (B91/B92) Since unused interrupt service routines take up too much RAM, add a new PLIC_ISR_REGISTER macro to allow applications to register PLIC interrupt service routines. Accordingly, delete the plic_isr.c file and remove the irq_source_e enumeration and replace it with irq_source_index.
  * (B92) Delete interface mtime_enable()/mtime_disable() and replace it with interface core_mie_enable/core_mie_disable with more comprehensive functionality (including mtime).
  * (B91/B92) The plic_preempt_feature_en() function adds a parameter of type core_preempt_pri_e to configure the interrupt nesting priority at which the MEI can be interrupted by the MSI and the MTI.
* **pm**
  * (B91/B92)pm_sleep_wakeup() function has removed the handling of the interrupt mask for the system timer (turned off before sleep and turned on after suspend wake-up), and now leaves the mask to the user for processing. If the user needs to use the mask, they can call the these two functions to set it: stimer_set_irq_mask（）and stimer_clr_irq_mask().
  * (B91/B92)Use PM_ANA_REG_POWER_ON_CLR_BUF0[bit2] (0x3a[2]) If this bit is 1, it means that the pm_sleep_wakeup function failed to clear the pm wake flag bit when using the deep wake source, and the software called sys_reboot(),The customer cannot change!
  * (B92)Structure type pm_r_delay_cycle_s has two new members: deep_xtal_delay_cycle and suspend_ret_xtal_delay_cycle.
* **IDE**
  * (B91)Re-modified the ide for b91 to TelinkIoTStudio, and the toolchain remains GCC7.

### Features
* **audio**
  * (B91)Add audio_codec_active() and audio_codec_set_micbias() interface to control micbias enable and voltage selection.
  * (B92)Add codec_0581 driver and example code.
* **rf**
  * (B91)Added fast settle related interfaces:
rf_rx_fast_settle_init();rf_tx_fast_settle_init();rf_tx_fast_settle_en();rf_tx_fast_settle_dis();rf_rx_fast_settle_en（）；rf_rx_fast_settle_dis();rf_get_ldo_trim_val();rf_set_ldo_trim_val();
rf_get_hpmc_cal_val(); rf_set_hpmc_cal_val();rf_get_dcoc_cal_val();
rf_set_dcoc_cal_val();
  * (B92)Added fast settle related interfaces:
rf_rx_fast_settle_init();rf_tx_fast_settle_init();rf_tx_fast_settle_en();rf_tx_fast_settle_dis();rf_rx_fast_settle_en（）；rf_rx_fast_settle_dis();rf_get_ldo_trim_val();rf_set_ldo_trim_val();
rf_get_hpmc_cal_val(); rf_set_hpmc_cal_val();rf_get_dcoc_cal_val();
rf_set_dcoc_cal_val();rf_get_rccal_cal_val();rf_set_rccal_cal_val();
rf_dis_hpmc_trim();rf_dis_ldo_trim();rf_dis_dcoc_trim();rf_dis_rccal_trim();
  * (B92)Added interface: rf_set_power_off_singletone();rf_aoa_aod_set_trx_mode();rf_aoa_aod_sample_point_adjust();rf_aoa_rx_ant_switch_point_adjust();rf_aod_tx_ant_switch_point_adjust();rf_aoa_aod_sample_interval_time();rf_aoa_aod_iq_data_mode();
* **trap**
  * (B91)Add machine time interrupt and software interrupt interfaces, and add corresponding examples.
* **pm**
  * (B92)Add pm_get_reboot_event() to determine the status of the current reboot. 
* **pm**
  * (B92)Add pm_set_active_vddo3() to set VDDO3 voltage.
* **gpio**
  * (B92)Add jtag_set_pin_en()/sdp_set_pin_en() interface.

* **TRAP_Demo**
  * (B92)Read the mcause register in the except_handler function.
* **USB_Demo**
  * (B92)Add mic and spk support for codec_0581.
  * (B92)Add WFI (wait for interrupt) and HSP (hardware stack protection) interfaces and add corresponding examples.
* **EMI_BQB_Demo**
  * (B92)emi carrieronly mode adds tone frequency hopping function.
  * (B92)emi tx burst mode adds the function of sending pkt+tone. 
* **I2C_Demo**
  * (B92)Add demo for i2c1_m(master) to communicate with b91m i2c slave.

### Refactoring
* **S**
  * (B92)Adjust the code to reduce the probability of misconfiguring SRAM.
  * (B91)In order to be consistent with B92, and to leave a margin for subsequent flash, the wait time for flash wake-up command to standby mode has been increased to 25us.
* **rf**
  * (B91/B92) Modify rf_set_power_level_index(); function definition to remove _attribute_ram_code_sec_.
  * (B91/B92) Add const keyword to rf_power_level_list table.
* **pm** 
  * (B91)Optimize the pm_sleep_wakeup function: switch the mspi clk to 24M rc clock before sleep, and advance the flash wake position before pll stabilizes.
  * (B91/B92)Tidy up the code and make sure that all functions called in the sleep function are ramcode.
  * (B92)Modify enumeration type pm_suspend_power_cfg_e: Delete the PM_POWER_AUDIO enumeration variable.
* **trap**
  * (B91/B92)The name of irq_source_index has been changed for the sake of multi-chip unification. b91/b92 is compatible with the previous name, and subsequent chips no longer support it.
* **flash**
  * (B91/B92)Changed the comment of parameter "addr" of flash_erase_sector() to: must be 0 or a multiple of 0x1000.
* **sys**
  * (B92)The _ASM_NOP_ definition adds the volatile keyword to prevent compiler optimization. Add the macros CLOCK_DLY_64_CYC and CLOCK_NOP_DLY_xUS that will be used in the program.
* **clock**
  * (B92)clock_set_32k_tick: Optimize the nop notation in the function.
* **spi**
  * (B91/B92)In order to optimize the distribution of memory within the struct, the struct member positions have been adjusted (enum members are placed in the back), without affecting functionality.
* **audio**
  * (B91/B92)In order to optimize the distribution of memory within the struct, the struct member positions have been adjusted (members with defined occupancy lengths and aligned members are placed in front, and enum members are placed in the back), without affecting functionality.
* **ALG_REG_Demo**
  * (B91)Optimize the code structure of demo to enhance reusability.
* **USB_Demo**
  * (B91/B92)Implement configurable SubFrameSize in the mic/spk interface descriptor.
  * (B91/B92)Add __attribute__((packed)) to USB-related structs to avoid functional exceptions when the -fpack-struct compile option is removed.
* **UART_DEMO**
  * (B91/B92)app.c/app_dma.c:add a macro define UART_MODULE_SEL to control which uart is selected.
  * (B92)app_dma_llp.c:1.add a macro define UART_MODULE_SEL to control which uart is selected; 2.to be consistent with B930, dma TC_MASK is used instead of uart UART_RXDONE_MASK.
* **ALL_Demo**
  * (B91/B92)Added common.c and common.h, put the definition of LED and KEY in common.h, defined platform_init interface in common.c, put the public initialization content in platform_init interface, and added the initialization content to set up pull-up for sws to prevent probabilistic crash.
  * (B91/B92)To clear up the warnings caused by warning flag -Wstrict-prototypes, the following demo files has been modified by adding a void parameter to the function without parameters:
    - ADC_Demo, AES_Demo, ALG_REG_Demo, AUDIO_Demo, AXON_Demo, Auto_Test_Demo, CTB_Demo, Charger_Demo, Coremark_Demo, DUT_Demo, Debug_Demo, Dhrystone_Demo, Display_Demo, EMI_BQB_Demo, Flash_Demo, GPIO_Demo, HADM_Demo, I2C_Demo, OTP_Demo, PKE_Demo, QDEC_Demo, RF_Demo, SKE_Demo, SPI_Demo, STimer_Demo, Swire_Demo, TRAP_Demo, Test_Demo, UART_Demo, USB_Demo, s7816_Demo
* **project**
  * (B92)Modified the B92 Project Configuration includes the following contents:
    - On the basis of the original warning flags(-Wall -Wextra -Wshadow -Werror), the following warning flags has been added: -Wimplicit-fallthrough -Wredundant-decls -Wcast-qual -Wsign-compare -Wunused-parameter -Wunused-variable -Wswitch -Wstrict-prototypes -Wmissing-field-initializers -Wpointer-arith -Wdeprecated-declarations -Werror=cpp -Wenum-conversion -Wpacked-not-aligned -Waddress-of-packed-member -Wundef
  - Add preprocessor defined symbols:
    - MCU_CORE_B91=0
    - MCU_CORE_B930=0
    - MCU_CORE_B95=0
    - MCU_CORE_B96=0

* **driver src**
  * (B92)To clear up the warnings caused by warning flag -Wstrict-prototypes, the following src files has been modified by adding a void parameter to the function without parameters:
    - chip/B92/drivers: analog.c/i2c.h/mspi.h/plic_sw.h/s7816.h
    - chip/B92/drivers/lib/include: hadm.h/hadm_drv.h/rf.h/swire.h
    - chip/usb_dbg: myudb.h/myudb_usb.c
  * (B91/B92)To clear up the warnings caused by warning flag -Wcast-qual, the following src files has been modified by adding a const keyword or removing the volatile keyword to the relevant variable:
    - chip/B91/drivers/lib/src/pke: pke.c 
    - chip/B91/drivers/lib/include/pke: pke.h
    - chip/B92/drivers/lib/src/pke: pke.c 
    - chip/B92/drivers/lib/include/pke: pke.h
    - chip/B92/drivers/lib/include/pke: eccp_curve.h
    - chip/B92/drivers/ext_peripherals/codec_0581: codec_0581.h
    - chip/B92/drivers: audio.h
  
### Performance Improvements
* **S**
  * (B92)To save power consumption, the wait time for flash wake up commands to standby mode is shortened when retention wake up.

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### Note

* 为了防止编译优化等级不一样导致的程序功能异常，将如下文件中的部分函数加了_always_inline/_attribute_ram_code_sec_optimize_o2_进行处理，此修改在这里进行整体说明，就不在后面各模块中分别说明了。
  - chip/B92/drivers/lib/include: flash_base.h/plic.h/pm.h/rf.h/sys.h.
  - chip/B92/drivers: analog.h/analog.c/audio.h/audio.c//clock.h/clock.c/core.h/dma.h/gpio.h/mspi.h/stimer.h.
  - common: compiler.h.
  - common/B92: exception.c.
* 清理了代码中存在的中文字符，涉及到以下文件：
  - chip/B92/drivers: audio.c/audio.h/i2c.c/i2c.h/spi.h.
  - chip/B91/drivers/lib/include: pm.h.
  - chip/B92/drivers/lib/include: pm.h.
  - demo/vendor/AUDIO_Demo/AUDIO_V1.1/AUDIO_Demo: app_codec_0581.c/app_i2s.c.
  - demo/vendor/DUT_Test: dut_rf_frequency_offset_calib_slave.c.
  - demo/vendor/Flash_Demo: app.c.
  - demo/vendor/OTP_Demo: app.c.
  - demo/vendor/TRAP_Demo: app.c.

### Bug Fixes
* **trap**
  * (B91/B92)plic_set_threshold, core_interrupt_enable,core_interrupt_disable 和 core_restore_interrupt 接口，操作 PLIC 寄存器可能未成功，导致中断优先级功能可能出现异常，加入fence指令修复该问题。 [c97214d6](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@617/diffs?commit_id=c97214d640478e3dca1dd1b828b2cb490eab130c)
  * (B91/B92)修复了同时使能如下配置时导致的 PLIC 阈值被设置为 0 的异常问题： [e0b8115b](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@613/diffs?commit_id=e0b8115be1d294c548ba1f56ae2e86abade31d88)
    - plic_set_threshold 设置为非 IRQ_PRI_NUM0 值;
    - 调用函数 plic_preempt_feature_en 使能了中断抢占功能;
    - flash_plic_preempt_config 的 preempt_en 设置为1。
* **flash**
  * (B92)flash_read_data_decrypt_check/flash_dread_decrypt_check/flash_4read_decrypt_check:调用以上接口后，误将预取指令关闭，这个版本将其修复打开。 [2242c4e0](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@620/diffs?commit_id=2242c4e0815369707030eea6e2b20ff128dc64e2)
  * (B91/B92)flash_get_lock_block_midxxxx:获取lock保护区域错误，这个版本将其修改。 [c6395c73](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@622/diffs?commit_id=c6395c731d56d4419fe0f868e6c08d6c126fcb06)
* **pm**
  * (B92)pm_sleep_wakeup:修复了进入低功耗模式的方式不正常而导致的概率性死机问题：
    - 在进睡眠前等待MCU进入wfi模式后再进入低功耗模式。 [d33fba65](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@580/diffs?commit_id=d33fba652f9848fed81d3d1db8d68af99b8c4896)
  * (B92)修复了因retention ldo电压偏低而导致的概率性死机问题。 [d33fba65](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@580/diffs?commit_id=d33fba652f9848fed81d3d1db8d68af99b8c4896)
  * (B91/B92)规避了cpu_sleep_wakeup的返回值中STATUS_GPIO_ERR_NO_ENTER_PM 可能会被异常置为1的风险。 [e503c4eb](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@719/diffs?commit_id=e503c4ebe3477ab15acaac67f8e45f95c55180a1)
  * (B92)修复了pm_clr_irq_status()可能会误清其他中断标志位的问题。 [69b24afa](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@717/diffs?commit_id=69b24afadb7e477214c194d69717e4a1d3249c3f)
* **audio**
  * (B92)修复了 audio_set_stream0_dig_gain0() 接口设置 stream0 数字增益不生效的问题。 [f34468c2](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@660/diffs?commit_id=f34468c2bf3e26f98ef05a37bd4919538fd4ce7b)
  * (B92)修复了重复调用 audio_power_on() 接口导致音频功能异常的问题。 [2f903fc6](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@715/diffs?commit_id=2f903fc61a8cb5b8b144c6e1c481513b86992de5)
* **clock**
  * (B91/B92)修复了用户使用clock_init()切换不同时钟频率时,可能导致hclk/pclk/mspi_clk有短时间超出其最大可设置频率的风险。 [6a0b5cc2](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@668/diffs?commit_id=6a0b5cc277dc4ba4966ba53ea450a9c92882e67a)
  * (B92)修复了用户使用cclk_hclk_pclk_config()切换cclk/hclk/pclk频率时，可能导致hclk/pclk有短时间超出其最大可设置频率的风险。 [6a0b5cc2](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@668/diffs?commit_id=6a0b5cc277dc4ba4966ba53ea450a9c92882e67a)
  * (B92):pll_div_cclk_hclk_pclk_e: cclk/hclk/pclk存在一定的倍数关系，将不支持的关系进行屏蔽。 [2a1b07bd](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@687/diffs?commit_id=2a1b07bd6b20356b160ecdd74df1592cd50669f8)
* **uart**
  * (B91)当dma接收数据时，解决发送长度大于接收长度时rxdone无法产生的问题。 [a853aaca](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@691/diffs?commit_id=a853aaca634913b7dbb559283e960febf5479871)
  * (B91)解决程序进入睡眠被唤醒后DMA无法发送的问题。 [b309dfbf](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@705/diffs?commit_id=b309dfbfd9bcb3c1c96984cea5ad09fa12f2c7f4)
  * (B91)修复了uart_clr_irq_status()可能会误清其他中断标志位的问题。 [69b24afa](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@717/diffs?commit_id=69b24afadb7e477214c194d69717e4a1d3249c3f)
* **rf**
  * (B92)修复了 rf_set_ble_500K_mode驱动接口内配置错误问题。 [46a18667](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@695/diffs?commit_id=46a18667e2dccef1c7add17893e66526089f20b6)
  * (B92)修复了rf_start_srx2tx参数tick不起作用导致收发包异常的问题。 [f0cdfeb5](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@764/diffs?commit_id=f0cdfeb5dba0c4df171a0eaca544a3897bcf98ce)
  * (B91)修复了接口rf_aoa_aod_hdinfo_offset()和rf_aoa_aod_get_pkt_timestamp()返回值错误问题。 [04bd6d9c](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@770/diffs?commit_id=04bd6d9c1472433047ac243eb13353f6976ebbf8)
* **mdec**
  * (B91/B92)修复了mdec_clr_irq_status()可能会误清其他中断标志位的问题。 [69b24afa](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@717/diffs?commit_id=69b24afadb7e477214c194d69717e4a1d3249c3f)
* **i2c**
  * (B92)修复了i2c_clr_irq_status()可能会误清其他中断标志位的问题。 [69b24afa](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@717/diffs?commit_id=69b24afadb7e477214c194d69717e4a1d3249c3f)
* **pwm** 
  * (B92)修改了pwm_get_irq_status()可能返回错误的中断状态判断以及会误清中断标志位的问题。 [5a0e1014](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@700/diffs?commit_id=5a0e1014e2340b2a9c661ecc2d79c64247cbc48e)
* **gpio**
  * (B91)修复uart_set_pin()/hspi_set_pin()/pspi_set_pin()中不需要使用的pin没有被初始化为NONE_PIN而导致PA0功能异常的问题。 [ef3ff6f1](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@753/diffs?commit_id=ef3ff6f194fc513802b98afd4263923445555e40)
* **flash**
  * (B91/B92)修复了flash_write()、flash_write_otp()、flash_write_encrypt()函数，误将参数len设置为0可能触发的异常问题。 [291e8752](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@743/diffs?commit_id=291e8752e69460bc9d3d46e8629b9374d5348dcc)
* **adc**
  * (B92)修复efuse_calib_adc_vref()接口取出offset为负数时没做转换导致校准错误的问题。 [291e8752](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@743/diffs?commit_id=291e8752e69460bc9d3d46e8629b9374d5348dcc)
* **USB_Demo**
  * (B91/B92)修复了 USB 枚举时，host 请求长度小于实际描述符长度时，device 返回过多数据的 bug。 [4f97a6f1](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@762/diffs?commit_id=4f97a6f1f2be7b62310bc4061d194c8f9b0b5821)
  * (B91/B92)修复了主机请求接口特殊描述符时， HID 描述符返回数据过多的 bug。 [4f97a6f1](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@762/diffs?commit_id=4f97a6f1f2be7b62310bc4061d194c8f9b0b5821)
* **TRAP_Demo**
  * (B91/B92)修复在 linux 环境下由大小写混用引起的编译错误。 [5131b7d0](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@612/diffs?commit_id=5131b7d09e0eb4e0cbea84c1ac9119da4018ce70)
  * (B91)修复当全局中断关闭时，WFI 模式无法重复进入与唤醒的问题。 [08c0ddab](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@595/diffs?commit_id=08c0ddabfb30e08ad2c50d0b7a33d1240ca4f600)
* **I2C_Demo**
  * (B92) 当slave端(I2C_STRETCH_MODE  == I2C_STRETCH_DIS),中断使能错误，导致收发异常。 [9ddf8348](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@589/diffs?commit_id=9ddf8348849f009574a4d5b7eee3edc6b927992c)
* **SPI_Demo**
  * (B92)spi_master_read_dma_plus()/spi_master_write_read_dma():判断是否结束使用dma_set_irq_mask代替；SPI_END_EN只能代表spi接收完成，不能代表dma是否工作完，防止出现异常情况。 [7bdb43d4](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@598/diffs?commit_id=7bdb43d406e33ce6571372b0752b34a5df200d70)
* **UART_DEMO**
  * (B91/B92)当nodma接收数据时，使用uart_get_rxfifo_num()替代uart_rx_trig_level判断在中断一次性读取多少数据，解决应用中中断被打断导致数据没有来得及取减少fifo指针紊乱的风险。 [a853aaca](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@691/diffs?commit_id=a853aaca634913b7dbb559283e960febf5479871)

### BREAKING CHANGES 
* **i2c**
  * (B92)将clear相关的接口i2c_clr_fifo(i2c_buff_clr_e clr)和i2c_clr_irq_status(i2c_irq_clr_e status)合并到接口i2c_clr_irq_status(i2c_irq_status_e status),对应的,删除接口i2c_clr_fifo,删除枚举i2c_buff_clr_e和i2c_irq_clr_e(合并到枚举i2c_irq_status_e)。
* **trap**
  * (B91/B92) core_interrupt_enable() 函数调用新增接口 core_mie_enable 使能 MEI，并且不再使能 MTI 和 MSI。
  * (B91/B92) 由于未使用中断服务函数占用 RAM 过大，所以新增一个 PLIC_ISR_REGISTER 宏让应用程序注册 PLIC 中断服务函数。相应地，删除 plic_isr.c 文件，并移除 irq_source_e 枚举，使用 irq_source_index 代替。
  * (B92) 删除接口 mtime_enable()/mtime_disable()，使用功能更全（包含mtime）的接口core_mie_enable/core_mie_disable 代替。
  * (B91/B92) plic_preempt_feature_en() 函数增加了一个 core_preempt_pri_e 类型的参数，该参数是为了配置 MEI 能否被 MSI 和 MTI 打断的中断嵌套优先级。
* **pm**
  * (B91/B92)pm_sleep_wakeup()函数中去掉了对于system timer中断mask的处理（睡眠之前关掉，suspend唤醒之后打开），现将该mask完全交由用户处理，如果用户需要使用该mask，可以调用这两个函数进行设置:stimer_set_irq_mask()和stimer_clr_irq_mask()。
  * (B91/B92)占用PM_ANA_REG_POWER_ON_CLR_BUF0[bit2]（0x3a[2]）如果该位为1，表示使用深度唤醒源时，pm_sleep_wakeup函数清除pm唤醒标志位失败，软件sys_reboot()，客户不能使用这个bit。
  * (B92)结构体类型pm_r_delay_cycle_s新增两个成员：deep_xtal_delay_cycle和suspend_ret_xtal_delay_cycle。
* **IDE**
  * (B91)重新修改b91的ide为TelinkIoTStudio，工具链仍然为GCC7。

### Features
* **audio**
  * (B91)新增 audio_codec_active() 和 audio_codec_set_micbias() 接口用来控制 micbias 使能和电压选择。
  * (B92)新增 codec_0581 驱动和示例代码。
* **rf**
  * (B91)增加了fast settle相关接口：
rf_rx_fast_settle_init();rf_tx_fast_settle_init();rf_tx_fast_settle_en();rf_tx_fast_settle_dis();rf_rx_fast_settle_en（）；rf_rx_fast_settle_dis();rf_get_ldo_trim_val();rf_set_ldo_trim_val();
rf_get_hpmc_cal_val(); rf_set_hpmc_cal_val();rf_get_dcoc_cal_val();
rf_set_dcoc_cal_val();
  * (B92)增加了fast settle相关接口：rf_rx_fast_settle_init();rf_tx_fast_settle_init();rf_tx_fast_settle_en();rf_tx_fast_settle_dis();rf_rx_fast_settle_en（）；rf_rx_fast_settle_dis();rf_get_ldo_trim_val();rf_set_ldo_trim_val();
rf_get_hpmc_cal_val(); rf_set_hpmc_cal_val();rf_get_dcoc_cal_val();
rf_set_dcoc_cal_val();rf_get_rccal_cal_val();rf_set_rccal_cal_val();
rf_dis_hpmc_trim();rf_dis_ldo_trim();rf_dis_dcoc_trim();rf_dis_rccal_trim();
  * (B92)新增接口：rf_set_power_off_singletone();rf_aoa_aod_set_trx_mode();rf_aoa_aod_sample_point_adjust();rf_aoa_rx_ant_switch_point_adjust();rf_aod_tx_ant_switch_point_adjust();rf_aoa_aod_sample_interval_time();rf_aoa_aod_iq_data_mode();
* **trap**
  * (B91)添加 mtime 和软件中断接口，并添加对应示例。
  * (B92)添加 WFI（等待中断）和 HSP（硬件堆栈保护）接口，并添加对应示例。
* **pm**
  * (B92)添加接口pm_get_reboot_event()判断reboot状态.
* **pm**
  * (B92)添加接口pm_set_active_vddo3()用于设置VDDO3的电压。
* **gpio**
  * (B92)添加了jtag_set_pin_en()/sdp_set_pin_en()接口。
* **TRAP_Demo**
  * (B92)except_handler 函数中读取 mcause 寄存器.
* **USB_Demo**
  * (B92)添加 codec_0581 的 mic 和 spk 功能支持。
* **EMI_BQB_Demo**
  * (B92)emi carrieronly模式新增tone跳频功能。
  * (B92)emi tx burst模式增加发送pkt+tone功能。
* **I2C_Demo**
  * (B92)添加 i2c1_m(master)与 b91m i2c slave通信的demo。

### Refactoring
* **S**
  * (B92)调整代码，减小配置错SRAM的概率。
  * (B91)为了和B92统一，也为了给后续的flash留有余量，flash唤醒命令到standby模式的等待时间增加到25us。
* **rf**
  * (B91/B92)修改rf_set_power_level_index();函数定义,删除_attribute_ram_code_sec_
  * (B91/B92)为rf_power_Level_list表添加const关键字
* **pm** 
  * (B91)优化pm_sleep_wakeup函数：睡眠前将mspi clk切换到24M rc时钟，flash唤醒位置提前到pll稳定之前。
  * (B91/B92)整理代码，确保睡眠函数中所有调用的函数都是ramcode。
  * (B92)修改枚举类型pm_suspend_power_cfg_e : 删除 PM_POWER_AUDIO 枚举变量.
* **trap**
  * (B91/B92)为了多芯片统一，修改了irq_source_index名称，b91/b92 对以前的名称做了兼容，后续芯片不再支持。
* **flash**
  * (B91/B92)修改了flash_erase_sector()的参数“addr”的注释为:必须是0或0x1000的倍数。
* **sys**
  * (B92)_ASM_NOP_定义添加volatile关键字，以防编译器优化。并新增程序中会用到的宏CLOCK_DLY_64_CYC和CLOCK_NOP_DLY_xUS。
* **clock**
  * (B92)clock_set_32k_tick优化函数中的nop写法。
* **spi**
  * (B91/B92)为了优化结构体内存分布，调整了结构体成员位置（将枚举成员放在后面），不影响功能。
* **audio**
  * (B91/B92)为了优化结构体内存分布，调整了结构体成员位置（将占用长度确定的成员和对齐的成员放在前面，枚举成员放在后面），不影响功能。
* **ALG_REG_Demo**
  * (B91)优化Demo的代码结构，增强复用性。
* **USB_Demo**
  * (B91/B92)实现mic/spk接口描述符中的SubFrameSize可配置。
  * (B91/B92)在USB相关结构体添加__attribute__((packed))，避免 -fpack-struct 编译选项去除后导致功能异常。
* **UART_DEMO**
  * (B91/B92)app.c/app_dma.c:添加宏定义UART_MODULE_SEL，通过该宏控制选择哪一路uart.
  * (B92)app_dma_llp.c:1.添加宏定义UART_MODULE_SEL，通过该宏控制选择哪一路uart; 2.为了代码统一，使用dma TC_MASK代替uart UART_RXDONE_MASK.
* **ALL_Demo**
  * (B91/B92)添加了common.c和common.h,将LED、KEY的定义放在common.h,在common.c定义platform_init接口，将公共的初始化内容放platform_init接口中，初始化内容新增了给sws设置上拉，以防概率性死机问题。
  * (B91/B92)为了处理由警告选项-Wstrict-prototypes带来的编译警告, 以下demo文件已经通过向无参函数声明中传入void进行了修改:
    - ADC_Demo, AES_Demo, ALG_REG_Demo, AUDIO_Demo, AXON_Demo, Auto_Test_Demo, CTB_Demo, Charger_Demo, Coremark_Demo, DUT_Demo, Debug_Demo, Dhrystone_Demo, Display_Demo, EMI_BQB_Demo, Flash_Demo, GPIO_Demo, HADM_Demo, I2C_Demo, OTP_Demo, PKE_Demo, QDEC_Demo, RF_Demo, SKE_Demo, SPI_Demo, STimer_Demo, Swire_Demo, TRAP_Demo, Test_Demo, UART_Demo, USB_Demo, s7816_Demo  
* **project**
  * (B92)修改了B92的工程配置，涉及到以下内容:
    - 在原有警告选项的基础上(-Wall -Wextra -Wshadow -Werror), 新增了以下警告选项: - -Wimplicit-fallthrough -Wredundant-decls -Wcast-qual -Wsign-compare -Wunused-parameter -Wunused-variable -Wswitch -Wstrict-prototypes -Wmissing-field-initializers -Wpointer-arith -Wdeprecated-declarations -Werror=cpp -Wenum-conversion -Wpacked-not-aligned -Waddress-of-packed-member -Wundef
    - 新增了预处理器符号定义:
      - MCU_CORE_B91=0
      - MCU_CORE_B930=0
      - MCU_CORE_B95=0
      - MCU_CORE_B96=0
* **driver src**
  * (B92)为了处理由警告选项-Wstrict-prototypes带来的编译警告, 以下源文件已经通过向无参函数声明中传入void进行了修改:
    - chip/B92/drivers: analog.c/i2c.h/mspi.h/plic_sw.h/s7816.h
    - chip/B92/drivers/lib/include: hadm.h/hadm_drv.h/rf.h/swire.h
    - chip/usb_dbg: myudb.h/myudb_usb.c
  * (B91/B92)为了处理由警告选项-Wcast-qual带来的编译警告, 以下源文件已经通过向相关变量添加const关键字或删除volatile关键字进行了修改:
    - chip/B91/drivers/lib/src/pke: pke.c 
    - chip/B91/drivers/lib/include/pke: pke.h
    - chip/B92/drivers/lib/src/pke: pke.c 
    - chip/B92/drivers/lib/include/pke: pke.h
    - chip/B92/drivers/lib/include/pke: eccp_curve.h
    - chip/B92/drivers/ext_peripherals/codec_0581: codec_0581.h
    - chip/B92/drivers: audio.h

### Performance Improvements
* **S**
  * (B92)为了节省功耗，在retention唤醒时，缩短了flash唤醒命令到standby模式的等待时间。

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

## V2.2.0

### Version

* SDK version: telink_b91m_driver_sdk V2.2.0.
* This version of the SDK supports B91(A0/A1/A2),B92(A1/A2) chips.
* The default configuration of LEDs and KEYs match the following hardware revisions:
*   B91     C1T213A20_V1_3_20200727
*   B92     C1T266A20_V1_3_20220722

### Note

* telink_b91m_driver_sdk v2.0, this version corrects spelling errors and resolves compilation warnings, so there are some CHANGES that affect compatibility, please read the BREAKING CHANGES section for more information that affects compatibility.

### BREAKING CHANGES

* **watchdog**
  * (B92)charger_clear_vbus_detect_status()/charger_get_vbus_detect_status() were renamed wd_turn_off_vbus_timer()/usb_get_vbus_detect_status().
* **audio**
  * (B92)audio_set_codec_stream0_path()/audio_set_codec_stream1_path()/audio_codec_swap_stream0_data()/audio_codec_swap_stream1_d ata() has all new sampling rate parameters.
  * (B91)The structure aduio_i2s_clk_config_t change to audio_i2s_clk_config_t.
  * (B92)The interface aduio_i2s_set_mclk change to audio_i2s_set_mclk.
* **sys**
  * (B92)gpio_voltage_e added to sys_init function to configure the gpio voltage type(GPIO_VOLTAGE_3V3/GPIO_VOLTAGE_1V8).
  * (B92)Modify 1P2 to 1P4 in the enumeration type power_mode_e.
* **i2c** 
  * (B91)The register reg_i2c_slave_strech_en change it to reg_i2c_slave_stretch_en.
  * (B92)The interface i2c_slave_strech_en/i2c_slave_strech_dis/i2c_master_strech_en/i2c_master_strech_dis change them to i2c_slave_stretch_en/i2c_slave_stretch_dis/i2c_master_stretch_en/i2c_master_stretch_dis separately.
  * (B92)The enumeration member FLD_I2C_MASTER_STRECH_EN/FLD_I2C_SLAVE_STRECH_EN change them FLD_I2C_MASTER_STRETCH_EN/FLD_I2C_SLAVE_STRETCH_EN separately.
* **spi**
  * (B91)The enumeration spi_nomal_3line_mode_e and the enumeration member SPI_NOMAL change them spi_normal_3line_mode_e and SPI_NORMAL(the spi_master_config interface is associated with this enumeration).
  * (B92)Remove the spi_pin_config_t structure，add gspi_pin_config_t and lspi_pin_config_t,
     change the parameter of gspi_set_pin function to gspi_pin_config_t pointer type, and change the parameter of lspi_set_pin function to gspi_pin_config_t pointer type.
* **rf**
   * (B91)(B92)The enumeration member FLD_RF_R_NOACK_RECNT_EN/FLD_RF_R_CMD_SCHDULE_EN change them FLD_RF_R_NOACK_RETRY_CNT_EN/FLD_RF_R_CMD_SCHEDULE_EN separately.
   * (B91)(B92)The register reg_rf_modem_sync_thre_ble change to reg_rf_modem_sync_thres_ble.
   * (B92)The rf_set_channel_fpga frequency setting function in FPGA verification phase was deleted and the rf_set_chn interface was used instead.
   * (B92)Updated rf energy meters for the latest supply voltage configurations.
   * (B91/B92)Removed the const keyword from the rf_power_Level_list table.
* **flash**
  * (B92)The interface flash_quad_page_pragram_encrypt change to flash_quad_page_program_encrypt.
* **usb**
  * (B91)(B92)The register reg_usb_ep8_send_thre change to reg_usb_ep8_send_thres.
* **calibration**
  * (B92)The calibration value interface user_read_flash_value_calib() is changed to calibration_func().
* **pm**  
  * (B92)Occupies PM_ANA_REG_POWER_ON_CLR_BUF0[bit1] (0x3a[1]) to mark whether restart caused by abnormal start-up has occurred, the customer cannot use this bit.
* **uart**
  * (B92)uart_get_rx_buff_cnt is changed to uart_get_rxfifo_rem_cnt.
  * (B92)Delete the uart_rts_auto_mode/uart_rts_manual_mode interface.
* **ide**
  * (B91)The IDE for B91 is changed to TelinkIoTStudio, and the toolchain remains GCC7.

  
### Bug Fixes

* **gpio**
  * (B92)The digital Pull-up resistor of PF [5:0] and PG [5:0] is not available, and these pins are prohibited in the interface of gpio_set_pullup_res_30k(). [ad91c3e5](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@566/diffs?commit_id=ad91c3e57719db168a95846f8022a0c7c9bf8ec5)
* **rf**
  * (B92)Fixed the issue that the RSSI value did not match the actual received energy. [435541cf](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@444/diffs?commit_id=435541cf3d9776581b57883579b54cb4421f08fd)
  * (B91/B92)Fixed the problem of incorrect setting of ctrim at some frequency points of rf_set_chn, and reduced the tx energy difference at different frequency points. [8ead48a7](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@541/diffs?commit_id=8ead48a7e05d90ee0cd64d68ef475f8275974b9f)
  * (B91/B92)The SETTLE_Time setting error caused by 4bit settle_time not taking effect when the rf_set_tx_settle_time interface is set, the SETTLE_time setting range is extended to 0xfff. [8ead48a7](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@541/diffs?commit_id=8ead48a7e05d90ee0cd64d68ef475f8275974b9f)
* **emi**
  * (B91/B92)Fixed inconsistency between rx packet length and dma fifo size causing FIFO data overflow to overwrite other RAM information. [95a0c226](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@450/diffs?commit_id=95a0c22606473f33a8f5032cf0eeb7660bd94a16)
* **audio**
  * (B92)The channel data exchange problem is solved when the sampling rate of DMIC is 44.1k and 48k. [2928be92](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@453/diffs?commit_id=2928be92d4f9dbd3b52f2633ae13356b3e100c43) 
* **spi**
  * (B92)Fixed the slave gpsi rx dma receiving the first data error. [03fdb77b](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@452/diffs?commit_id=03fdb77bfb4840573ff6bad797a1deea9ebb32ed)
* **mspi**
  * (B92)The related function is modified with ramcode, to avoid the risk that the mspi-related function may be compiled into the text segment and cause crash. [7ce63726](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@465/diffs?commit_id=7ce63726d14f7135e8efd37d7b183a6e52577bd2)
* **sys**
  * (B92)sys_reboot: the definition of sys_reboot is changed to sys.c, and the sys_reboot_ram interface is added. the processing of sys_reboot is stored in ram to avoid incorrect operations on flash when sys_reboot is called. [7ce63726](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@465/diffs?commit_id=7ce63726d14f7135e8efd37d7b183a6e52577bd2)
  * (B91/B92)The sys_reboot interface was rewritten to avoid crash due to prefetch and interruption. [1cd3cc0e](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@479/diffs?commit_id=1cd3cc0e1c14780aad3f729d8db6917ba44c66c9)
  * (B92)The power supply of sram is about 1.2V. Adjusting the voltage to the ram in different states can be maintained at 1.2V. [1cd3cc0e](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@479/diffs?commit_id=1cd3cc0e1c14780aad3f729d8db6917ba44c66c9)
  * (B92)Solve the problem that the crystal oscillator stability flag fails to cause the crash. If the start-up is abnormal, it will restart. Use PM_ANA_REG_POWER_ON_CLR_BUF0[bit1] to check whether the restart caused by the abnormal start-up has occurred. (It has been implemented in the driver layer, and does not require special calls from the application layer.) [406f518d](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@540/diffs?commit_id=406f518d43f134209d4dc9c81bc40523208a93ad)
  * (B92)The clock sources for configuring cclk, hclk, pclk, and mspiclk during initialization are all from 24M rc. [2b85e90e](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@551/diffs?commit_id=2b85e90e6f30097f0f400212951fca7712666936)
  * (B92)The risk of digital core voltages greater than the maximum operating voltage of 1.32V is avoided. The digital core voltage is configured at 1.2V. [cb5916dc](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@573/diffs?commit_id=cb5916dc4b5503b19cc92744e4a7471c3b88205c)
* **clock**
  * (B91)clock_init: added clock_init_ram interface to store the processing of clock_init in the ram to avoid possible machine crashes caused by improper operations during clock configuration. [7ce63726](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@465/diffs?commit_id=7ce63726d14f7135e8efd37d7b183a6e52577bd2)
* **uart**
  * (B92)uart_receive_dma interface directly uses UART0 instead of parameter uart_num, modify it. [f7cebf4e](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@516/diffs?commit_id=f7cebf4e152151ca130c1c3861eff0f856985b10)
* **gpio**
  * (B92)Modify the gpio_set_src_irq() configuration to resolved the problem that the group src level interrupt could not work properly.[e9581b0a](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@511/commits?commit_id=e9581b0a098b9230269a5389a98a82c9e4a90bb3)
* **dma** 
  * (B92/B91) Fix the problem that if the buff parameter in audio_rx/tx_dma_chain_init interface is in IRAM area(DRAM is not affected), then calling audio_get_rx_dma_wptr/audio_get_tx_dma_rptr interface will cause error.  Reason: The return value of convert_ram_addr_cpu2bus is written to the dma-related register,The value of the register is read out as input parameter of convert_ram_addr_bus2cpu,it will be calculated incorrectly. [cfcb91ef](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@543/diffs?commit_id=cfcb91ef95289d327a78c014a401705c53d7118a)
* **pwm**
  * (B91)In the pwm_clr_irq_status interface, fix the problem that the FLD_PWM0_IR_FIFO_IRQ interrupt flag bit is not cleared correctly. [e0dfb211](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@532/diffs?commit_id=e0dfb21137f0e1396618ac246e10626d941093e0)
* **pm**
  * (B92)Solved the problem of high current in suspend sleep caused by leakage caused by the failure to connect the up and down pull of sws. [eb6c0261](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@466/diffs?commit_id=eb6c0261101c513f228a1a9dbf02dc9832f088d6)
* **I2C_Demo**
  * (B92)The received packet data is abnormal due to a code logic error. [106435f3](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@443/diffs?commit_id=106435f316711e1b27c9b7a095969ec2e1fca7aa)
* **USB_Demo**
  * (B92)Fixed the problem of not turn off the 8s vbus timer after unplugging and reinserting the vbus while the power is on(Vbat supply). [b36d04e1](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@451/diffs?commit_id=b36d04e10302fd0eb09c30d9a5e41fb1bc533096)
  * (B91/B92)Fixed an issue that may enter an unexpected endpoint interrupt due to the endpoint interrupt mask being fully turned on by default.[2a22e068](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@454/diffs?commit_id=2a22e0684b524a11c22db86fe932164d56642ed6)
  * (B91)Fixed mic_demo MIC_DMA_CHN undefined and spk_demo #ifdef #endif not used in pairs bug. [a2efbbb2](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@498/diffs?commit_id=a2efbbb2853f979e84fc2dc0464ff0b55c827cbb)
### Features

* **usb**
  * (B92)Add set config and get config support when disable auto config.
* **pm**
  * (B92)Add the function of clearing the pm interrupt flag bit.
* **audio**
  * (B91)Added audio adc/dac 24k sampling rate configuration option to the audio_set_i2s_clock() function interface..
* **rf**
  * (B91/B92) Added interfaces rf_ldot_ldo_rxtxlf_bypass_en(), rf_ldot_ldo_rxtxlf_bypass_dis(), rf_set_rxpara() related to improving the sensitivity performance of the emi/bqb program at 24M multiplier frequency points.
  * (B92) Update the energy meter to support energy setting when the GPIO output voltage is 1.8V.
* **aes**
  * (B91/B92) Added interfaces to prevent conflicting AES encryption and decryption - aes_encrypt_bt_en and aes_decrypt_bt_en.
* **clock**
  * (B91/B92)Added the configuration of CCLK to 96M. 
  * (B92)When the PLL is 192M, add the function interface cclk_hclk_pclk_config() for adjusting the CCLK/HCLK/PCLK frequency and the corresponding enumeration pll_div_cclk_hclk_pclk_e. 
* **flash**
  * (B91/B92)In each flash, add the interface flash_get_lock_block_midxxx to return which area is currently locked in flash (also in midxxx_lock_block_e, Note When flash write protection is used, only the midxxx_lock_block_e enumeration value can be selected, so that the values returned by the flash_get_lock_block_midxxx interface are in midxxx_lock_block_e).
  * (B91/B92)In flash.h, the enumeration flash_mid_e is added,can use the enumeration value instead of flash_mid to increase readability.
  * (B91/B92)flash.h, add FLASH_SIZE_16M to flash_capacity_e.
* **efuse**
  * (B92)Add the interface efuse_calib_adc_vref() to read adc calibration values from efuse.
* **adc**
  * (B92)Add adc calibration value configuration interfaces adc_set_gpio_calib_vref()、 adc_set_gpio_two_point_calib_offset()、adc_set_vbat_calib_vref()和adc_set_vbat_two_point_calib_offset(), and optimize some comments.
* **all**
  * (B92)Add calibration_func() for all demo.
* **i2c**
  * (B91)Add interfaces related to slave/matser stretch:i2c_slave_stretch_en/i2c_slave_stretch_dis/i2c_slave_manual_stretch_en/i2c_slave_manual_stretch_clr/i2c_master_stretch_en/i2c_master_stretch_dis.
  * (B91)In i2c_master_init, the master stretch function is enabled by default (i2c_master_stretch_en), no matter whether the slave is stretch or not, the master side will not be abnormal.
  * (B92)In i2c_master_init, the master stretch function is enabled by default (i2c_master_stretch_en), no matter whether the slave is stretch or not, the master side will not be abnormal.
  * (B92)In i2c_master_init, the i2c_master_detect_nack_en function is turned on by default,no matter whether the slave sends an nack, the master is normal.
* **PM_Demo**
  * (B92)Add PM demo.
* **USB_Demo**
  * (B91)Add msc demo based on tinyusb.
* **EMI_BQB_Demo**
  * (B91)Added EMI_Demo initial configuration function and PA configuration method.
  * (B92)Added EMI_BQB_Demo, and support RF current test function.
* **Flash_Demo**
  * (B91/B92)Maintain flash_lock/flash_unlock interfaces(to determine whether the flash is locked or unlocked), and list all flash interfaces to avoid omissions at the application layer due to subsequent flash additions.
* **TRAP_Demo**
  * (B92)Add machine timer interrupt, software interrupt and add corresponding demo to TRAP_Demo.

### Refactoring

* **aes**
  * (B91/B92)Update the comment of the function interface aes_set_em_base_addr.
* **dma**
  * (B91/B92)Add a note for peripherals using dma: the src and dst addresses of dma must be four-byte aligned,otherwise the program will enter an exception.
  * (B91/B92)Add comments about peripherals used in conjunction with dma.
* **rf**
  * (B91/B92)Set the rf_set_chn function to the _attribute_ram_code_sec_noinline_ type according to the application requirements.
  * (B91/B92)Simplified the implementation of rf_update_internal_cap.
  * (B91/B92)Define rf_set_power_level_index in ram.
* **all**
* (B91/B92)Normalizes the naming of content related to private schemas.
* (B92)Clear all warning errors from DriverSDK.
* **adc**
  * (B91/B92)Add comments to g_adc_vref and corrected some interface comments.
* **gpio**
* (B92)Peripheral some functions pin is not used and not set to GPIO_NONE_PIN, resulting in pin set to PA0 by mistake, modify GPIO_NONE_PIN to 0 to optimize the problem.
* **audio**
* (B92)Audio_set_codec_stream0/1_path interface internal optimization.
* **project**
  * (B92)Add related warning options in Telink IoT Studio: -Wall,-Wextra,-Wshadow,-Werror, and clear related warnings and errors.Clear coding warnings, 
  * (B92)Add functions, jump configurations for various data structures.
  * (B91/B92)Remove compilation options: -Wno-gnu-zero-variadic-macro-arguments(gcc7 and gcc10 no longer support this option).
* **uart**
  *  (B92)uart_get_dma_rev_data_len:simplify the function logic while ensuring the function remains unchanged.
* **adc**
  * (B91)Adjust the position of adc_set_gpio_two_point_calib_offset(), and optimize some comments.
* **gpio/i2c/spi/stimer/pm**
  * (B91/B92):The gpio.h,i2c.h,spi.h,stimer.h add stdbool header files,modified for pm_wakeup_status_e pm_get_wakeup_src function returns. 
* **keyscan/stimer/watchdog/aes/irlearn/adc/lpc/ctb/charger/pwm/timer/gpio**
  * (B91/B92)Correct spelling errors.
* **pm**
  * (B92)Add comments on some gpio pins that cannot be used as a pm wake source.
* **PLIC_Demo**
  * (B91/B92)PLIC_demo merge to TRAP_Demo and delete PLIC_Demo.


### Performance Improvements

* **rf**
  * (B92)Optimize the sensitivity of BLE2M, Private 2M, zigbee, hybee mode.
* **sys**
  * (B92)Adjust each ldo inside the chip to set it to normal voltage gear.
  * (B92)Adjust the VDDO3 output to 1.8V or 3.3V.
* **pm**
  * (B91)Modify the pm_sleep_wakeup function to make suspend sleep time more accurate during long sleep.
* **adc**
  * (B91) Stricter determination of illegal values for ADC calibration values.
* **EMI_BQB_Demo**
  * (B91/B92) Use rf_ldot_ldo_rxtxlf_bypass_en(), rf_ldot_ldo_rxtxlf_bypass_dis(), rf_set_rxpara()
interfaces to improve the sensitivity performance of emi/bqb programs at 24M multiplier frequency points.
### Note

* N/A

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">


### 版本

* SDK版本: telink_b91m_driver_sdk V2.2.0。
* 此版本SDK支持 B91(A0/A1/A2),B92(A1/A2) 芯片。
* LED和KEY的默认配置匹配以下硬件版本:
*   B91     C1T213A20_V1_3_20200727
*   B92     C1T266A20_V1_3_20220722

### Note

* telink_b91m_driver_sdk V2.2.0,该版本会纠正拼写错误并解决编译警告，因此会有一些影响兼容性的修改，影响兼容性的部分，请详细阅读BREAKING CHANGES部分。

### BREAKING CHANGES
* **watchdog**
  * (B92)charger_clear_vbus_detect_status()/charger_get_vbus_detect_status()分别改名为wd_turn_off_vbus_timer()/usb_get_vbus_detect_status()。
* **audio**
  * (B92)audio_set_codec_stream0_path()/audio_set_codec_stream1_path()/audio_codec_swap_stream0_data()/audio_codec_swap_stream1_data()全部新增加了采样率的形参。
  * (B91)结构体aduio_i2s_clk_config_t改为audio_i2s_clk_config_t。
  * (B92)接口aduio_i2s_set_mclk改为audio_i2s_set_mclk。
* **sys**
  * (B92)sys_init函数新增gpio_voltage_e参数，用于配置gpio电压类型（GPIO_VOLTAGE_3V3/GPIO_VOLTAGE_1V8）。
  * (B92)将枚举类型power_mode_e中的1P2修改为1P4
* **i2c** 
  * (B91)寄存器reg_i2c_slave_strech_en改为reg_i2c_slave_stretch_en。
  * (B92)接口i2c_slave_strech_en/i2c_slave_strech_dis/i2c_master_strech_en/i2c_master_strech_dis分别改为 i2c_slave_stretch_en/i2c_slave_stretch_dis/i2c_master_stretch_en/i2c_master_stretch_dis。
  * (B92)枚举成员FLD_I2C_MASTER_STRECH_EN/FLD_I2C_SLAVE_STRECH_EN分别改为FLD_I2C_MASTER_STRETCH_EN/FLD_I2C_SLAVE_STRETCH_EN。
* **spi**
  * (B91)枚举名spi_nomal_3line_mode_e以及枚举成员SPI_NOMAL分别改为spi_normal_3line_mode_e和SPI_NORMAL(spi_master_config接口和该枚举有关)。
  * (B92)去除spi_pin_config_t结构体,新增gspi_pin_config_t，lspi_pin_config_t，
    将gspi_set_pin函数形参改为gspi_pin_config_t指针类型，将lspi_set_pin函数形参改为gspi_pin_config_t指针类型。  
* **rf**
   * (B91)(B92)枚举成员FLD_RF_R_NOACK_RECNT_EN/FLD_RF_R_CMD_SCHDULE_EN分别改为FLD_RF_R_NOACK_RETRY_CNT_EN/FLD_RF_R_CMD_SCHEDULE_EN。
   * (B91)(B92)寄存器reg_rf_modem_sync_thre_ble改为reg_rf_modem_sync_thres_ble。
   * (B92)删除FPGA验证阶段的频点设置函数rf_set_channel_fpga，改为使用rf_set_chn接口。
   * (B92)针对最新的供电电压配置，更新rf能量表。
   * (B91/B92)删除了rf_power_Level_list表的const关键字。
* **flash**
  * (B92)接口flash_quad_page_pragram_encrypt改为flash_quad_page_program_encrypt。
* **usb**
  * (B91)(B92)寄存器reg_usb_ep8_send_thre改为reg_usb_ep8_send_thres。
* **calibration**
  * (B92)校准值接口user_read_flash_value_calib()改为calibration_func()。
* **pm**
  * (B92)占用PM_ANA_REG_POWER_ON_CLR_BUF0[bit1]（0x3a[1]）标志是否发生过起振异常导致的重启，客户不能使用这个bit。 
* **uart**
  * (B92)uart_get_rx_buff_cnt改为uart_get_rxfifo_rem_cnt。
  * (B92)(B92)删除接口uart_rts_auto_mode/uart_rts_manual_mode。
* **ide**
  * (B91)B91的IDE更改为TelinkIoTStudio，工具链仍然为GCC7。
  

### Bug Fixes

* **gpio**
  * (B92)PF[5:0]和PG[5:0]的数字上拉电阻不可用，这些引脚在接口gpio_set_pullup_res_30k()中被禁止。 [ad91c3e5](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@566/diffs?commit_id=ad91c3e57719db168a95846f8022a0c7c9bf8ec5)

* **rf**
  * (B92)修复了rssi值与实际接收能量不符的问题。[435541cf](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@444/diffs?commit_id=435541cf3d9776581b57883579b54cb4421f08fd)
  * (B91/B92)修复了rf_set_chn部分频点ctrim设置错误的问题，减小不同频点上tx能量差异。[8ead48a7](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@541/diffs?commit_id=8ead48a7e05d90ee0cd64d68ef475f8275974b9f)
  * (B91/B92)解决rf_set_tx_settle_time接口设置settle时间时高4bit未生效导致settle time设置错误的问题，将settle时间的设置范围扩展到0xfff。[8ead48a7](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@541/diffs?commit_id=8ead48a7e05d90ee0cd64d68ef475f8275974b9f)
* **emi**
  * (B91/B92)修复了rx包长度和dma fifo大小之间不一致导致FIFO数据溢出覆盖其他RAM信息。[95a0c226](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@450/diffs?commit_id=95a0c22606473f33a8f5032cf0eeb7660bd94a16)
* **audio**
  * (B92)解决了DMIC在采样率为44.1k,48k时通道数据相互调换的问题。[2928be92](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@453/diffs?commit_id=2928be92d4f9dbd3b52f2633ae13356b3e100c43) 
* **spi**
  * (B92)修复slave端 gpsi rx dma接收第一笔数据会出错问题。[03fdb77b](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@452/diffs?commit_id=03fdb77bfb4840573ff6bad797a1deea9ebb32ed)
* **mspi**
  * (B92)mspi相关的函数增加ramcode修饰，避免了mspi相关函数可能编译到text段，造成死机的风险。[7ce63726](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@465/diffs?commit_id=7ce63726d14f7135e8efd37d7b183a6e52577bd2)
* **sys**
  * (B92)sys_reboot:将sys_reboot的定义改到sys.c中，并新增sys_reboot_ram接口，将sys_reboot的处理放在ram中，避免调用sys_reboot时引发对flash错误操作。[7ce63726](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@465/diffs?commit_id=7ce63726d14f7135e8efd37d7b183a6e52577bd2)
  * (B91/B92)重新写了sys_reboot接口，避免了因预取址和中断等因素引发死机的隐患。[1cd3cc0e](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@479/diffs?commit_id=1cd3cc0e1c14780aad3f729d8db6917ba44c66c9)
  * (B92)sram供电要求1.2V左右。调整不同状态下给ram供电的电压都可以保持在1.2V。[1cd3cc0e](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@479/diffs?commit_id=1cd3cc0e1c14780aad3f729d8db6917ba44c66c9)
  * (B92)解决晶振稳定标志位失灵导致死机的问题。 起振异常则重启，占用PM_ANA_REG_POWER_ON_CLR_BUF0[bit1]查询是否发生过起振异常导致的重启。（已在驱动层实现，不需要应用层特殊调用。）[406f518d](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@540/diffs?commit_id=406f518d43f134209d4dc9c81bc40523208a93ad)
  * (B92)初始化时配置cclk/hclk/pclk/mspiclk的时钟源都来源于24M rc。[2b85e90e](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@551/diffs?commit_id=2b85e90e6f30097f0f400212951fca7712666936)
  * (B92)避免了digital core电压大于最高工作电压1.32V的可能带来的风险。digital core电压配置为1.2V。[cb5916dc](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@573/diffs?commit_id=cb5916dc4b5503b19cc92744e4a7471c3b88205c)
* **clock**
  * (B91)clock_init:新增clock_init_ram接口，将clock_init的处理放在ram中，避免配置clock时不当操作引起死机隐患。[7ce63726](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@465/diffs?commit_id=7ce63726d14f7135e8efd37d7b183a6e52577bd2)
* **uart**
  * (B92)uart_receive_dma接口中有直接使用UART0,而不是参数uart_num，将其修改。[f7cebf4e](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@516/diffs?commit_id=f7cebf4e152151ca130c1c3861eff0f856985b10)
* **gpio**
  * (B92)修改gpio_set_src_irq()配置，解决了group src level中断无法正常工作的问题。[e9581b0a](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@511/commits?commit_id=e9581b0a098b9230269a5389a98a82c9e4a90bb3)
* **dma** 
  * (B92/B91)修复audio_rx/tx_dma_chain_init接口中传入的buff参数分配在IRAM时(DRAM不受影响)，再调用audio_get_rx_dma_wptr/audio_get_tx_dma_rptr接口会出错问题，原因：先调用convert_ram_addr_cpu2bus，其返回值写到dma相关寄存器后，再读出寄存器的值输入到convert_ram_addr_bus2cpu 其计算结果会出错。[cfcb91ef](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@543/diffs?commit_id=cfcb91ef95289d327a78c014a401705c53d7118a)
* **pwm**
  * (B91)在pwm_clr_irq_status接口中，修复FLD_PWM0_IR_FIFO_IRQ中断标志位不能正确清除问题。[e0dfb211](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@532/diffs?commit_id=e0dfb21137f0e1396618ac246e10626d941093e0)
* **pm**
  * (B92)解决了因sws未接模拟上下拉而漏电导致的suspend睡眠电流大的问题。[eb6c0261](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@466/diffs?commit_id=eb6c0261101c513f228a1a9dbf02dc9832f088d6)
* **I2C_Demo**
  * (B92)代码逻辑错误导致收包数据异常。[106435f3](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@443/diffs?commit_id=106435f316711e1b27c9b7a095969ec2e1fca7aa)
* **USB_Demo**
  * (B92)修复了在不断电的情况下(Vbat供电),重复拔插Vbus，vbus 8s复位定时器无法再次清除的问题。[b36d04e1](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@451/diffs?commit_id=b36d04e10302fd0eb09c30d9a5e41fb1bc533096)
  * (B91/B92)修复端点中断mask默认全部打开，可能导致进入非预期端点中断问题。[2a22e068](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@454/diffs?commit_id=2a22e0684b524a11c22db86fe932164d56642ed6)
  * (B91)修复了 mic_demo MIC_DMA_CHN 未定义和 spk_demo #ifdef #endif未成对使用的错误。[a2efbbb2](http://192.168.48.36/src/driver/telink_b91m_driver_src/merge_requests/@498/diffs?commit_id=a2efbbb2853f979e84fc2dc0464ff0b55c827cbb)
  

### Features

* **usb**
  * (B92)USB 手动配置模式下，支持获取配置命令和设置配置命令。  
* **pm**
  * (B92)增加清除pm中断标志位的函数接口。
* **audio**
  * (B91)在audio_set_i2s_clock()函数接口里增加audio adc/dac 24k采样率配置选项。
* **rf**
  * (B91/B92)添加了提升emi/bqb程序在24M倍数频点的sensitivity性能的相关接口rf_ldot_ldo_rxtxlf_bypass_en()、rf_ldot_ldo_rxtxlf_bypass_dis()、rf_set_rxpara()。
  * (B92)更新能量表以支持GPIO 输出电压为1.8V时的能量设置。
* **aes**
  * (B91/B92)新增防止冲突的AES加密和解密的接口-aes_encrypt_bt_en和aes_decrypt_bt_en。
* **clock**
  * (B91/B92)新增把CCLK为96M的配置。
  * (B92)PLL为192M时，增加调节CCLK/HCLK/PCLK频率的函数接口cclk_hclk_pclk_config() 和对应的枚举pll_div_cclk_hclk_pclk_e。  
* **flash**
  * (B91/B92)在每款flash中，添加接口flash_get_lock_block_midxxx，返回flash当前锁的是哪一块区域（同时在midxxx_lock_block_e中，添加注释说明flash写保护时只能选择。midxxx_lock_block_e的枚举值，使得flash_get_lock_block_midxxx接口返回的值都在midxxx_lock_block_e中）。
  * (B91/B92)flash.h中，新增枚举flash_mid_e，可以使用枚举值代替直接使用flash_mid，增加可读性。
  * (B91/B92)flash.h中，在flash_capacity_e中添加FLASH_SIZE_16M。
* **efuse**
  * (B92)新增从efuse读取adc校准值接口efuse_calib_adc_vref()。
* **adc**
  * (B92)新增adc校准值配置接口adc_set_gpio_calib_vref()、 adc_set_gpio_two_point_calib_offset()、adc_set_vbat_calib_vref()和adc_set_vbat_two_point_calib_offset()，并优化了部分注释。
* **all**
  * (B92)为所有demo添加calibration_func()功能。
* **i2c**
  * (B91) 新增slave/matser stretch功能相关接口 ：i2c_slave_stretch_en/i2c_slave_stretch_dis/i2c_slave_manual_stretch_en/i2c_slave_manual_stretch_clr/i2c_master_stretch_en/i2c_master_stretch_dis。
  * (B91) 在i2c_master_init中，默认将master stretch功能打开(i2c_master_stretch_en),无论对方slave是否stretch,master端都不会异常。
  * (B92) 在i2c_master_init中，默认将master stretch功能打开(i2c_master_stretch_en),无论对方slave是否stretch,master端都不会异常。
  * (B92) 在i2c_master_init中，默认打开i2c_master_detect_nack_en功能,无论对方slave是否发送nack,master端都不会异常。
* **PM_Demo**
  * (B92)添加 PM demo. 
* **USB_Demo**
  * (B91)基于 tinyusb 添加 U 盘 Demo。
* **EMI_BQB_Demo**
  * (B91)增加了EMI_Demo初始配置功能和PA配置方法。
  * (B92)增加了EMI_BQB_Demo,并支持RF电流测试功能。
* **Flash_Demo**
  * (B91/B92)给应用层维护两个接口flash_lock/flash_unlock（判断flash是否上锁还是解锁），将所有的flash列举出来，避免由于后续新增flash，应用层有遗漏。
* **TRAP_Demo**
  * (B92)添加 mtime 中断, 软件中断并在 TRAP_Demo 中添加相应的示例.

### Refactoring

* **aes**
  * (B91/B92)更新函数接口aes_set_em_base_addr的注释。
* **dma**
  * (B91/B92)添加使用dma的外设注释: dma的src和dst地址必须四字节对齐，否则程序进入异常。
  * (B91/B92)补充外设与dma结合使用的相关注释。
* **rf**
  * (B91/B92)根据应用需求将rf_set_chn函数设置为_attribute_ram_code_sec_noinline_类型。
  * (B91/B92)简化rf_update_internal_cap内部分实现。
  * (B91/B92)将rf_set_power_level_index定义在ram中。 
* **all**
  * (B91/B92)规范化与私有模式相关内容的命名。 
  * (B92)清除DriverSDK所有警告报错。
* **adc**
* (B91/B92)对g_adc_vref添加注释，并修正部分接口注释。
* **gpio**
* (B92)外设某些功能pin不用且未设为GPIO_NONE_PIN,导致pin误设置到PA0，修改GPIO_NONE_PIN为0优化该问题。
* **audio**
* (B92)audio_set_codec_stream0/1_path接口内部优化。
* **project**
  * (B92)工程配置下添加如下编译选项：-Wall,-Wextra,-Wshadow,-Werror，并清除警告报错。
  * (B92)解决特殊文件不能跳转问题。
  * (B91/B92)去除编译选项：-Wno-gnu-zero-variadic-macro-arguments(gcc7和gcc10已经不支持该选项)。
* **uart** 
  * (B92)uart_get_dma_rev_data_len:保证功能不变的情况下，简化功能逻辑。
* **adc**
  * (B91)调整adc_set_gpio_two_point_calib_offset()的位置，并优化了部分注释。
* **gpio/i2c/spi/stimer/pm**
  * (B91/B92)将gpio.h,i2c.h,spi.h,stimer.h添加stdbool头文件，pm_get_wakeup_src函数返回修改为pm_wakeup_status_e。
* **keyscan/stimer/watchdog/aes/irlearn/adc/lpc/ctb/charger/pwm/timer/gpio**
  * (B91/B92)纠正拼写错误。
* **pm**
  * (B92)添加注释说明不能用作pm唤醒源的一些gpio引脚
* **PLIC_Demo**
  * (B91/B92)将 PLIC_Demo 合并到 TRAP_Demo 并删除 PLIC_Demo。

### Performance Improvements

* **rf**
  * (B92)优化 BLE2M，Private 2M，zigbee，hybee模式的sensitivity。
* **sys**
  * (B92)调节芯片内部各个ldo，使其设置成正常电压档位。
  * (B92)调节VDDO3输出1.8V或者3.3V。
* **pm**
  * (B91)修改pm_sleep_wakeup函数，使长睡眠时suspend睡眠时间更准确。
* **adc**
  * (B91) 加严了ADC校准值的非法值判断。
* **EMI_BQB_Demo**
  * (B91/B92)使用rf_ldot_ldo_rxtxlf_bypass_en()、rf_ldot_ldo_rxtxlf_bypass_dis()、rf_set_rxpara()
接口，提升emi/bqb程序在24M倍数频点的sensitivity性能。


<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">


## V2.1.0-Beta

### Version

* SDK version: telink_b91m_driver_sdk V2.1.0-Beta.
* This version of the SDK supports B91(A0,A1,A2),B92(A1) chips.
* B92(added) supports USB/AUDIO/I2C/s7816//UART/QDEC/PWM/Timer/Stimer/PLIC/GPIO/SPI/PKE/AES/ANALOG/TRNG
* The default configuration of LEDs and KEYs match the following hardware revisions:
*   B91     C1T213A20_V1_3_20200727
*   B92     C1T266A20_V1_3_20220722

### BREAKING CHANGES

* **flash** 
  * (B91)Modify midxxxx_otp_block_e and midxxxx_lock_otp_e element name to change the unit K to B to avoid misleading OTP size.
* **watchdog**
  * (B91)The wd_clear interface only clears the watchdog count, but not the reset state of the watchdog.

### Bug Fixes

* **EMI_Demo**
  * (B91)Fixed the problem that the carrier signal cannot be amplified by the PA module under certain PA pin combinations.[e01a08e2](http://192.168.48.36/src/driver/telink_b91m_driver_src/commit/e01a08e240e16476a87cb7bdf618a77c18a331a5)
* **PM**
  * (B91)Solved the probabilistic crash problem caused by abnormal flash instruction fetch after suspend wakeup (must appear under certain software logic).[c3e12945](http://192.168.48.36/src/driver/telink_b91m_driver_src/commit/c3e12945fa99b7a73d98a0af96360e330c9b9ac9)
  * (B91)Solved the problem that the sleep time is incorrect due to a small probability that the total interruption time of the shutdown is not timely.[e66aca1a](http://192.168.48.36/src/driver/telink_b91m_driver_src/commit/e66aca1a1c3fa87d80bba50828437bc767c16088)
* **pwm**
  * (B91)pwm_clr_irq_status: when the pwm_clr_irq_status function is used to clear some pwm interrupts, other pwm interrupts may be cleared by mistake.[c796ae51](http://192.168.48.36/src/driver/telink_b91m_driver_src/commit/c796ae51712642ba0c17c2846a30b1669d54843d)
  * (B91)pwm_clr_irq_mask: the function of this interface is to clear mask. this interface does not take effect in the old version and has been modified in the new version.[c796ae51](http://192.168.48.36/src/driver/telink_b91m_driver_src/commit/c796ae51712642ba0c17c2846a30b1669d54843d)
* **dma**
  * (B91)struct dma_chain_config_t variable member added volatile modified: the interface pwm_set_tx_dma_add_list_element/audio_rx_dma_chain_init/audio_tx_dma_chain_init chain configuration is affected by compilation optimization, may cause the pwm/audio module can not work properly(In the use of the chain function scenario).[c796ae51](http://192.168.48.36/src/driver/telink_b91m_driver_src/commit/c796ae51712642ba0c17c2846a30b1669d54843d)
* **swire**
  * (B91)swire_master_read:fixed an issue with older versions of the swire_master_read interface that could get stuck when the slave did not respond.[a44b6ca6](http://192.168.48.36/src/driver/telink_b91m_driver_src/commit/a44b6ca6429a58d863099af8199720079a014c88)
* **uart**
  * (B91)uart_reset：in no_dma, the old version needs to call uart_clr_tx_done before setting the uart interrupt to clear the tx_done interrupt state, otherwise the call of uart_reset will cause tx_done interrupt by mistake, the new version changes the interface of uart_reset. there is no need to call uart_clr_tx_done in no_dma.[cd80a1b7](http://192.168.48.36/src/driver/telink_b91m_driver_src/commit/cd80a1b79975bcbe1ff91660f1c230a7fa1544d9)
* **lpc**
  * (B91)solves the problem that the LPC POWER DOWN configuration is incorrect.[74c85d0d](http://192.168.48.36/src/driver/telink_b91m_driver_src/commit/74c85d0d8a9f95a6152fd9910d086402ed5d5693)
* **rf**
  * (B91)Turn on the continue mode to reduce the probability of missynchronization and solve the packet loss problem caused by missynchronization[6108aba3](http://192.168.48.36/src/driver/telink_b91m_driver_src/commit/6108aba3868a18322396e74c25106bb2d631d121)
  * (B91)Fix per floor issue.[6108aba3](http://192.168.48.36/src/driver/telink_b91m_driver_src/commit/6108aba3868a18322396e74c25106bb2d631d121)
  
### Features

* **PLIC_Demo**
  * (B91)add WFI(Wait-For-Interrupt Mode) demo
* **GPIO_Demo**
  * (B91)Added the function of triggering interrupts by using the buttons that come with the development board.
* **vendor/common**
  * (B91)add 4M Flash Calibration.
* **RF**
  * (B91)Added PTA related interfaces and demos.
* **swire**
  * (B91)swire_read_set_timeout_tick/swire_read_get_timeout_tick: the default value of 300,000 stimer ticks is set for abnormal read timeout in swire_master_read. can be configured according to the read timing.
* **dp_through_swire**   
  * (B91)Add "DP_THROUGH_SWIRE_DIS" setting to enable and disable "dp_through_swire" function in startup file. 
* **watchdog**
  * (B91)Add the interface for the watchdog to clear the reset state - wd_clear_status.
  * (B91)Add the interface for reading the reset status of the watchdog -wd_get_status.
* **version** 
  * (B91)Add version section for SDK name and version info.
* **uart**
  * (B91)uart_set_pin: the original version set the uart tx/rx function, will be set at the same time, but the application will have a separate use of uart rx or tx function, add enum can choose to separate rx or tx function.
* **uart(demo)**
  * (B91)Add uart and pm combined with the sample code.
* **emi**
  * (B91)Added relevant processing for frequency offset calibration of 4M flash.
* **bqb**
  * (B91)use the uart_send_byte() function replaces bqb_uart_send_Byte() function.
  * (B91)Added relevant processing for frequency offset calibration of 4M flash.
 * **DUT_Demo** 
  * (B91)Users can develop fixture test programs according to their own needs. 
  
### Refactoring

* **plic**
  * (B91)adjusted the location of the plic_isr.c file
* **ALL_Demo**
  * (B91)All demos use the led and key of the telink development board by default, and delete the useless definitions of SW1 and SW2.
* **BQB_Demo**
  * (B91)Modified the writing method of obtaining the size of the flash capacity, which is consistent with the description of the flash capacity in flash.h.
* **EMI_Demo**
  * (B91)Adjusted the interface read_calibration_flash for reading calibration parameters.
* **Vendor/common/calibration**
  * (B91)Adjust user_calib_adc_vref and user_calib_freq_offset to be externally callable interfaces.
* **Swire**
  * (B91)Removed Swire_Demo and Swire.h files.

### Performance Improvements

* N/A

### Note

* (B92) There is a problem with PB0,A1 does not work  
* (B92) watchdoge for 32K is turned on by default and can be turned off by calling wd_32k_stop()  
* (B92) Vbus power supply (not Vbat), there will be muc reset after 8s, USB demo call charger_clear_vbus_detect_status() can be turned off 

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">


### 版本

* SDK版本: telink_b91m_driver_sdk V2.1.0-Beta。
* 此版本SDK支持 B91(A0,A1,A2),B92(A1) 芯片。
* B92(新增) 支持 USB/AUDIO/I2C/s7816//UART/QDEC/PWM/Timer/Stimer/PLIC/GPIO/SPI/PKE/AES/ANALOG/TRNG
* LED和KEY的默认配置匹配以下硬件版本:
*   B91     C1T213A20_V1_3_20200727
*   B92     C1T266A20_V1_3_20220722

### BREAKING CHANGES

* **flash**
  * (B91)修改modify midxxxx_otp_block_e 和 midxxxx_lock_otp_e元素名,将单位K改为B,避免误导OTP的大小。
* **watchdog**
  * (B91)wd_clear接口只清看门狗计数，不清看门狗的复位状态。

### Bug Fixes

* **EMI_Demo**
  * (B91)修复了某些PA pin脚组合下，Carrier信号不能被PA模块放大的问题。[e01a08e2](http://192.168.48.36/src/driver/telink_b91m_driver_src/commit/e01a08e240e16476a87cb7bdf618a77c18a331a5)
* **PM**
  * (B91)解决了suspend唤醒后，flash取指异常导致的概率性的死机问题（某种软件逻辑下必现）。[c3e12945](http://192.168.48.36/src/driver/telink_b91m_driver_src/commit/c3e12945fa99b7a73d98a0af96360e330c9b9ac9)
  * (B91)解决了因关总中断时间不及时，小概率地导致的睡眠时间不对的问题。[e66aca1a](http://192.168.48.36/src/driver/telink_b91m_driver_src/commit/e66aca1a1c3fa87d80bba50828437bc767c16088)
* **pwm**
  * (B91)pwm_clr_irq_status:在使用函数pwm_clr_irq_status清除pwm某个中断状态时，有可能会误清除其他pwm中断。[c796ae51](http://192.168.48.36/src/driver/telink_b91m_driver_src/commit/c796ae51712642ba0c17c2846a30b1669d54843d)
  * (B91)pwm_clr_irq_mask: 该接口功能是清mask，旧版本调用该接口不能生效，新版本已修正。[c796ae51](http://192.168.48.36/src/driver/telink_b91m_driver_src/commit/c796ae51712642ba0c17c2846a30b1669d54843d)
* **dma**
  * (B91)结构体dma_chain_config_t变量成员添加volatile修改：由于编译优化影响接口pwm_set_tx_dma_add_list_element/audio_rx_dma_chain_init/audio_tx_dma_chain_init链表的配置，可能导致pwm/audio模块不能正常工作（在使用了链表功能的场景下）。[c796ae51](http://192.168.48.36/src/driver/telink_b91m_driver_src/commit/c796ae51712642ba0c17c2846a30b1669d54843d)
* **swire**
  * (B91)swire_master_read接口：修复了旧版本，当slave无响应时，可能会卡死在swire_master_read接口的问题。[a44b6ca6](http://192.168.48.36/src/driver/telink_b91m_driver_src/commit/a44b6ca6429a58d863099af8199720079a014c88)
* **uart**
  * (B91)uart_reset接口：no_dma下，旧版本需要在设置uart中断之前调用uart_clr_tx_done清除tx_done中断状态，否则调用uart_reset导致误触发tx_done中断，新版本对uart_reset接口进行修改，无需在no_dma下调用uart_clr_tx_done.[cd80a1b7](http://192.168.48.36/src/driver/telink_b91m_driver_src/commit/cd80a1b79975bcbe1ff91660f1c230a7fa1544d9)
* **lpc** 
  * (B91)解决了LPC POWER DOWN配置错误的问题。[74c85d0d](http://192.168.48.36/src/driver/telink_b91m_driver_src/commit/74c85d0d8a9f95a6152fd9910d086402ed5d5693)
* **rf**
  * (B91)使能continue mode降低误同步概率，解决误同步造成的丢包问题。[6108aba3](http://192.168.48.36/src/driver/telink_b91m_driver_src/commit/6108aba3868a18322396e74c25106bb2d631d121)
  * (B91)修复per floor问题。[6108aba3](http://192.168.48.36/src/driver/telink_b91m_driver_src/commit/6108aba3868a18322396e74c25106bb2d631d121)
  
### Features

* **PLIC_Demo**
  * (B91)添加了WFI(Wait-For-Interrupt Mode) demo
* **GPIO_Demo**
  * (B91)新增使用开发板自带的按键来触发中断的功能。 
* **vendor/common**
  * (B91)添加4M flash calibration相关处理。
* **RF**
  * (B91)增加PTA相关接口及demo。
* **swire**
  * (B91)swire_read_set_timeout_tick/swire_read_get_timeout_tick:在swire_master_read中的读异常超时时间默认设置300000个stimer tick值，改为可以根据读时序进行配置。
* **dp_through_swire**  
  * (B91)启动文件中新增"DP_THROUGH_SWIRE_DIS" 配置用于打开或关闭"dp_through_swire"功能。 
* **watchdog**
  * (B91)增加看门狗清复位状态的接口-wd_clear_status。
  * (B91)增加读看门狗复位状态的接口-wd_get_status。
* **version** 
  * (B91)新增version段用于存放SDK name和version信息。
* **uart**
  * (B91)uart_set_pin:原有的版本设置uart tx/rx功能时，会同时进行设置，但应用中会有单独使用uart的rx或者tx功能，新增枚举可以选择单独设置rx或者tx功能。
* **uart(demo)**
  * (B91)添加uart和pm结合示例代码。
* **emi**
  * (B91)增加了对4M flash 频偏校准的相关处理。
* **bqb**
  * (B91)使用uart_send_byte()函数代替了bqb_uart_send_byte()函数。
  * (B91)增加了对4M flash 频偏校准的相关处理。
* **DUT_Demo** 
  * (B91)用户可根据自身需要开发夹具测试程序。
  
### Refactoring

* **plic**
  * (B91)调整了plic_isr.c文件的位置。
* **ALL_Demo**
  * (B91)所有的demo默认使用telink开发板的led和key，同时删掉了无用的SW1、SW2的定义。
* **BQB_Demo**
  * (B91)修改了获取flash容量大小的写法，与flash.h中关于flash容量的描述保持一致。
* **EMI_Demo**
  * (B91)调整了读校准参数的接口read_calibration_flash。
* **Vendor/common/calibration**
  * (B91)调整user_calib_adc_vref和user_calib_freq_offset为可被外部调用的接口。
* **Swire**
  * (B91)删除了Swire_Demo和Swire.h文件。

### Performance Improvements

* N/A

### Note

* (B92) PB0有问题,A1不能用
* (B92) 32K的watchdoge默认打开，调用wd_32k_stop()可以将其关掉
* (B92) Vbus供电(不是Vbat),8s后会有muc reset ，USB demo中调用charger_clear_vbus_detect_status()可以关掉

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">


## V2.0.0

### Version

* SDK version: telink_b91m_driver_sdk V2.0.0.
* This version of the SDK supports B91 A0, A1 and A2 chips.

### BREAKING CHANGES

* **project**
    * Modified the folder structure, using virtual folders in the project and linking to local folders through relative paths.
* **pke**
    * B91 adds the cases where the curves are 160, 192 and 224.
    * pke_get_irq_status, pke_clr_irq_status, pke_set_irq_mask, pke_clr_irq_mask, pke_set_microcode, pke_set_exe_cfg, pke_opr_start, pke_check_rt_code, pke_set_operand_width_pre, pke_set_operand_width_pre_mont, pke_calc_pre_width and pke_mont_calc_pre
* **swire**
    * A new parameter is added to the swire_sync interface and swire_set_swm_en interface to set swm gpio.
* **uart**
    * The uart_set_dma_rx_timeout interface is changed to uart_set_rx_timeout.
* **dma**
    * dma_mask is turned on by default, and it is cleared in sys_init, and there is no need to clear it again in the upper application.
* **i2c**
    * Before the i2c_master_write_read function, there is no stop between sending data and receiving data by default. After modification, you can choose whether there is a stop by using the interface i2c_master_send_stop.
* **pwm**
    * Before pwm_start can only open one at the same time by default, redefine the enumeration type, after modification, you can open multiple at the same time.
* **flash**
    * In order to be compatible with different Flash models, the Flash driver structure has been adjusted, and some Flash interface calling methods have been modified.
    * In order to be compatible with different types of Flash, flash_read_status and flash_write_status are not provided for external use. If you need to use the corresponding interface, you need to select the interface under the flash directory according to the mid (for example: flash_write_status_midxxxxxx).
    * The first parameter flash_mid of the interface int flash_read_mid_uid_with_check( unsigned int *flash_mid ,unsigned char *flash_uid) requires 4 bytes of space, and the second parameter requires 16 bytes of space.
    * Interface flash_lock, flash_unlock, flash_read_otp, flash_write_otp, flash_erase_otp, flash_lock_otp are replaced by flash_lock_midxxxxxx, flash_unlock_midxxxxxx, flash_read_otp_midxxxxxx, flash_write_otp_midxxxxxx, flash_miderase_otxxxxxx, flash_miderase_otxxx, xxx
    * Delete unused function interfaces: flash_erase_page, flash_erase_32kblock, flash_erase_64kblock, flash_erase_chip, flash_deep_powerdown, flash_release_deep_powerdown.
* **s7816**
    * Modify the meaning of the s7816_set_clk parameter, and change the parameter passed in to represent the frequency division number.
* **rf**
    * The previous function interface rf_set_tx_settle_time, rf_set_rx_settle_time set the time value to the parameter + 1, now the set value is consistent with the parameter.
* **pm**
    * pm_set_suspend_power() add a argument to select power down or power on usb/npe/baseband module before suspend.if power down,th sleep current will decrease,but need to re-init the module after wake up.three module all power down default.

### Bug Fixes

* **freertos**
    * Fixed the problem that the system would crash after being interrupted by a task while reading and writing the flash. Because const variables also access flash.
* **swire**
    * Modify the driving time of the swire_sync function interface.
    * Modify the swire_set_slave_id interface to prevent writing 0 first and then assigning the value when configuring the register. When the configuration is 0, abnormal signals may be generated and some risks may be generated.
* **flash**
    * Solve the problem that the unlock interface of flash will reset the four-wire configuration.
* **aes**
    * Modify the pointer of the aes data address to the offset address based on I-RAM minus the offset address of embase to I-RAM.
* **clock**
    * Modify the value of the corresponding position in the sys_pll_clk_e enumeration to the correct value of 60.
* **audio**
    * In mono mode, fixed the problem that the analog input (amic or line-in) does not work when switching channels.
    * When the channel is switched, the adc channel (adc1, adc2) of the corresponding codec also needs to be switched.
* **rf**
    * Fix the definition error of FLD_RF_IRQ_ALL in the enumeration of rf interrupt in B91.
    * Fixed the problem that the function rf_set_access_code_len only takes effect when the access code length is set to 4.
    * Fixed the function rf_set_rffe_pin that may cause the set pin to be in an unstable state during the setting process.
* **uart**
    * Fixed the problem caused by shared variables when UART0 and UART1 are working at the same time.
    * Modify the uart_set_pin interface and adjust the configuration sequence of gpio multiplexing function to avoid the generation of a signal from high to low to high when the uart pin multiplexing function is configured by the old version of the code.
    * Fixed the problem of incorrect calculation of dma receiving length in uart dma mode.
    * Modify the uart_reset interface to solve the problem that when uart is reset, the tx_done mask has been opened, and the tx_done interrupt will continue to enter.
    * Modify the uart_set_rx_timeout/uart_init interface to prevent writing 0 first and then assigning values ​​when configuring certain registers. When the configuration is 0, abnormal signals may be generated and some risks may be generated.
* **i2c**
    * Modify the internal implementation mechanism of the i2c_slave_read function, add the fifo software pointer, record the current fifo position, and avoid the slave always fetching data from the first address of the fifo when reading data, which may cause the software pointer and the hardware pointer to not correspond.
    * Modify the i2c_set_pin interface and adjust the configuration sequence of gpio multiplexing functions to avoid the generation of a signal from high to low to high when the i2c pin multiplexing function is configured by the old version of the code.
    * Modify the implementation method of the i2c_rx_irq_trig_cnt interface to avoid writing 0 first and then assigning the value when configuring the register, because when the configuration is 0, an error interrupt will be generated.
* **gpio**
    * Solved the problem of false interruption caused by incorrect configuration sequence when the rising edge triggers the interrupt when combined with the pull-up resistor.
    * After configuring IO as peripheral functions (such as I2C / SPI, etc.),then call the gpio_shutdown function to make the GPIO enter the shutdown mode. At this time, the function does not work.
* **spi**
    * Fixed the problem that the mixed use of SPI DMA mode and non-DMA mode will cause abnormal communication in DMA mode.
    * Fixed the problem that the SPI slave was powered on first and the CSN was floating, which caused an end interrupt.
    * The operation of clearing 0 and then writing the corresponding value is modified to a write to avoid possible abnormalities caused by the state when the register is written to 0.
    * The hspi_set_pin_mux() interface and pspi_set_pin_mux() interface modified part of the code sequence.
* **S7816**
    * Modify the s7816_set_clk interface to prevent writing 0 first and then assigning the value when configuring the register. When the configuration is 0, abnormal signals may be generated and some risks may be generated.
* **charger**
    * Fixed the problem that the charger repeatedly switched on and off during the USB charging process.
* **stimer**
    * Solve the problem that the stimer_disable interface cannot stop the stimer because the auto/manual mode is not distinguished.
* **dma**
    * The operation of clearing the reg_dma_ctrl register to 0 and then writing the target value is modified as a write to avoid abnormalities caused by writing 0 to the register.
    * Fixed the problem that any dma channel cannot be written to the dma register again when the transmission has not finished. Need to disable dma before performing the corresponding operation.
* **pm**
    * Fixed the problem that the program freezes during the suspend wakeup process when cclk is configured to 96M and pclk is configured to cclk's quarter-frequency 24M.
    * In DCDC_1P4_DCDC_1P8 mode, set the correct voltage level to avoid the risk of low voltage level of 2.8V which was used in the previous version. ( the voltage of some chips may be lower than the 2.5V required by the codec, which will affect the performance of the codec)
* **pwm(demo)**
    * In app_pwm_ir_dma.c, in pwm_ir_fifo_dma mode, the array subscript set 0 for each interrupt,otherwise, multiple interrupts will result in buff out-of-bounds access.
 * **plic** 
    * fix the problem that the plic_set_threshold() may not take effect.  
* **spi**
    * Solved the problem that sometimes compilation optimization will store the table of switch case statement in rodata segment. Encoding options add -fno-jump-tables.
* **sws_usb**
    * fix the issue that dp dm use as GPIO may cause unexpected error.firmware will disable swire through usb function,and you need to call usb_set_pin_en() function to enable it.

### Refactoring

* **spi**
    * Move spi_tx_dma_en and spi_rx_dma_en operations from demo to interface.
* **plic**
    * To facilitate application, move all interrupt handling functions to vendor/common/plic_isr.c.
* **gpio**
    * Turn on the jtag function in the gpio_init() function.
* **project**
    * The suffix of Debug file is uniformly revised to elf.
* **rf**
    * Normalizes the private schema keyword name.
    * Modify the internal implementation of rf_set_rx_timeout.
    * Separate the rx settle time setting from the rf_start_srx function and use it as the rf_set_rx_settle_time function.
* **audio**
    * Refactored audio_set_i2s_clock() function.
* **dma**
    * Refactored the function of setting DMA source address and destination address to make it compatible with addresses other than sram.
* **emi**
    * Delete mode3 in continue mode, which is debug mode. Does not affect the use, the function has been verified to be normal.
* **pke**
    * Adjust the structure of pke_demo (package the algorithm calculation part into a library), and adjust the structure of the files to be sealed into a library.
* **adc**
    * Modify the interface adc_set_ref_voltage and delete the repeated operation of setting the default reference voltage.
* **plic**
    * adjust core_interrupt_disable and core_restore_interrupt interfaces.
* **pwm(demo)**
    * In app_pwm_ir_dma.c, in pwm_chain_dma mode, modify the source addresses pointed to by nodes 1 and 2 so that the output waveform starts from buff0 and then buff1 alternately outputs.
* **license**
    * update license of related files from TELINK_BSD to TELINK_APACHE


### Features

* **emi**
    * Add test 0xaa and 0xf0 two data packets in tx burst mode, and control these two modes through bdt.
* **audio**
    * Added 192K sampling rate.
* **rf**
    * Added setting rf tx/rx mi modulation interface: rf_set_tx_modulation_index and rf_set_rx_modulation_index.
* **plic_demo**
    * Add the hardware stack protection (HSP) demo in the PLIC demo.
* **spi**
    * Add interfaces pspi_csn_pin_def_e pspi_change_csn_pin() and hspi_csn_pin_def_e hspi_change_csn_pin() for switching hardware CSN in multi-slave mode.
    * Add interface spi_master_write_read_full_duplex(), which is used for SPI full-duplex communication in MCU data transmission mode.
    * Add interface spi_master_read() for master read-only data.
    * Add macro definition SPI_SLAVE_READY in Demo. 1 means the slave_ready bit is used. The master will first ask if the slave is ready, and the slave will set this bit to 1 during initialization.
    * Add the spi_master_get_slave_ready() interface in the Demo, and the master sends instructions to read the ready status of the slave.
* **flash**
    * Add a four-wire read interface, a two-wire read interface, and a four-wire write interface.
* **adc**
    * Add the interface adc_get_gpio_calib_vref to obtain the reference voltage for single-point calibration.
    * Increase the value ADC_SAMPLE_FREQ_192K of the enumeration variable adc_sample_freq_e to select the ADC sampling rate of 192Khz.
    * Add interface adc_set_gpio_two_point_calib_offset to set the offset of two-point calibration.
* **vendor/common**
    * Added interface user_read_flash_value_calib for chip calibration (including ADC calibration and RF frequency offset calibration).
* **EMI_BQB_Demo**
    * Added the macro CLOSE_INTERNAL_CAP_EN to choose whether to close the internal capacitor.
    * Removed some unnecessary codes: Code for writing frequency offset value in EMI initialization;Temporary PA setting Code.
* **spi(demo)**
    * Added macro definition SPI_SLAVE_READY_TEST to test slave_ready function.

### Performance Improvements
* **IDE**
     * Add the compile command make -j${NUMBER_OF_PROCESSORS} to speed up the compilation.
* **plic**
     * Add the always_inline modification of the function plic_isr to reduce the size of the compiled bin file.
<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">


### 版本

* SDK版本: telink_b91m_driver_sdk V2.0.0。
* 此版本SDK支持B91 A0、A1和A2芯片。

### BREAKING CHANGES

* **project**
    * 修改了文件夹结构，工程中采用虚拟文件夹，并通过相对路径链接到本地文件夹。
* **pke**
    * B91增加了曲线为160，192和224的情况。
    * pke_get_irq_status、pke_clr_irq_status、pke_set_irq_mask、pke_clr_irq_mask、pke_set_microcode、pke_set_exe_cfg、pke_opr_start、pke_check_rt_code、pke_set_operand_width和pke_calc_pre_mont、pke_pre_calc_mont等接口删除。
* **swire**
    * swire_sync接口、swire_set_swm_en接口新添加一个参数，设置swm gpio。
* **uart**
    * uart_set_dma_rx_timeout接口改为uart_set_rx_timeout。
* **dma**
    * dma_mask默认是打开的，在sys_init中统一进行了清除，在上层的应用中不需要再次清除。
* **i2c**
    * i2c_master_write_read函数之前默认发送数据与接收数据中间是没有stop，修改之后，通过使用接口i2c_master_send_stop，可以选择是否有stop。
* **pwm**
    * pwm_start之前默认只能同时打开一个，重新定义枚举类型，修改之后，可以同时打开多个。
* **flash**
    * 为兼容不同的Flash型号，Flash驱动结构做了调整，修改了部分Flash接口调用方式。
    * 为兼容不同型号的Flash,flash_read_status、flash_write_status不提供给外部使用，需要使用对应接口时，需要根据mid去选择flash目录下的接口(例如：flash_write_status_midxxxxxx)。
    * 接口int flash_read_mid_uid_with_check( unsigned int *flash_mid ,unsigned char *flash_uid)的第一个参数flash_mid需要4个字节空间，第二个参数需要16byte空间。
    * 接口flash_lock、flash_unlock、flash_read_otp、flash_write_otp、flash_erase_otp、flash_lock_otp由flash_lock_midxxxxxx、flash_unlock_midxxxxxx、flash_read_otp_midxxxxxx、flash_write_otp_midxxxxxx、flash_erase_otp_midxxxxxx、flash_lock_otp_midxxxxxx替代。
    * 删除不用函数接口：flash_erase_page、flash_erase_32kblock、flash_erase_64kblock、flash_erase_chip、flash_deep_powerdown、flash_release_deep_powerdown。
* **s7816**
    * 修改s7816_set_clk参数含义，改为传入的参数就代表分频数。
* **rf**
    * 之前函数接口rf_set_tx_settle_time，rf_set_rx_settle_time设置时间值为参数 + 1，现在改为设置值与参数保持一致。
* **pm**
    * pm_set_suspend_power()接口添加一个参数用于选择进入suspend前是power down还是power on usb/npe/baseband。关闭模块时睡眠电流会减小，但是唤醒后需要重新初始化对应模块。默认全关。

### Bug Fixes

* **freertos**
    * 修复了在读写flash，被任务中断后会死机的问题。因为const 变量也访问 flash。
* **swire**
    * 修改swire_sync函数接口的驱动时间。
    * 修改swire_set_slave_id接口，防止配置寄存器时先写0，后赋值，由于配置为0时，可能产生异常信号导致一些风险。
* **flash**
    * 解决了flash的解锁接口会把四线配置复位的问题。
* **aes**
    * 修改aes数据地址的指针为基于I-RAM的偏移地址减去embase对I-RAM的偏移地址。
* **clock**
    * 修改sys_pll_clk_e枚举中对应位置的值为正确的60。
* **audio**
    * mono模式下，修复了模拟输入（amic或line-in）切换通道时不起作用问题。
    * 通道切换时，对应的codec的adc通道（adc1,adc2）也需作切换。
* **rf**
    * 修复B91中rf中断的枚举中关于FLD_RF_IRQ_ALL的定义错误。
    * 修复了函数rf_set_access_code_len只有在设置access code长度为4的时候才生效的问题。
    * 修复了函数rf_set_rffe_pin可能会导致设置的pin脚在设置过程中处于不定态。
* **uart**
    * 修复了UART0和UART1同时工作时，由于共享变量造成的问题。
    * 修改uart_set_pin接口，调整gpio复用功能配置顺序,避免旧版本代码写法配置uart pin脚复用功能时，产生一个由高到低再到高的信号。
    * 修复了uart dma模式下，计算dma接收长度错误的问题。
    * 修改uart_reset接口，解决当reset uart时，tx_done mask已经打开，会一直进入tx_done中断的问题。
    * 修改uart_set_rx_timeout/uart_init接口，防止在配置某些寄存器时先写0，后赋值，由于配置为0时，可能产生异常信号导致一些风险。
* **i2c**
    * 修改i2c_slave_read函数的内部实现机制，添加fifo软件指针，记录当前fifo的位置，避免slave读取数据时，总是从fifo的首地址取数据，可能导致软件指针与硬件指针没有对应。
    * 修改i2c_set_pin接口，调整gpio复用功能配置顺序,避免旧版本代码写法配置i2c pin脚复用功能时，产生一个由高到低再到高的信号。
    * 修改i2c_rx_irq_trig_cnt接口的实现方法，避免配置寄存器时先写0，后赋值，由于配置为0时，产生一个误中断。
* **gpio**
    * 解决了当配合上拉电阻，上升沿触发中断，由于配置顺序不对，导致误中断的问题。
    * 将IO配置为外设功能（比如I2c/SPI等）后，再调用gpio_shutdown函数让该GPIO进入shutdown模式，此时该函数不起作用。
* **spi**
    * 修复了SPI DMA模式和非DMA模式混用会造成DMA模式通信异常的问题。
    * 修复了SPI slave先上电，CSN浮空导致产生end中断的问题。
    * 先清0再写相应值的操作，修改为一次写入，避免寄存器写0时状态可能造成异常。
    * hspi_set_pin_mux()接口和pspi_set_pin_mux()接口修改了部分代码顺序。
* **S7816**
    * 修改s7816_set_clk接口，防止配置寄存器时先写0，后赋值，由于配置为0时，可能产生异常信号导致一些风险。
* **charger**
    * 修复了USB在充电过程中，charger反复开关的问题。
* **stimer**
    * 解决因为没有区分auto/manual模式而导致stimer_disable接口不能停止stimer的问题。
* **dma**
    * reg_dma_ctrl寄存器先清0再写目标值的操作，修改成一次写入，避免寄存器写0造成异常。
    * 修复了任一dma通道在传输还未结束时，不能再次写入dma寄存器的问题，需要先disable dma再进行相应的操作。
* **pm**
    * 修复了cclk配置为96M，pclk配置为cclk的四分频24M时，程序在suspend唤醒过程中，程序卡死的问题。
    * DCDC_1P4_DCDC_1P8模式下，设置正确的电压档位，规避之前版本使用电压低档位，可能造成2.8V电压偏低的风险。（某些芯片该电压可能会低于codec要求的2.5V，会影响codec性能）
* **pwm(demo)**
    * 在app_pwm_ir_dma.c中，模式PWM_IR_FIFO_DMA下，每次进中断需将数组下标归0，否则多次中断，导致buff越界访问;
* **plic** 
  * 修复 plic_set_threshold() 可能不生效的问题。
* **spi** 
  * 解决了有时编译优化会将switch case语句的表存放在rodata段的问题。编码选项添加-fno-jump-tables。
* **sws_usb** 
  * 解决当dp dm做GPIO使用时可能会导致异常错误的问题。firmware默认会disable swire through usb功能，当需要使用该功能时需要调用usb_set_pin_en接口。

### Refactoring
* **spi**
    * 将spi_tx_dma_en和spi_rx_dma_en操作从demo中移到了接口中。
* **plic**
    * 为了方便应用，将所有的中断处理函数移动到vendor/common/plic_isr.c。
* **gpio**
    * 在gpio_init()函数中打开jtag功能。
* **project**
    * Debug文件后缀统一修改为elf。
* **rf**
    * 规范化private模式关键字名称。
    * 修改rf_set_rx_timeout内部实现方式。
    * 将rx settle时间设置从rf_start_srx函数中分离出来作为 rf_set_rx_settle_time函数使用。
* **audio**
    * 重构audio_set_i2s_clock()函数。
* **dma**
    * 重构了设置dma源地址、目的地址函数，使其可以兼容除sram以外的其他地址。
* **emi**
    * 删除continue模式下的mode3，该模式为debug模式。不影响使用，已验证功能正常。
* **pke**
    * 将pke_demo结构进行调整（算法运算部分封装成库），对要封成库的文件进行结构调整。
* **adc**
    * 修改接口adc_set_ref_voltage，删除设置默认参考电压的重复操作。
* **plic**
    * 调整core_interrupt_disable和core_restore_interrupt接口。
* **pwm(demo)**
    * 在app_pwm_ir_dma.c中，模式PWM_CHAIN_DMA下，修改节点1和节点2指向的源地址，使得输出的波形从buff0开始再到buff1交替输出;
* **license**
    * 将相关文件的许可证从 TELINK_BSD 更新为 TELINK_APACHE


### Features
* **emi**
    * tx burst模式下添加测试0xaa和0xf0两种数据包，通过bdt控制这两种模式。
* **audio**
    * 增加了192K采样率。
* **rf**
    * 新增设置rf tx/rx mi调制接口：rf_set_tx_modulation_index和rf_set_rx_modulation_index。
* **plic_demo**
    * 在PLIC demo里添加硬件栈保护（HSP）demo。
* **spi**
    * 添加接口pspi_csn_pin_def_e pspi_change_csn_pin()和hspi_csn_pin_def_e hspi_change_csn_pin()，用于多slave模式下切换硬件CSN。
    * 添加接口spi_master_write_read_full_duplex(),用于MCU传输数据方式的SPI全双工通信。
    * 添加接口spi_master_read(),用于master只读数据。
    * 在Demo中添加宏定义SPI_SLAVE_READY。1表示使用slave_ready位，master会先询问slave是否准备好，slave会在初始化时将该位设置为1。
    * 在Demo中添加spi_master_get_slave_ready()接口，master发送指令读取slave的ready状态。
* **flash**
    * 增加四线读接口，增加两线读接口，增加四线写接口。
* **adc**
    * 增加接口adc_get_gpio_calib_vref，获取单点校准的参考电压。
    * 增加枚举变量adc_sample_freq_e的值ADC_SAMPLE_FREQ_192K，用于选择ADC采样率192Khz。
    * 增加接口adc_set_gpio_two_point_calib_offset，设置两点校准的offset。
* **vendor/common**
    * 增加接口user_read_flash_value_calib，用于芯片校准(包括ADC校准和RF频偏校准)。
* **EMI_BQB_Demo**
    * 增加了宏CLOSE_INTERNAL_CAP_EN，用来选择是否关闭内部电容。
    * 去除了一些不必要的代码：EMI初始化中写频偏值的代码；用于PA设置的临时代码。
* **spi(demo)**
    * 增加宏定义SPI_SLAVE_READY_TEST，用于测试slave_ready功能。
    
### Performance Improvements
* **IDE**
    * 添加编译命令make -j${NUMBER_OF_PROCESSORS}，增快编译速度。
* **plic**
    * 添加函数plic_isr的always_inline修饰，减少编译的bin文件大小。
    
---
## V1.5.0-Beta

### Version

* SDK version : telink_b91_driver_sdk v1.5.0-Beta.
* This version sdk support B91 A0，A1 and A2 chip.

### Bug Fixes

* **usb**
  * Fix the problem that usb_spk could not work when only USB_SPEAKER_ENABLE is turned on in USB_SPK Demo.
* **audio**
  * Correct spelling errors in "audio_buff" in AUDIO Demo.
  * Correct the data type definition error in the app_sin_data.h file in AUDIO_Demo.
* **spi**
  * Interface hspi_change_csn_pin()/pspi_change_csn_pin() have logic error, would configure the unused csn pin, the error has been fixed.And hspi_change_csn_pin()/pspi_change_csn_pin() has been deleted from the driver and moved to SPI_Demo.
  * Interface spi_slave_set_pin() have a pin configuration bug, the bug has been fixed.
  * Fixed the comment error of the hspi address length of the hspi_set_addr_len function.
* **rf**
  * Fixed the following problem: When using the function rf_clr_irq_status () to clear a certain rf interrupt status, other rf interrupts may  be cleared by mistake.
* **uart** 
  * add parameter of uart_num in function "uart_get_dma_rev_data_len() to distinguish UART0 and UART1".

### Features

* **freertos**
  * add freertos Demo

### Known issues

* N/A

### BREAKING CHANGES

* **flash**
  * In order to be compatible with other sdk, the flash_read_mid function used to pass in a buf pointer, and instead returns an unsigned int variable.
  * Mid is changed from 3byte to 4byte, and the highest byte is used to distinguish flashes with the same mid but different functions.

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">


### 版本

* SDK版本: telink_b91_driver_sdk v1.5.0-Beta。
* 此版本SDK支持B91 A0、A1和A2芯片。

### Bug Fixes

* **usb**
  * 修复在USB_SPK Demo中仅打开USB_SPEAKER_ENABLE时，usb_spk无法工作的问题。
* **audio**
  * 更正在AUDIO_DEMO中“audio_buff”中的拼写错误。
  * 更正在AUDIO_DEMO中app_sin_data.h文件中数据类型定义不符的错误。
* **spi**
  * Hspi_change_csn_pin()/Pspi_change_csn_pin() 接口有逻辑错误，会配置没有用到的csn引脚，该问题已经修复。并且Hspi_change_csn_pin()/Pspi_change_csn_pin()接口已经从Drvier中删除并移到了SPI_Demo中。
  * spi_slave_set_pin()接口引脚配置有错误，该问题已经修复。
  * 修复了hspi_set_addr_len函数的hspi地址长度的注释错误。
* **rf**
  * 修复了如下问题：在使用函数rf_clr_irq_status ()清除rf某个中断状态时，有可能会误清除其他rf中断。
* **uart**
  * 函数uart_get_dma_rev_data_len()增加参数uart_num区分UART0和UART1。

### Features

* **freertos**
  * 增加 freertos Demo

### Known issues

* N/A

### BREAKING CHANGES

* **flash**
  * 为了兼容其他sdk，flash_read_mid函数以前是传入一个buf指针，改为返回unsigned int型变量。
  * mid由3byte改为4byte,最高byte用于区分mid相同但是功能存在差异的flash。

---
## V1.4.0-Beta

### Version
* SDK version : telink_b91_driver_sdk v1.4.0-Beta.
* This version sdk support B91 A0，A1 and A2 chip.

### Bug Fixes

* **pm**
  * solve the problem that pragrem can not run when VBAT power supply is greater than 4.1V,and sys_int configure power mode as DCDC mode.
  * During the stability test, the program freezes after running for a period of time.
* **spi** 
  * spi enum SPI_MODE1、SPI_MODE2 definition as error value, fixed as correct value.
* **uart**
  * when close the irq in dma mode,the receive buffer maybe overflow if dma receive data continuous.

### Features

* **pwm**
  * add function interface "pwm_32k_chn_dis".
* **audio** 
  * Add the interface for selecting DAC output channel (audio_set_output_chn).
* **usb**
  * Add software to handle set_configuration control transmission.
  * Support usb cdc to send wMaxPacketSize (64bytes) length data.
* **uart** 
  * Add function uart_get_dma_rev_data_len() in DMA mode.
    

### Refactoring

* **spi** 
  * adjusted the initial process of LED in SPI_Demo.
* **audio**
  * Adjust the calls of i2c (control codec) and pwm (provide external clock) interfaces in audio applications.
* **usb/audio**
  * set the sampling rate of the DAC to 16k by default,In the mic_spk demo.

### Known issues

* N/A
### BREAKING CHANGES
* **audio**
  * Modify the audio_i2s_config function parameters, add audio_i2s_invert_config structure parameters to select i2s_lr_clk_invert and i2s_data_invert.

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### 版本

* SDK版本: telink_b91_driver_sdk v1.4.0-Beta。
* 此版本SDK支持B91 A0、A1和A2芯片。

### Bug Fixes

* **pm**
  * 解决VBAT供电高于4.1V且sys_int配置供电模式为DCDC时程序不能运行的问题。
  * 稳定性测试时，运行一段时间程序卡死的问题。
* **spi**
  * spi 的SPI_MODE1、SPI_MODE2枚举值定义错了，修复为了正确值。
* **uart**
  * DMA模式下关闭总中断时，如果UART仍在接收数据，有可能导致接收数组溢出。

### Features

* **pwm**
  * 添加函数接口pwm_32k_chn_dis。
* **audio**
  * 增加invert I2S CLK接口（audio_invert_i2s_lr_clk）。
* **usb**
  * 添加软件处理set_configuration控制传输。
  * 支持USB CDC发送wMaxPacketSize（64bytes）长度数据。
* **uart**
  * DMA模式增加函数uart_get_dma_rev_data_len()。


### Refactoring

* **spi** 
  * 调整了SPI_Demo中LED的初始化过程。
* **audio**
  * 调整AUDIO应用中i2c（控制codec）和pwm(提供外部时钟)接口的调用。
* **usb/audio**
  * 在mic_spk demo中将DAC的采样率默认设为16k。

### Known issues

* N/A

### BREAKING CHANGES

* **audio**
  * 修改audio_i2s_config function函数参数，新增audio_i2s_invert_config 结构体形参，设置i2s_lr_clk_invert 和i2s_data_invert。


---
## V1.3.1-Beta

### Version
* SDK version : telink_b91_driver_sdk V1.3.1-Beta.
* This version sdk support B91 A0，A1 and A2 chip.

### Bug Fixes
* **pm**:

 * Use digital register way to get 32k tick may read error tick,cause the wakeup time is incorrect with the setting time,the sleep time will very little or very big,will not wakeup ontime.

  + The previous configuration will cause the voltage on the VDD1V8 pin to be generally high during normal operation, about 3.0V~3.1V (the reason is that the previous configuration will cause the two power supplies to be powered at the same time), which may cause abnormal phenomena. The version is modified to the correct configuration. In the default configuration, the voltage on the VDD1V8 pin will be about 2.8V.

* **USB**:
  + The header file "stdDescriptors.h" is not case sensitive when included, so it is uniformly changed to "StdDescriptors.h"

* **AUDIO**:
      + In the function audio_set_dmic_pin(), fix the problem of possible errors in setting the dmic pin

### Known issues
* N/A
### BREAKING CHANGES
* **pwm**
   + Detailed description: add 32k clock calibration,the interface function(pwm_32k_chn_en) changes" =" to |=，to prevent reset other channels.

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### 版本

* SDK版本: telink_b91_driver_sdk V1.3.1-Beta。
* 此版本SDK支持B91 A0、A1和A2芯片。

### Bug Fixes

* **pm**:
  * 使用数字方式获取32k tick出错会导致设置的唤醒tick与预期不符，从而导致唤醒时间与设置的不相符，睡眠时间可能过小或者过大，可能会表现为不唤醒。
 + 之前的配置会导致正常工作时，VDD1V8引脚上的电压会普遍偏高，大概为3.0V~3.1V（原因是之前的配置会导致两个电源会同时供电），可能会造成异常现象，此版本修改为正确配置，默认配置下，VDD1V8引脚上的电压会是2.8V左右。

* **USB**:
    + 头文件"stdDescriptors.h",include时没有区分大小写，统一改成"StdDescriptors.h"


* **AUDIO**:
      + 在函数audio_set_dmic_pin()中，修复设置dmic pin可能出错问题

### Known issues
* N/A

### BREAKING CHANGES
* **pwm**
 + 添加32k时钟源校准，接口函数pwm_32k_chn_en修改，=改为|=，防止重置其他通道.

---

### Version



## V1.3.0-Beta

### Version
* SDK version : telink_b91_driver_sdk V1.3.0-Beta.
* This version sdk support B91 A0，A1 and A2 chip.

### Bug Fixes

* **pm**:
  * Solved the problem that the reboot state cannot be read after the reboot comes back, and the deep state is read only. The solution is to add a status "MCU_STATUS_REBOOT_DEEP_BACK" to the enumeration type "pm_mcu_status".
  * Solved the problem that the timer could not wake up after waking up several times when the function clock_cal_32k_rc() was not called.
  * Solved the problem that when the flash is configured with four wires, it cannot work normally after waking up from suspend mode.
* **clock**: 
  * Solved the problem of invalid kick with PD0 port when 32k xtal starts to vibrate.
* **adc**: 
  * Fix the sort bug of function adc_sort_and_get_average_code() in ADC_Demo.
  * Fix the problem that the adc_get_temperature()/adc_get_voltage() function in ADC_Demo may not get data for the first time.

### Features

* **swire**
  * add swire driver and demo.
* **cproject**: 
  * delete B91 keyword.
* **adc**
  * Added the 1/4 pre_scale parameter enum of the adc_set_scale_factor() function, and deleted the 1, 1/2, 1/8 pre_scale parameter enum.
* **pm** 
  * change the variable name g_pm_multi_addr ->g_pm_mspi_cfg.
    
  * Improved the problem of incorrect LED configuration during the suspend sleep current test in pm_demo.
* **audio** 
  * add audio_set_codec_wnf api.
  * add input_mode_select at line_in.
  * set all gain to 0db default in audio.c.
* **flash** 
  * add flash_set_xip_config function.
* **usb** 
  * add host speaker stop playback detection function in spk demo.
* **pwm**
  * add function interface pwm_32k_chn_update_duty_cycle.


### Known issues
* N/A
### BREAKING CHANGES
* **s7816**
  * modify the s7816_set_time(),delete the atr wait time in the function of coldreset and warmreset.

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### 版本

* SDK版本: telink_b91_driver_sdk V1.3.0-Beta。
* 此版本SDK支持B91 A0、A1和A2芯片。

### Bug Fixes

* **pm**:
  * 解决了reboot回来后不能读到reboot状态，只读到deep状态的问题。解决方案是在枚举类型"pm_mcu_status"中新增一种状态"MCU_STATUS_REBOOT_DEEP_BACK"。 
  * 解决了不调用函数clock_cal_32k_rc()时，timer唤醒几次后不能再唤醒的问题。
  * 解决了设置flash四线时，suspend唤醒后flash不能正常工作的问题。
* **clock**:
  * 解决了32k xtal起振时用PD0口kick无效的问题。
* **adc**:
  * 修复了ADC_Demo中的adc_sort_and_get_average_code()函数的排序问题。
  * 修复了ADC_Demo中的adc_get_temperature()/adc_get_voltage()函数第一次可能会采不到数据的问题。

### Features

* **swire**
  * 增加swire的驱动和demo。
* **cproject**:
  * 删除关键字B91。
* **adc**
  * 添加了adc_set_scale_factor（）函数的1/4 pre_scale参数枚举，并删除了1、1 / 2、1 / 8 pre_scale参数枚举。


* **pm**

  * 更改变量名称g_pm_multi_addr-> g_pm_mspi_cfg。
  * 改进了在pm_demo中的suspend睡眠电流测试过程中，指示灯配置错误的问题。

* **audio** 
  * 添加接口audio_set_codec_wnf。
  * 在line_in添加input_mode_select。
  * 在audio.c中将所有增益设置为0db默认值。

* **flash** 

  * 添加函数flash_set_xip_config 。

* **usb** 

  * 在spk_demo中添加主机扬声器停止播放的检测功能。

* **pwm**

  * 添加功能接口pwm_32k_chn_update_duty_cycle。




### Known issues
* N/A

### BREAKING CHANGES
* **s7816**

  * 修改函数s7816_set_time()，在coldreset和warmreset函数中删除atr等待时间。


---
## V1.2.0-Beta

### Version
* SDK version : telink_b91_driver_sdk V1.2.0-Beta.
* This version sdk support B91 A0 and A1 chip.

### Bug Fixes

* **uart** 

  * Fix the problem that the configuration function uart\_receive_dma cannot continue to receive data after UART suspend or reset UART

### Features
* **sys**
  * Modify the member name of the parameter enumeration vbat\_type\_e variable in the sys\_init function
* **watchdog**
    * Simplify the parameters of the wd\_set\_interval\_ms function, and no longer retain the parameter tick\_per\_ms
* **timer**
   * In the timer\_set\_mode function, the initial tick and capture tick are no longer configured and are encapsulated into two interfaces (timer\_set\_init\_tick, timer\_set\_cap_tick)
* **gpio** 
  * Modify default macro definition in gpio_default.h 
  * The corresponding enable function gpio\_irq\_en,gpio\_gpio2risc0\_irq\_en,gpio\_gpio2risc1\_irq\_en is no longer called in the gpio\_set\_irq,gpio\_set\_gpio2risc0\_irq,gpio\_set\_gpio2risc1\_irq function, which is flexibly called in the application layer
* **plic**
  * Delete the parameter of the function plic\_interrupt\_claim
* **other**  
  * Optimize the include structure of the header file, add Include paths in the project configuration options

### Known issues
* **32k xtal** 
  - 32k xtal can't be used on the A1 version chip
* **gpio** 
  - GPIO_PD0 can't be used on the A1 version chip
* **other**
  - Note (A1 version chip): Use 2.8V voltage to power the chip. When the power supply voltage is higher than 2.8V, the program may not run.
### BREAKING CHANGES
* N/A

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### Bug Fixes

* **uart** 

  * 修复UART suspend起来或reset UART后，配置函数uart\_receive\_dma不能继续接收数据问题

### 版本
* SDK版本: telink_b91_driver_sdk v1.2.0-Beta.
* 此版本SDK支持B91 A0和A1芯片.
### Features
* **sys**
  * 在sys\_init函数中修改枚举vbat\_type\_e类型的成员名称。
* **watchdog**
    * 简化wd\_set\_interval_ms函数的参数,参数period\_ms为间隔时间，不再保留参数tick\_per\_ms
* **timer**
  * 在timer\_set\_mode函数中,不再配置初始tick和capture tick，分别封装成两个接口（timer\_set\_init_tick,timer\_set\_cap\_tick）
* **gpio** 
  * 修改gpio_default.h默认宏定义
  * 在gpio\_set\_irq,gpio\_set\_gpio2risc0_irq/gpio\_set\_gpio2risc1\_irq函数中不再调用对应使能函数gpio\_irq\_en,gpio\_gpio2risc0\_irq\_en,gpio\_gpio2risc1\_irq\_en,在应用层里灵活调用
* **plic**
  * 删去函数plic\_interrupt\_claim的参数
* **other**  
  * 优化头文件包含结构，在工程配置选项里添加Include paths
### Known issues
* **32k xtal** 
   - 32k xtal 在A1版本芯片上不能使用。
* **gpio** 
  - GPIO_PD0在A1版本芯片上不能使用
* **其他**
  - 注意事项（A1版本芯片）：使用2.8V电压给芯片供电，供电电压高于2.8V时，程序有可能会跑不起来。

### BREAKING CHANGES
* N/A

---
## V1.1.0-Beta
### Version

* SDK version : telink_b91_driver_sdk v1.1.0-Beta.
* This version sdk support B91 A0 and A1 chip.

### Bug Fixes

* **pm**

  * Solved the problem of not being able to wake up when the sleep time is less than 950us.

  * Solved the problem that the sleep function cannot be awakened when the sleep function is called immediately within 500us after power on.

* **mdec**: 

  * Solved the problem of first interruption after initialization.

* **clock**: 

  * Solve the problem that the program sometimes stops in the clock initialization function (clock_init).

* **lpc**: 

  * Solved the problem of abnormal operation of lpc.

* **flash**: 

  * Remove the declaration of the function flash_read_mid_uid_with_check_ram. Added declaration of function flash_read_mid_uid_with_check.

  * Solved the problem of not being able to cross pages when writing flash across pages.

* **bqb:** 

  * fix the issue that could not send packets through instructions in initialization state.

* **rf:** 

  * Fixed an abnormal function of rf_set_rffe_pin function.

  * Modify the function rf_set_rx_dma and rf_set_tx_dma to adapt to sending and receiving long packets(up to 255 byte)

  * Modified the usage example of rx　interrupt. 

  * fix the issue that rf_set_pipe_access_code can not set 5-byte access code.

  * Fix the register setting error in the rf_set_preamble_len function.

  * Modify the access code of S2 and S8 mode to manual trigger.

* **emi** 

  * Fix the problem of zigbee mode 2480Mhz band edge can not pass the spec.
  * Fixed single carrier frequency offset in emi.

* **.s** 

  * Modified cstartup_b91_flash.S and cstartup_b91_ram.S file to reserve space. 

* **reboot&clock**

  * fix the issue that reboot will crash when hclk is half of cclk in pll_clk and pad24M_clk,need add a 

* **analog** 

  * fix a compile error in analog demo

* **spi** 

  * Simplify structure and macro definition naming, optimize SPI slave demo structure，fix compilation error

* **uart** 

  * Fix the issue that the mask might be overwritten by the set of bit width when the uart-init.

### Features
* **sys**

  * Add parameters vbat_v in the sys_init function.

* **sys_time**

  * Change CLOCK_16M_SYS_TIMER_CLK_XXX to SYSTEM_TIMER_TICK_XX.

* **pm** 

  * Increase the convergence calibration function of sleep time.

  * Increase USB wake-up function.

  * Increase the suspend sleep function.
  * add long sleep wakeup api.

* **bqb** 

  * add a macro to switch new/old setting ways to configure uart/cap/flash.

* **license** 

  * change the author to "Driver Group" and modify the license template to meet the requiements CI checking.

* **rf** 

  * Add ANT mode to rf demo.

  * update the function rf_set_chn and rf_set_ble_chn to support out-of-band frequency point setting

  * In order to facilitate the development of SDK, the DMA setting function related to RF is divided into several functions with single function, and added to the driver.

* **AES** 

  * optimize AES_set_mode apiuart:add Single line transceiver function

* **uart**

  * add UART-TXDONE/RXDONE interrupt in DMA mode in the chip version of A1 .

  * data of variable length is acceptable in uart-dma mode in the chip version of A1, the length of receive-date can be work out.

* **s7816**

  * add s7816 demo, can communicate with the equipment that support IS07816 protocol.

* **gpio**

  * add 30k-digital pull-up。

* **plic**

  * Optimized interrupt handling function structure in PLIC

* **i2c**

  * add function that the master sends a stop after detecting a NACK in the ID phase，then stops reading and writing。

  * Add tx_done interrupt in dma demo

* **audio**

  * In MONO mode, the input channel (left/right) can be selected

  * Add input channel acquisition mode selection (single-ended/differential)

  * Add configuration for ADC and DAC to work at different sampling rates（ADC=16K，DAC=48K）

* **spi**

  * Add 3line mode and master to multiple-slave function

* **adc**

  * Add ADC module  in the chip version of A1 which support DMA sampling mode and manual sampling mode, support Vbat\GPIO\Temperature sensor sampling

### Known issues
* **32k xtal** 
  - 32k xtal can't be used on the A1 version chip
* **gpio** 
  - GPIO_PD0 can't be used on the A1 version chip
* **other**
  - Note (A1 version chip): Use 2.8V voltage to power the chip. When the power supply voltage is higher than 2.8V, the program may not run.
### BREAKING CHANGES
* N/A

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### Bug Fixes

* **pm**  

  * 解决了睡眠时间小于950us时，不能唤醒的问题。 

  * 解决了上电500us内立即调用睡眠函数时无法唤醒的问题。

* **mdec**  

  * 解决了初始化后先进一次中断的问题。

* **clock**  

  * 解决了程序有时会停在时钟初始化函数（clock_init）中的问题。

* **lpc**  

  * 解决了lpc工作异常的问题。

* **flash**  

  * 去掉函数flash_read_mid_uid_with_check_ram的声明。新增函数flash_read_mid_uid_with_check的声明。

  * 解决了跨页写flash时，不能跨页的问题。

* **bqb** 

  * 修复了在初始化状态下，不能通过指令发包的问题。

* **rf** 

  * 修复了函数rf_set_rffe_pin功能异常 。

  * 修改函数参数rf_set_rx_dma ,rf_set_tx_dma以适应长包（最大长度255byte）

  * 修改rx interrupt使用示例

  * 修复了rf_set_pipe_access_code不能设置5byte长度的access code

  * 修复了rf_set_preamble_len函数中的寄存器设置错误

  *  修改S2,S8模式access code为手动触发

* **emi** 

  * 修复zigbee 2480Mhz边带不能过spec的问题
  * 修复单通频偏的问题

* **.s** 

  * 更新s文件以预留空间

* **reboot&clock** 

  * 修复当hclk等于1/2cclk时reboot出现宕机的问题。

* **analog** 

  * 修复analog_demo中的错误

* **spi** 

  * 精简结构体和宏定义命名，优化SPI slave demo结构，修复编译错误

* **uart** 

  * 修复UART初始化设置位宽时可能会覆盖掉mask的问题

### 版本
* SDK版本: telink_b91_driver_sdk v1.0.0-Beta.
* 此版本SDK支持B91 A0和A1芯片.
### Features
* **sys**

  * 在sys_init函数中添加参数vbat_v。

* **sys_time**

  * 将CLOCK_16M_SYS_TIMER_CLK_XXX更改为SYSTEM_TIMER_TICK_XX。

* **pm**

  * 增加睡眠时间的收敛校准功能。

  * 增加USB唤醒功能。 

  * 增加suspend睡眠功能。    
  * 新增长睡眠接口。

* **bqb** 

  * 增加了一个宏，用来选择新的或旧的方式来配置串口、CAP值以及适配的Flash大小。

* **license** 

  * 将License的作者统一改成了“Driver Group”以及统一调整了License的模板。    

* **rf** 

  * 添加ANT模式到rf demo中.

  * 更新设置channel的函数rf_set_chn和rf_set_ble_chn以支持带外频点设置

  * 为了方便SDK的开发将DMA设置函数拆分成几个功能单一的函数并添加到驱动中。

* **AES** 

  * 优化AES_set_mode接口uart:新增单线收发模式

* **uart**

  * A1版本芯片新增DMA模式UART-TXDONE/RXDONE中断。

  * A1版本芯片UART-DMA模式可以接收不定长的数据，并能计算出接收数据的长度

* **s7816**

  * 新增s7816模块，可与支持ISO7816协议的设备进行单线半双工通信。

* **gpio**

  * 新增30k数字上拉。

* **plic**

  * 在PLIC中优化了中断处理函数结构

* **i2c**

  * 增加了master在发ID阶段检测到NACK后发stop，并停止读写动作

  * 在dma demo中增加了tx_done中断。

* **audio**

  * MONO模式下，可选择输入通道（左/右)，默认只有左通道输出；

  * 增加了输入通道采集模式选择（单端/差分）

  * 新增ADC和DAC在不同采样率工作的配置（ADC=16K，DAC=48K）。

* **spi**

  * 新增3line模式和master对多slave功能。

* **adc**

  * A1版本芯片新增ADC模块，支持DMA采样模式和手动采样模式，支持Vbat\GPIO\Temperature sensor采样


### Known issues
* **32k xtal** 
   - 32k xtal 在A1版本芯片上不能使用。
* **gpio** 
  - GPIO_PD0在A1版本芯片上不能使用
* **其他**
  - 注意事项（A1版本芯片）：使用2.8V电压给芯片供电，供电电压高于2.8V时，程序有可能会跑不起来。

### BREAKING CHANGES
* N/A

---
## V1.0.0-Beta
### Version
* SDK version : telink_b91_driver_sdk v1.0.0-Beta.
* This version sdk support B91 A0 chip.
### Features
* AES/AUDIO/FLASH/LPC/MDEC/PKE/PM/PWM/RF/STIMER/TIMER/TRNG
* Interface:GPIO/I2C/SPI/UART/USB
### Known issues
* **pm** 
  - The suspend mode can't be used on the A0 version chip
  - In order to avoid the problem of abnormal overwrite sram in the A0 chip, a special treatment is added to the sys_init function 
    (if it is the A0 chip and it is the first power-on, it will enter deep, wake up after 100ms, and the program will be executed normally after wake-up)
* **gpio** 
  - GPIO_PD can't be used on the A0 version chip
* **uart** 
  - It is recommended to use the non-DMA mode. In the A0 version, the function of the DMA mode is defective. When receiving, the interrupt can be generated normally 
    only when the received data length is known.
* **clock**
  - The use of clock_init function needs to pay attention to two points:
   - CCLK_DIV2_TO_HCLK and HCLK_DIV4_TO_PCLK can’t be set at the same time
   - If the pm or reboot function is used, the parameter hclk_div cannot be set to CCLK_DIV2_TO_HCLK
* **other**
  - Precautions for the use of the development board (A0 version chip):
  If USB power supply, you need to unplug the USBVBUS-VBUS jumper (that is, you can't use +5V directly to the Vbus of the chip), otherwise it will cause USB/Audio 
  instability.
### BREAKING CHANGES
* N/A

<hr style="border-bottom:2.5px solid rgb(146, 240, 161)">

### 版本
* SDK版本: telink_b91_driver_sdk v1.0.0-Beta.
* 此版本SDK支持B91 A0芯片.
### Features
* AES/AUDIO/FLASH/LPC/MDEC/PKE/PM/PWM/RF/STIMER/TIMER/TRNG
* Interface:GPIO/I2C/SPI/UART/USB
### Known issues
* **pm** 
   - suspend模式在A0版本芯片上不可以使用
   - 为了规避A0芯片存在的异常改写sram问题，在sys_init函数中加了一段特殊处理（如果是A0芯片，并且是第一次上电，则会进入deep，100ms后唤醒，唤醒后会正常执行程序）
* **gpio** 
  - GPIO_PD在A0版本芯片上不能使用
* **uart** 
  - 建议使用非DMA模式，在A0版本，DMA模式的功能有缺陷，接收时，只有已知接收数据长度时，才能正常的产生中断。
* **clock**
  - clock_init函数的使用需要注意一下两点:
   - CCLK_DIV2_TO_HCLK和HCLK_DIV4_TO_PCLK不能同时设置 
   - 如果有使用pm或者reboot功能，则参数hclk_div不能设置为CCLK_DIV2_TO_HCLK
* **其他**
  - 开发板使用注意事项（A0版本芯片）：如果USB供电时，需要拔掉USBVBUS-VBUS跳帽（即不能用+5V直接给芯片的Vbus），否则会导致USB/Audio不稳定

### BREAKING CHANGES
* N/A