#include <stdint.h>
extern uint32_t _etext, _sdata, _edata, _sbss, _ebss, _estack;
int main(void);

void Reset_Handler(void) {
    uint32_t *src = &_etext, *dst = &_sdata;
    while (dst < &_edata) *dst++ = *src++;
    for (dst = &_sbss; dst < &_ebss; ) *dst++ = 0;
    main();
    while (1) {}
}

__attribute__((section(".isr_vector"), used))
const uint32_t vectors[2] = { (uint32_t)&_estack, (uint32_t)Reset_Handler };
