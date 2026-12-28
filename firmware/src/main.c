#include <stdint.h>
#include "uart.h"
#include "FreeRTOS.h"
#include "task.h"
#include "gpio.h"

void Blinktask(void *) {
    while(1) {
        GPIO_Toggle(GPIOA, 5);
        vTaskDelay(500);
    }
}

int main(void) {
    GPIO_Init(GPIOA, 5, OUTPUT, PUSH_PULL);

    xTaskCreate(Blinktask, "blink", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
    vTaskStartScheduler();
} 