# 需要 arm-none-eabi-gcc；Windows 下可用 build.ps1
PREFIX  ?= arm-none-eabi-
CC      := $(PREFIX)gcc
OBJCOPY := $(PREFIX)objcopy
SIZE    := $(PREFIX)size

BUILD   := build
TARGET  := $(BUILD)/smartband

SPL     := ../../libraries/STM32F10x_StdPeriph_Lib_V3.5.0
SPL_SRC := $(wildcard $(SPL)/Libraries/STM32F10x_StdPeriph_Driver/src/*.c)

SRCS := $(filter-out Core/core_cm3.c,$(wildcard Core/*.c)) $(wildcard BSP/*.c) $(wildcard App/*.c) $(SPL_SRC)
OBJS := $(patsubst %.c,$(BUILD)/obj/%.o,$(notdir $(SRCS)))
STARTUP := Core/startup_gcc.s

INCLUDES := -ICore -IBSP -IApp \
            -I$(SPL)/Libraries/STM32F10x_StdPeriph_Driver/inc \
            -I$(SPL)/Libraries/CMSIS/CM3/CoreSupport \
            -I$(SPL)/Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x

CFLAGS  := -mcpu=cortex-m3 -mthumb -mfloat-abi=soft \
           -DSTM32F10X_HD -DUSE_STDPERIPH_DRIVER \
           -O2 -g -Wall -ffunction-sections -fdata-sections -fno-common \
           $(INCLUDES)
LDFLAGS := -mcpu=cortex-m3 -mthumb -T linker/stm32f103vet6.ld \
           -Wl,--gc-sections -Wl,-Map=$(BUILD)/smartband.map -Wl,--print-memory-usage \
           -specs=nano.specs -specs=nosys.specs -lm

vpath %.c Core BSP App $(SPL)/Libraries/STM32F10x_StdPeriph_Driver/src

.PHONY: all clean

all: $(TARGET).hex $(TARGET).bin

$(BUILD)/obj/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/startup.o: $(STARTUP)
	@mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET).elf: $(OBJS) $(BUILD)/startup.o
	$(CC) $(OBJS) $(BUILD)/startup.o $(LDFLAGS) -o $@
	$(SIZE) $@

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex $< $@

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

clean:
	rm -rf $(BUILD)
