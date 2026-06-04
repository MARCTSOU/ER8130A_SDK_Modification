################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/hal_intf_radio.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/rf_fmt_log.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/util_bitstream_codec.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/util_crc.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/wise_radio_802154_api.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/wise_radio_api.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/wise_radio_ble_api.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/wise_radio_wmbus_api.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/wmbus_parameters.c 

OBJS += \
./wise_core_v2/radio_lib/hal_intf_radio.o \
./wise_core_v2/radio_lib/rf_fmt_log.o \
./wise_core_v2/radio_lib/util_bitstream_codec.o \
./wise_core_v2/radio_lib/util_crc.o \
./wise_core_v2/radio_lib/wise_radio_802154_api.o \
./wise_core_v2/radio_lib/wise_radio_api.o \
./wise_core_v2/radio_lib/wise_radio_ble_api.o \
./wise_core_v2/radio_lib/wise_radio_wmbus_api.o \
./wise_core_v2/radio_lib/wmbus_parameters.o 

C_DEPS += \
./wise_core_v2/radio_lib/hal_intf_radio.d \
./wise_core_v2/radio_lib/rf_fmt_log.d \
./wise_core_v2/radio_lib/util_bitstream_codec.d \
./wise_core_v2/radio_lib/util_crc.d \
./wise_core_v2/radio_lib/wise_radio_802154_api.d \
./wise_core_v2/radio_lib/wise_radio_api.d \
./wise_core_v2/radio_lib/wise_radio_ble_api.d \
./wise_core_v2/radio_lib/wise_radio_wmbus_api.d \
./wise_core_v2/radio_lib/wmbus_parameters.d 


# Each subdirectory must supply rules for building sources it contributes
wise_core_v2/radio_lib/hal_intf_radio.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/hal_intf_radio.c wise_core_v2/radio_lib/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -mthumb -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -g3 -DLIB_PLATFORM_NAME=\"er8131p9\" -DLIB_PLATFORM_ID=0x9006 -DLIB_VERSION_MAJOR=1 -DLIB_VERSION_MINOR=9 -DLIB_VERSION_BUILD=0 -DTARGET_LIB -DWISE_LOG_LEVEL=1 -DENABLE_RADIO_TRACE_LOG=0 -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/radio_lib/rf_fmt_log.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/rf_fmt_log.c wise_core_v2/radio_lib/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -mthumb -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -g3 -DLIB_PLATFORM_NAME=\"er8131p9\" -DLIB_PLATFORM_ID=0x9006 -DLIB_VERSION_MAJOR=1 -DLIB_VERSION_MINOR=9 -DLIB_VERSION_BUILD=0 -DTARGET_LIB -DWISE_LOG_LEVEL=1 -DENABLE_RADIO_TRACE_LOG=0 -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/radio_lib/util_bitstream_codec.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/util_bitstream_codec.c wise_core_v2/radio_lib/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -mthumb -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -g3 -DLIB_PLATFORM_NAME=\"er8131p9\" -DLIB_PLATFORM_ID=0x9006 -DLIB_VERSION_MAJOR=1 -DLIB_VERSION_MINOR=9 -DLIB_VERSION_BUILD=0 -DTARGET_LIB -DWISE_LOG_LEVEL=1 -DENABLE_RADIO_TRACE_LOG=0 -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/radio_lib/util_crc.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/util_crc.c wise_core_v2/radio_lib/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -mthumb -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -g3 -DLIB_PLATFORM_NAME=\"er8131p9\" -DLIB_PLATFORM_ID=0x9006 -DLIB_VERSION_MAJOR=1 -DLIB_VERSION_MINOR=9 -DLIB_VERSION_BUILD=0 -DTARGET_LIB -DWISE_LOG_LEVEL=1 -DENABLE_RADIO_TRACE_LOG=0 -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/radio_lib/wise_radio_802154_api.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/wise_radio_802154_api.c wise_core_v2/radio_lib/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -mthumb -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -g3 -DLIB_PLATFORM_NAME=\"er8131p9\" -DLIB_PLATFORM_ID=0x9006 -DLIB_VERSION_MAJOR=1 -DLIB_VERSION_MINOR=9 -DLIB_VERSION_BUILD=0 -DTARGET_LIB -DWISE_LOG_LEVEL=1 -DENABLE_RADIO_TRACE_LOG=0 -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/radio_lib/wise_radio_api.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/wise_radio_api.c wise_core_v2/radio_lib/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -mthumb -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -g3 -DLIB_PLATFORM_NAME=\"er8131p9\" -DLIB_PLATFORM_ID=0x9006 -DLIB_VERSION_MAJOR=1 -DLIB_VERSION_MINOR=9 -DLIB_VERSION_BUILD=0 -DTARGET_LIB -DWISE_LOG_LEVEL=1 -DENABLE_RADIO_TRACE_LOG=0 -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/radio_lib/wise_radio_ble_api.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/wise_radio_ble_api.c wise_core_v2/radio_lib/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -mthumb -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -g3 -DLIB_PLATFORM_NAME=\"er8131p9\" -DLIB_PLATFORM_ID=0x9006 -DLIB_VERSION_MAJOR=1 -DLIB_VERSION_MINOR=9 -DLIB_VERSION_BUILD=0 -DTARGET_LIB -DWISE_LOG_LEVEL=1 -DENABLE_RADIO_TRACE_LOG=0 -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/radio_lib/wise_radio_wmbus_api.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/wise_radio_wmbus_api.c wise_core_v2/radio_lib/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -mthumb -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -g3 -DLIB_PLATFORM_NAME=\"er8131p9\" -DLIB_PLATFORM_ID=0x9006 -DLIB_VERSION_MAJOR=1 -DLIB_VERSION_MINOR=9 -DLIB_VERSION_BUILD=0 -DTARGET_LIB -DWISE_LOG_LEVEL=1 -DENABLE_RADIO_TRACE_LOG=0 -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/radio_lib/wmbus_parameters.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/wmbus_parameters.c wise_core_v2/radio_lib/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -mthumb -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -g3 -DLIB_PLATFORM_NAME=\"er8131p9\" -DLIB_PLATFORM_ID=0x9006 -DLIB_VERSION_MAJOR=1 -DLIB_VERSION_MINOR=9 -DLIB_VERSION_BUILD=0 -DTARGET_LIB -DWISE_LOG_LEVEL=1 -DENABLE_RADIO_TRACE_LOG=0 -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


