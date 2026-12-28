#ifndef FREERTOSCONFIG_H
#define FREERTOSCONFIG_H

// 32 bit counter bc using 1000tps and 16bit would run out quick
#define configTICK_TYPE_WIDTH_IN_BITS TICK_TYPE_WIDTH_32_BITS
// cpu clk speed = 16m tps
#define configCPU_CLOCK_HZ 16000000
// 1000tps (simple, 1 tick = 1 ms)
#define configTICK_RATE_HZ 1000
// 5 priorty levels
#define configMAX_PRIORITIES 5
// if interrupt needs to wake task it needs to be priority 5-15 (<< 4 bc the chip reads only top 4 bits)
#define configMAX_SYSCALL_INTERRUPT_PRIORITY (5 << 4)
// smallest stack size in words (512 bytes / 4 bytes = 128 words)
#define configMINIMAL_STACK_SIZE 128
// chip has 128kb so start with 16kb
#define configTOTAL_HEAP_SIZE (16 * 1024)
// important tasks can interrupt less important ones
#define configUSE_PREEMPTION 1
// turn on the vTaskDelay fn
#define INCLUDE_vTaskDelay 1
// if FreeRTOS check fails -> loops forver so that it's findable in the debugger
#define configASSERT(x) if((x) == 0)  {while(1) {}}
// don't have any extra fns to run
#define configUSE_IDLE_HOOK 0
#define configUSE_TICK_HOOK 0

#endif
