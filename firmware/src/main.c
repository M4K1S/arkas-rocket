#include <stdint.h>
#include "uart.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "gpio.h"

QueueHandle_t count_queue;

void Blinktask(void *) {
    while(1) {
        GPIO_Toggle(GPIOA, 5);
        vTaskDelay(500);
    }
}

void UARTtask(void *) {
    while(1) {
        uint32_t count = 0;
        xQueueReceive(count_queue, &count, portMAX_DELAY);
        UART_SendInt(USART2, count);
        UART_SendString(USART2, "\r\n");
    }
}

void Counttask(void *) {
    uint32_t count = 0;
    while(1) {
        xQueueSend(count_queue, &count, portMAX_DELAY);
        count++;
        vTaskDelay(1000);
    }
}

int main(void) {

    GPIO_Init(GPIOA, 5, OUTPUT, PUSH_PULL);
    UART_Init(USART2, 115200);
    count_queue = xQueueCreate(10, sizeof(uint32_t));

    xTaskCreate(Blinktask, "blink", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
    xTaskCreate(UARTtask, "uart", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
    xTaskCreate(Counttask, "count", configMINIMAL_STACK_SIZE, NULL, 1, NULL);

    vTaskStartScheduler();
} 