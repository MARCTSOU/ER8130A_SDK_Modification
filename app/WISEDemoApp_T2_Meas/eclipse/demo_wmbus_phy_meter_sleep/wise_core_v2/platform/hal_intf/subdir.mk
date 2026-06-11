################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_crypto.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_dma.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_efuse.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_extpmu.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_flash.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_gpio.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_gptmr.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_i2c.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_nfc.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_pio.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_pmu.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_pwm.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_pwmslow.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_rtc.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_spi.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_sys.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_trng.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_uart.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_wdt.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_wutmr.c 

OBJS += \
./wise_core_v2/platform/hal_intf/hal_intf_crypto.o \
./wise_core_v2/platform/hal_intf/hal_intf_dma.o \
./wise_core_v2/platform/hal_intf/hal_intf_efuse.o \
./wise_core_v2/platform/hal_intf/hal_intf_extpmu.o \
./wise_core_v2/platform/hal_intf/hal_intf_flash.o \
./wise_core_v2/platform/hal_intf/hal_intf_gpio.o \
./wise_core_v2/platform/hal_intf/hal_intf_gptmr.o \
./wise_core_v2/platform/hal_intf/hal_intf_i2c.o \
./wise_core_v2/platform/hal_intf/hal_intf_nfc.o \
./wise_core_v2/platform/hal_intf/hal_intf_pio.o \
./wise_core_v2/platform/hal_intf/hal_intf_pmu.o \
./wise_core_v2/platform/hal_intf/hal_intf_pwm.o \
./wise_core_v2/platform/hal_intf/hal_intf_pwmslow.o \
./wise_core_v2/platform/hal_intf/hal_intf_rtc.o \
./wise_core_v2/platform/hal_intf/hal_intf_spi.o \
./wise_core_v2/platform/hal_intf/hal_intf_sys.o \
./wise_core_v2/platform/hal_intf/hal_intf_trng.o \
./wise_core_v2/platform/hal_intf/hal_intf_uart.o \
./wise_core_v2/platform/hal_intf/hal_intf_wdt.o \
./wise_core_v2/platform/hal_intf/hal_intf_wutmr.o 

C_DEPS += \
./wise_core_v2/platform/hal_intf/hal_intf_crypto.d \
./wise_core_v2/platform/hal_intf/hal_intf_dma.d \
./wise_core_v2/platform/hal_intf/hal_intf_efuse.d \
./wise_core_v2/platform/hal_intf/hal_intf_extpmu.d \
./wise_core_v2/platform/hal_intf/hal_intf_flash.d \
./wise_core_v2/platform/hal_intf/hal_intf_gpio.d \
./wise_core_v2/platform/hal_intf/hal_intf_gptmr.d \
./wise_core_v2/platform/hal_intf/hal_intf_i2c.d \
./wise_core_v2/platform/hal_intf/hal_intf_nfc.d \
./wise_core_v2/platform/hal_intf/hal_intf_pio.d \
./wise_core_v2/platform/hal_intf/hal_intf_pmu.d \
./wise_core_v2/platform/hal_intf/hal_intf_pwm.d \
./wise_core_v2/platform/hal_intf/hal_intf_pwmslow.d \
./wise_core_v2/platform/hal_intf/hal_intf_rtc.d \
./wise_core_v2/platform/hal_intf/hal_intf_spi.d \
./wise_core_v2/platform/hal_intf/hal_intf_sys.d \
./wise_core_v2/platform/hal_intf/hal_intf_trng.d \
./wise_core_v2/platform/hal_intf/hal_intf_uart.d \
./wise_core_v2/platform/hal_intf/hal_intf_wdt.d \
./wise_core_v2/platform/hal_intf/hal_intf_wutmr.d 


# Each subdirectory must supply rules for building sources it contributes
wise_core_v2/platform/hal_intf/hal_intf_crypto.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_crypto.c wise_core_v2/platform/hal_intf/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/platform/hal_intf/hal_intf_dma.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_dma.c wise_core_v2/platform/hal_intf/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/platform/hal_intf/hal_intf_efuse.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_efuse.c wise_core_v2/platform/hal_intf/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/platform/hal_intf/hal_intf_extpmu.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_extpmu.c wise_core_v2/platform/hal_intf/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/platform/hal_intf/hal_intf_flash.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_flash.c wise_core_v2/platform/hal_intf/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/platform/hal_intf/hal_intf_gpio.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_gpio.c wise_core_v2/platform/hal_intf/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/platform/hal_intf/hal_intf_gptmr.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_gptmr.c wise_core_v2/platform/hal_intf/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/platform/hal_intf/hal_intf_i2c.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_i2c.c wise_core_v2/platform/hal_intf/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/platform/hal_intf/hal_intf_nfc.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_nfc.c wise_core_v2/platform/hal_intf/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/platform/hal_intf/hal_intf_pio.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_pio.c wise_core_v2/platform/hal_intf/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/platform/hal_intf/hal_intf_pmu.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_pmu.c wise_core_v2/platform/hal_intf/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/platform/hal_intf/hal_intf_pwm.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_pwm.c wise_core_v2/platform/hal_intf/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/platform/hal_intf/hal_intf_pwmslow.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_pwmslow.c wise_core_v2/platform/hal_intf/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/platform/hal_intf/hal_intf_rtc.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_rtc.c wise_core_v2/platform/hal_intf/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/platform/hal_intf/hal_intf_spi.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_spi.c wise_core_v2/platform/hal_intf/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/platform/hal_intf/hal_intf_sys.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_sys.c wise_core_v2/platform/hal_intf/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/platform/hal_intf/hal_intf_trng.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_trng.c wise_core_v2/platform/hal_intf/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/platform/hal_intf/hal_intf_uart.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_uart.c wise_core_v2/platform/hal_intf/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/platform/hal_intf/hal_intf_wdt.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_wdt.c wise_core_v2/platform/hal_intf/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/platform/hal_intf/hal_intf_wutmr.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/platform/hal_intf/hal_intf_wutmr.c wise_core_v2/platform/hal_intf/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


