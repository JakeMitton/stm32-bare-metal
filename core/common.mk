# SPDX-License-Identifier: MIT
# Shared build rules for every project in projects/.
# A project Makefile sets ROOT (and optionally DRIVERS), then includes this file.
# All relative paths are relative to the project folder, where make runs.

TARGET := $(notdir $(CURDIR))

# Toolchain
CC      := arm-none-eabi-gcc
OBJCOPY := arm-none-eabi-objcopy
SIZE    := arm-none-eabi-size
FLASHER := st-flash

BUILD_DIR    := build
LINKER       := $(ROOT)/core/startup/linker.ld
FLASH_ADDR   := 0x08000000
DRIVER_DIRS  := $(addprefix $(ROOT)/drivers/,$(DRIVERS))
INCLUDE_DIRS := $(ROOT)/core/include $(DRIVER_DIRS)

# Sources, including core, drivers, and misc files, and Objects
SRCS := $(wildcard $(ROOT)/core/startup/*.c $(ROOT)/core/*.c) \
        $(foreach d,$(DRIVER_DIRS),$(wildcard $(d)/*.c)) \
        $(wildcard *.c)

OBJS := $(addprefix $(BUILD_DIR)/,$(patsubst %.c,%.o,$(notdir $(SRCS))))

vpath %.c $(sort $(dir $(SRCS)))

# Compiler and Linker Flags
CPUFLAGS := -mcpu=cortex-m4 -mthumb
CFLAGS   := $(CPUFLAGS) -std=c11 -Wall -Wextra -O0 -g -ffreestanding \
            $(addprefix -I,$(INCLUDE_DIRS))
LDFLAGS  := -T $(LINKER) -nostdlib -nostartfiles \
            -Wl,--orphan-handling=warn -Wl,-Map=$(BUILD_DIR)/$(TARGET).map

# Compilation Rules
all: $(BUILD_DIR)/$(TARGET).bin

$(BUILD_DIR)/$(TARGET).bin: $(BUILD_DIR)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

$(BUILD_DIR)/$(TARGET).elf: $(OBJS) $(LINKER)
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJS) -o $@
	$(SIZE) $@

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $@

flash: $(BUILD_DIR)/$(TARGET).bin
	$(FLASHER) write $< $(FLASH_ADDR)

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all flash clean
