################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/er8131p9/ana_er8130.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/er8131p9/bbp_er8130.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/er8131p9/hal_drv_radio.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/er8131p9/mac_er8130.c \
D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/er8131p9/modem_config.c 

OBJS += \
./wise_core_v2/radio_lib/er8131p9/ana_er8130.o \
./wise_core_v2/radio_lib/er8131p9/bbp_er8130.o \
./wise_core_v2/radio_lib/er8131p9/hal_drv_radio.o \
./wise_core_v2/radio_lib/er8131p9/mac_er8130.o \
./wise_core_v2/radio_lib/er8131p9/modem_config.o 

C_DEPS += \
./wise_core_v2/radio_lib/er8131p9/ana_er8130.d \
./wise_core_v2/radio_lib/er8131p9/bbp_er8130.d \
./wise_core_v2/radio_lib/er8131p9/hal_drv_radio.d \
./wise_core_v2/radio_lib/er8131p9/mac_er8130.d \
./wise_core_v2/radio_lib/er8131p9/modem_config.d 


# Each subdirectory must supply rules for building sources it contributes
wise_core_v2/radio_lib/er8131p9/ana_er8130.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/er8131p9/ana_er8130.c wise_core_v2/radio_lib/er8131p9/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -mthumb -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -g3 -DLIB_PLATFORM_NAME=\"er8131p9\" -DLIB_PLATFORM_ID=0x9006 -DLIB_VERSION_MAJOR=1 -DLIB_VERSION_MINOR=9 -DLIB_VERSION_BUILD=0 -DTARGET_LIB -DWISE_LOG_LEVEL=1 -DENABLE_RADIO_TRACE_LOG=0 -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/radio_lib/er8131p9/bbp_er8130.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/er8131p9/bbp_er8130.c wise_core_v2/radio_lib/er8131p9/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -mthumb -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -g3 -DLIB_PLATFORM_NAME=\"er8131p9\" -DLIB_PLATFORM_ID=0x9006 -DLIB_VERSION_MAJOR=1 -DLIB_VERSION_MINOR=9 -DLIB_VERSION_BUILD=0 -DTARGET_LIB -DWISE_LOG_LEVEL=1 -DENABLE_RADIO_TRACE_LOG=0 -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/radio_lib/er8131p9/hal_drv_radio.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/er8131p9/hal_drv_radio.c wise_core_v2/radio_lib/er8131p9/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -mthumb -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -g3 -DLIB_PLATFORM_NAME=\"er8131p9\" -DLIB_PLATFORM_ID=0x9006 -DLIB_VERSION_MAJOR=1 -DLIB_VERSION_MINOR=9 -DLIB_VERSION_BUILD=0 -DTARGET_LIB -DWISE_LOG_LEVEL=1 -DENABLE_RADIO_TRACE_LOG=0 -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/radio_lib/er8131p9/mac_er8130.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/er8131p9/mac_er8130.c wise_core_v2/radio_lib/er8131p9/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -mthumb -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -g3 -DLIB_PLATFORM_NAME=\"er8131p9\" -DLIB_PLATFORM_ID=0x9006 -DLIB_VERSION_MAJOR=1 -DLIB_VERSION_MINOR=9 -DLIB_VERSION_BUILD=0 -DTARGET_LIB -DWISE_LOG_LEVEL=1 -DENABLE_RADIO_TRACE_LOG=0 -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

wise_core_v2/radio_lib/er8131p9/modem_config.o: D:/WISE_SDK/wise_sdk_release/wise_core_v2/radio_lib/er8131p9/modem_config.c wise_core_v2/radio_lib/er8131p9/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GNU Arm Cross C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m3 -mthumb -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -g3 -DLIB_PLATFORM_NAME=\"er8131p9\" -DLIB_PLATFORM_ID=0x9006 -DLIB_VERSION_MAJOR=1 -DLIB_VERSION_MINOR=9 -DLIB_VERSION_BUILD=0 -DTARGET_LIB -DWISE_LOG_LEVEL=1 -DENABLE_RADIO_TRACE_LOG=0 -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\api" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\core_utils" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\hal_intf" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9\arm_core" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\platform\er8131p9" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib" -I"D:\WISE_SDK\wise_sdk_release\wise_core_v2\radio_lib\er8131p9" -std=gnu11 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


