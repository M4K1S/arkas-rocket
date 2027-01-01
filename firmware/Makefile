CC=arm-none-eabi-gcc
CFLAGS=-Wall -Wextra -g -mcpu=cortex-m4 -mthumb -nostdlib -DSTM32F446xx -Iinc -Ilib/CMSIS -Ilib/stm32-baremetal-drivers/Inc -Ilib/FreeRTOS/include -Ilib/FreeRTOS/portable/GCC/ARM_CM4F -mfpu=fpv4-sp-d16 -mfloat-abi=hard
BUILD= build
OBJECTS= $(BUILD)/main.o $(BUILD)/startup.o $(BUILD)/uart.o $(BUILD)/gpio.o $(BUILD)/spi.o $(BUILD)/tim.o $(BUILD)/lsm6dsox.o $(BUILD)/bmp581.o  $(BUILD)/tasks.o $(BUILD)/list.o $(BUILD)/queue.o $(BUILD)/heap_4.o $(BUILD)/port.o

all: $(BUILD)/rocket.elf

$(BUILD)/%.o: src/%.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: lib/stm32-baremetal-drivers/Src/%.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: lib/FreeRTOS/%.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: lib/FreeRTOS/portable/GCC/ARM_CM4F/%.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: lib/FreeRTOS/portable/MemMang/%.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/rocket.elf: $(OBJECTS) linker.ld
	$(CC) $(CFLAGS) -Tlinker.ld $(OBJECTS) -o $@ -lc

flash: $(BUILD)/rocket.elf
	/opt/st/stm32cubeclt_1.23.0/STM32CubeProgrammer/bin/STM32_Programmer_CLI -c port=SWD -w $< -v -rst

clean:
	rm -rf $(BUILD)

.PHONY: all flash clean