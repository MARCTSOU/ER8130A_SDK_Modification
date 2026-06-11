################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include wise_core_v2/platform/hal_intf/subdir.mk
-include wise_core_v2/platform/er8131p9/hdl/subdir.mk
-include wise_core_v2/platform/er8131p9/drv/subdir.mk
-include wise_core_v2/platform/er8131p9/arm_core/cmsis/esmt/Source/subdir.mk
-include wise_core_v2/core_utils/subdir.mk
-include wise_core_v2/api/subdir.mk
-include third_party/mbedtls/library/subdir.mk
-include src/demo_wmbus/subdir.mk
-include src/subdir.mk
-include middleware/wise_wmbus_crypto/subdir.mk
-include middleware/wise_system/subdir.mk
-include middleware/wise_shell_v2/src/subdir.mk
-include middleware/wise_shell_v2/intf/subdir.mk
-include middleware/retarget/subdir.mk
-include subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(SX_DEPS)),)
-include $(SX_DEPS)
endif
ifneq ($(strip $(ASM_DEPS)),)
-include $(ASM_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

OPTIONAL_TOOL_DEPS := \
$(wildcard ../makefile.defs) \
$(wildcard ../makefile.init) \
$(wildcard ../makefile.targets) \


BUILD_ARTIFACT_NAME := WISEDemoApp_T2_Meas_demo_wmbus_phy_meter_sleep
BUILD_ARTIFACT_EXTENSION := elf
BUILD_ARTIFACT_PREFIX :=
BUILD_ARTIFACT := $(BUILD_ARTIFACT_PREFIX)$(BUILD_ARTIFACT_NAME)$(if $(BUILD_ARTIFACT_EXTENSION),.$(BUILD_ARTIFACT_EXTENSION),)

# Add inputs and outputs from these tool invocations to the build variables 
SECONDARY_FLASH += \
WISEDemoApp_T2_Meas_demo_wmbus_phy_meter_sleep.hex \

SECONDARY_SIZE += \
WISEDemoApp_T2_Meas_demo_wmbus_phy_meter_sleep.siz \


# All Target
all:
	+@$(MAKE) --no-print-directory main-build && $(MAKE) --no-print-directory post-build

# Main-build Target
main-build: WISEDemoApp_T2_Meas_demo_wmbus_phy_meter_sleep.elf secondary-outputs

# Tool invocations
WISEDemoApp_T2_Meas_demo_wmbus_phy_meter_sleep.elf: $(OBJS) $(USER_OBJS) makefile objects.mk $(OPTIONAL_TOOL_DEPS)
	@echo 'Building target: $@'
	@echo 'Invoking: GNU Arm Cross C Linker'
	arm-none-eabi-gcc -mcpu=cortex-m3 -march=armv7-m -mthumb -mlittle-endian -munaligned-access -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -T "D:\WISE_SDK\wise_sdk_release\app\WISEDemoApp_T2_Meas\ldscripts\default_9006.ld" -Xlinker --gc-sections -L"D:\WISE_SDK\wise_sdk_release\wise_core_v2\prebuilt_libs" -Wl,-Map,"WISEDemoApp_T2_Meas_demo_wmbus_phy_meter_sleep.map" --specs=nano.specs --specs=nosys.specs -o "WISEDemoApp_T2_Meas_demo_wmbus_phy_meter_sleep.elf" $(OBJS) $(USER_OBJS) $(LIBS)
	@echo 'Finished building target: $@'
	@echo ' '

WISEDemoApp_T2_Meas_demo_wmbus_phy_meter_sleep.hex: WISEDemoApp_T2_Meas_demo_wmbus_phy_meter_sleep.elf makefile objects.mk $(OPTIONAL_TOOL_DEPS)
	@echo 'Invoking: GNU Arm Cross Create Flash Image'
	arm-none-eabi-objcopy -O ihex "WISEDemoApp_T2_Meas_demo_wmbus_phy_meter_sleep.elf"  "WISEDemoApp_T2_Meas_demo_wmbus_phy_meter_sleep.hex"
	@echo 'Finished building: $@'
	@echo ' '

WISEDemoApp_T2_Meas_demo_wmbus_phy_meter_sleep.siz: WISEDemoApp_T2_Meas_demo_wmbus_phy_meter_sleep.elf makefile objects.mk $(OPTIONAL_TOOL_DEPS)
	@echo 'Invoking: GNU Arm Cross Print Size'
	arm-none-eabi-size --format=berkeley "WISEDemoApp_T2_Meas_demo_wmbus_phy_meter_sleep.elf"
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) $(SX_DEPS)$(OBJS)$(SECONDARY_FLASH)$(SECONDARY_SIZE)$(ASM_DEPS)$(S_UPPER_DEPS)$(C_DEPS) WISEDemoApp_T2_Meas_demo_wmbus_phy_meter_sleep.elf
	-@echo ' '

post-build:
	-@echo 'Create binary output'
	-arm-none-eabi-objcopy -O binary WISEDemoApp_T2_Meas_demo_wmbus_phy_meter_sleep.elf WISEDemoApp_T2_Meas_demo_wmbus_phy_meter_sleep.bin
	-@echo ' '

secondary-outputs: $(SECONDARY_FLASH) $(SECONDARY_SIZE)

.PHONY: all clean dependents main-build post-build

-include ../makefile.targets
