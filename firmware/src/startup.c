#include <stdint.h>
extern uint32_t _etext, _sdata, _edata, _sbss, _ebss, _estack;
int main(void);

// when FreeRTOS starts -> launches the 1st tast
void vPortSVCHandler(void);
// when it's time to switch tasks -> saves the current task and loads the next one
void xPortPendSVHandler(void);
// every 1ms -> counts time and checks if a task should wake up
void xPortSysTickHandler(void);
// on crash -> loops forver so that it's findable in the debugger
void HardFault_Handler(void) { while(1) {}}
// on power on or reset -> gets RAM ready then calls main
void Reset_Handler(void) {
    uint32_t *src = &_etext, *dst = &_sdata;
    while (dst < &_edata) *dst++ = *src++;
    for (dst = &_sbss; dst < &_ebss; ) *dst++ = 0;
    main();
    while (1) {}
}

__attribute__((section(".isr_vector"), used))
const uint32_t vectors[16] = {
    [0] = (uint32_t)&_estack,
    [1] = (uint32_t)Reset_Handler,
    [3] = (uint32_t)HardFault_Handler,
    [11] = (uint32_t)vPortSVCHandler,
    [14] = (uint32_t)xPortPendSVHandler,
    [15] = (uint32_t)xPortSysTickHandler
};
