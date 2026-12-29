#include <stdint.h>
#include "uart.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "gpio.h"
#include "spi.h"

typedef enum {
    LOW,
    HIGH,
} State;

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
    UART_Init(USART2, 115200);
    SPI_Init(SPI1, SPI_PRESCALER_16, TIM3);


    uint8_t byte_recived = 0;
    uint8_t junk = 0;
    
    GPIO_Init(GPIOB, 6, OUTPUT, PUSH_PULL); // cs for imu
    GPIO_Set(GPIOB, 6, HIGH);

    // transfer the who am i byte
    GPIO_Set(GPIOB, 6, LOW);
    SPI_TransferByte(SPI1, TIM3, (0x0F | (1 << 7)), &junk);
    SPI_TransferByte(SPI1, TIM3, 0x00, &byte_recived);
    GPIO_Set(GPIOB, 6, HIGH);
    while(1) {
    UART_printf(USART2, "%d\r\n", byte_recived);
    }


    //sensorq = xQueueCreate(12, sizeof(Data));
/*
    xTaskCreate(Blinktask, "blink", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
    xTaskCreate(Logtask, "log", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
    xTaskCreate(Sensortask, "sensor", configMINIMAL_STACK_SIZE, NULL, 1, NULL);

    vTaskStartScheduler();

*/
    
} 