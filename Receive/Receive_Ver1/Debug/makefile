################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include Drivers/STM32F1xx_HAL_Driver/subdir.mk
-include Core/Startup/subdir.mk
-include Core/Src/subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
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


BUILD_ARTIFACT_NAME := Receive_Ver1
BUILD_ARTIFACT_EXTENSION := elf
BUILD_ARTIFACT_PREFIX :=
BUILD_ARTIFACT := $(BUILD_ARTIFACT_PREFIX)$(BUILD_ARTIFACT_NAME)$(if $(BUILD_ARTIFACT_EXTENSION),.$(BUILD_ARTIFACT_EXTENSION),)

# Add inputs and outputs from these tool invocations to the build variables 
EXECUTABLES += \
Receive_Ver1.elf \

MAP_FILES += \
Receive_Ver1.map \

SIZE_OUTPUT += \
default.size.stdout \

OBJDUMP_LIST += \
Receive_Ver1.list \

OBJCOPY_HEX += \
Receive_Ver1.hex \

OBJCOPY_BIN += \
Receive_Ver1.bin \

OBJCOPY_VERILOG += \
Receive_Ver1.verilog \

OBJCOPY_SREC += \
Receive_Ver1.srec \

OBJCOPY_SYMBOLSREC += \
Receive_Ver1.symbolsrec \


# All Target
all: main-build

# Main-build Target
main-build: Receive_Ver1.elf secondary-outputs

# Tool invocations
Receive_Ver1.elf Receive_Ver1.map: $(OBJS) $(USER_OBJS) C:\Users\maith\Documents\GitWork\Prozect_Personal\Robot_Controller\Receive\Receive_Ver1\STM32F103C8TX_FLASH.ld makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-gcc -o "Receive_Ver1.elf" @"objects.list" $(USER_OBJS) $(LIBS) -mcpu=cortex-m3 -T"C:\Users\maith\Documents\GitWork\Prozect_Personal\Robot_Controller\Receive\Receive_Ver1\STM32F103C8TX_FLASH.ld" --specs=nosys.specs -Wl,-Map="Receive_Ver1.map" -Wl,--gc-sections -static --specs=nano.specs -mfloat-abi=soft -mthumb -Wl,--start-group -lc -lm -Wl,--end-group
	@echo 'Finished building target: $@'
	@echo ' '

default.size.stdout: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-size  $(EXECUTABLES)
	@echo 'Finished building: $@'
	@echo ' '

Receive_Ver1.list: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objdump -h -S $(EXECUTABLES) > "Receive_Ver1.list"
	@echo 'Finished building: $@'
	@echo ' '

Receive_Ver1.hex: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objcopy  -O ihex $(EXECUTABLES) "Receive_Ver1.hex"
	@echo 'Finished building: $@'
	@echo ' '

Receive_Ver1.bin: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objcopy  -O binary $(EXECUTABLES) "Receive_Ver1.bin"
	@echo 'Finished building: $@'
	@echo ' '

Receive_Ver1.verilog: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objcopy  -O verilog $(EXECUTABLES) "Receive_Ver1.verilog"
	@echo 'Finished building: $@'
	@echo ' '

Receive_Ver1.srec: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objcopy  -O srec $(EXECUTABLES) "Receive_Ver1.srec"
	@echo 'Finished building: $@'
	@echo ' '

Receive_Ver1.symbolsrec: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objcopy  -O symbolsrec $(EXECUTABLES) "Receive_Ver1.symbolsrec"
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) Receive_Ver1.bin Receive_Ver1.elf Receive_Ver1.hex Receive_Ver1.list Receive_Ver1.map Receive_Ver1.srec Receive_Ver1.symbolsrec Receive_Ver1.verilog default.size.stdout
	-@echo ' '

secondary-outputs: $(SIZE_OUTPUT) $(OBJDUMP_LIST) $(OBJCOPY_HEX) $(OBJCOPY_BIN) $(OBJCOPY_VERILOG) $(OBJCOPY_SREC) $(OBJCOPY_SYMBOLSREC)

fail-specified-linker-script-missing:
	@echo 'Error: Cannot find the specified linker script. Check the linker settings in the build configuration.'
	@exit 2

warn-no-linker-script-specified:
	@echo 'Warning: No linker script specified. Check the linker settings in the build configuration.'

.PHONY: all clean dependents main-build fail-specified-linker-script-missing warn-no-linker-script-specified

-include ../makefile.targets
