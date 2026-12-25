CC=arm-none-eabi-gcc
CFLAGS=-Wall -Wextra -g -mcpu=cortex-m4 -mthumb -nostdlib -DSTM32F446xx -Iinc -Ilib/CMSIS -Ilib/stm32-baremetal-drivers/Inc
BUILD= build
OBJECTS= $(BUILD)/main.o $(BUILD)/startup.o $(BUILD)/uart.o

all: $(BUILD)/rocket.elf

$(BUILD)/%.o: src/%.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: lib/stm32-baremetal-drivers/Src/%.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/rocket.elf: $(OBJECTS) linker.ld
	$(CC) $(CFLAGS) -Tlinker.ld $(OBJECTS) -o $@

flash: $(BUILD)/rocket.elf
	/opt/st/stm32cubeclt_1.23.0/STM32CubeProgrammer/bin/STM32_Programmer_CLI -c port=SWD -w $< -v -rst

clean:
	rm -rf $(BUILD)

.PHONY: all flash clean