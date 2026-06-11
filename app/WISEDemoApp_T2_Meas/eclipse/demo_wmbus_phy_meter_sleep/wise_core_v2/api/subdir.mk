################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_core.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_crypto_api.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_efuse_api.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_flash_api.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_gpio_api.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_gptmr_api.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_i2c_api.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_nfc_api.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_pmu_api.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_pwm_api.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_pwmslow_api.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_rtc_api.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_spi_api.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_sys_api.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_tick_api.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_trng_api.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_uart_api.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_wdt_api.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_wutmr_api.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_xcvr_api.c 

OBJS += \
./wise_core_v2/api/wise_core.o \
./wise_core_v2/api/wise_crypto_api.o \
./wise_core_v2/api/wise_efuse_api.o \
./wise_core_v2/api/wise_flash_api.o \
./wise_core_v2/api/wise_gpio_api.o \
./wise_core_v2/api/wise_gptmr_api.o \
./wise_core_v2/api/wise_i2c_api.o \
./wise_core_v2/api/wise_nfc_api.o \
./wise_core_v2/api/wise_pmu_api.o \
./wise_core_v2/api/wise_pwm_api.o \
./wise_core_v2/api/wise_pwmslow_api.o \
./wise_core_v2/api/wise_rtc_api.o \
./wise_core_v2/api/wise_spi_api.o \
./wise_core_v2/api/wise_sys_api.o \
./wise_core_v2/api/wise_tick_api.o \
./wise_core_v2/api/wise_trng_api.o \
./wise_core_v2/api/wise_uart_api.o \
./wise_core_v2/api/wise_wdt_api.o \
./wise_core_v2/api/wise_wutmr_api.o \
./wise_core_v2/api/wise_xcvr_api.o 

C_DEPS += \
./wise_core_v2/api/wise_core.d \
./wise_core_v2/api/wise_crypto_api.d \
./wise_core_v2/api/wise_efuse_api.d \
./wise_core_v2/api/wise_flash_api.d \
./wise_core_v2/api/wise_gpio_api.d \
./wise_core_v2/api/wise_gptmr_api.d \
./wise_core_v2/api/wise_i2c_api.d \
./wise_core_v2/api/wise_nfc_api.d \
./wise_core_v2/api/wise_pmu_api.d \
./wise_core_v2/api/wise_pwm_api.d \
./wise_core_v2/api/wise_pwmslow_api.d \
./wise_core_v2/api/wise_rtc_api.d \
./wise_core_v2/api/wise_spi_api.d \
./wise_core_v2/api/wise_sys_api.d \
./wise_core_v2/api/wise_tick_api.d \
./wise_core_v2/api/wise_trng_api.d \
./wise_core_v2/api/wise_uart_api.d \
./wise_core_v2/api/wise_wdt_api.d \
./wise_core_v2/api/wise_wutmr_api.d \
./wise_core_v2/api/wise_xcvr_api.d 


# Each subdirectory must supply rules for building sources it contributes
wise_core_v2/api/wise_core.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_core.c wise_core_v2/api/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/api/wise_crypto_api.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_crypto_api.c wise_core_v2/api/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/api/wise_efuse_api.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_efuse_api.c wise_core_v2/api/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/api/wise_flash_api.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_flash_api.c wise_core_v2/api/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/api/wise_gpio_api.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_gpio_api.c wise_core_v2/api/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/api/wise_gptmr_api.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_gptmr_api.c wise_core_v2/api/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/api/wise_i2c_api.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_i2c_api.c wise_core_v2/api/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/api/wise_nfc_api.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_nfc_api.c wise_core_v2/api/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/api/wise_pmu_api.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_pmu_api.c wise_core_v2/api/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/api/wise_pwm_api.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_pwm_api.c wise_core_v2/api/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/api/wise_pwmslow_api.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_pwmslow_api.c wise_core_v2/api/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/api/wise_rtc_api.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_rtc_api.c wise_core_v2/api/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/api/wise_spi_api.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_spi_api.c wise_core_v2/api/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/api/wise_sys_api.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_sys_api.c wise_core_v2/api/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/api/wise_tick_api.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_tick_api.c wise_core_v2/api/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/api/wise_trng_api.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_trng_api.c wise_core_v2/api/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/api/wise_uart_api.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_uart_api.c wise_core_v2/api/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/api/wise_wdt_api.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_wdt_api.c wise_core_v2/api/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/api/wise_wutmr_api.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_wutmr_api.c wise_core_v2/api/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/api/wise_xcvr_api.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/api/wise_xcvr_api.c wise_core_v2/api/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


