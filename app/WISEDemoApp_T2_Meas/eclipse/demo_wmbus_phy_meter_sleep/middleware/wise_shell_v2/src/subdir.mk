################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
D:/WISE_SDK/wise_sdk_release/middleware/wise_shell_v2/src/cmdhist.c \
D:/WISE_SDK/wise_sdk_release/middleware/wise_shell_v2/src/shell.c \
D:/WISE_SDK/wise_sdk_release/middleware/wise_shell_v2/src/shell_cmd.c \
D:/WISE_SDK/wise_sdk_release/middleware/wise_shell_v2/src/shell_complete.c \
D:/WISE_SDK/wise_sdk_release/middleware/wise_shell_v2/src/shell_input.c \
D:/WISE_SDK/wise_sdk_release/middleware/wise_shell_v2/src/shell_render.c 

OBJS += \
./middleware/wise_shell_v2/src/cmdhist.o \
./middleware/wise_shell_v2/src/shell.o \
./middleware/wise_shell_v2/src/shell_cmd.o \
./middleware/wise_shell_v2/src/shell_complete.o \
./middleware/wise_shell_v2/src/shell_input.o \
./middleware/wise_shell_v2/src/shell_render.o 

C_DEPS += \
./middleware/wise_shell_v2/src/cmdhist.d \
./middleware/wise_shell_v2/src/shell.d \
./middleware/wise_shell_v2/src/shell_cmd.d \
./middleware/wise_shell_v2/src/shell_complete.d \
./middleware/wise_shell_v2/src/shell_input.d \
./middleware/wise_shell_v2/src/shell_render.d 


# Each subdirectory must supply rules for building sources it contributes
middleware/wise_shell_v2/src/cmdhist.o: D:/WISE_SDK/wise_sdk_release/middleware/wise_shell_v2/src/cmdhist.c middleware/wise_shell_v2/src/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

middleware/wise_shell_v2/src/shell.o: D:/WISE_SDK/wise_sdk_release/middleware/wise_shell_v2/src/shell.c middleware/wise_shell_v2/src/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

middleware/wise_shell_v2/src/shell_cmd.o: D:/WISE_SDK/wise_sdk_release/middleware/wise_shell_v2/src/shell_cmd.c middleware/wise_shell_v2/src/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

middleware/wise_shell_v2/src/shell_complete.o: D:/WISE_SDK/wise_sdk_release/middleware/wise_shell_v2/src/shell_complete.c middleware/wise_shell_v2/src/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

middleware/wise_shell_v2/src/shell_input.o: D:/WISE_SDK/wise_sdk_release/middleware/wise_shell_v2/src/shell_input.c middleware/wise_shell_v2/src/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

middleware/wise_shell_v2/src/shell_render.o: D:/WISE_SDK/wise_sdk_release/middleware/wise_shell_v2/src/shell_render.c middleware/wise_shell_v2/src/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -D__STACK_SIZE=0x800 -D__HEAP_SIZE=0x4000 -DPLATFORM_COMPONENTS_FILE=\"components_demo_wmbus.h\" -DTARGET_APP -DMBEDTLS_CONFIG_FILE=\"config-esmt.h\" -DWISE_WMBUS_SW_HELPER -DDEMO_APP_NAME=\"DEMO\ W-Mbus\" -DWMBUS_DEMO_PHY_METER_PD -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\config" -I"D:\WISE_SDK\wise_sdk_release\boards" -I"D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\src" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\include" -I"D:\WISE_SDK\wise_sdk_release\third_party\mbedtls\configs" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_system" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_ctrl_cmd" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_flash_filesystem" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_nvm" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_wmbus_crypto" -I"D:\WISE_SDK\wise_sdk_release\middleware\wise_kermit" -I"D:\WISE_SDK\wise_sdk_release\middleware" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


