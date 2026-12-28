#include <stdint.h>
#include "uart.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "gpio.h"

QueueHandle_t sensorq;

typedef struct {
    uint32_t time;
    uint32_t pressure;
    int32_t accel_X;
    int32_t accel_Y;
    int32_t accel_Z;
} Data;

void Blinktask(void *) {
    while(1) {
        GPIO_Toggle(GPIOA, 5);
        vTaskDelay(500);
    }
}


void Logtask(void *) {
    while(1) {
        Data now;
        xQueueReceive(sensorq, &now, portMAX_DELAY);

        UART_printf(USART2, "Time: %d, Accel (X/Y/Z): %d/%d/%d, Pressure: %d\r\n", now.time, now.accel_X, now.accel_Y, now.accel_Z, now.pressure);
        
    }
}


void Sensortask(void *) {
    Data now;
    now.accel_X = -23;
    now.accel_Y = 32;
    now.accel_Z = 12;
    now.pressure = 243;
    while(1) {
        now.time = xTaskGetTickCount();
        now.pressure++;
        xQueueSend(sensorq, &now, portMAX_DELAY);
        vTaskDelay(100);
    }
}

int main(void) {

    GPIO_Init(GPIOA, 5, OUTPUT, PUSH_PULL);
    UART_Init(USART2, 115200);
    sensorq = xQueueCreate(12, sizeof(Data));

    xTaskCreate(Blinktask, "blink", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
    xTaskCreate(Logtask, "log", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
    xTaskCreate(Sensortask, "sensor", configMINIMAL_STACK_SIZE, NULL, 1, NULL);

    vTaskStartScheduler();
} 