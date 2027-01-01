#include <stdint.h>
#include "uart.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "gpio.h"
#include "spi.h"
#include "lsm6dsox.h"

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
    
    GPIO_Init(GPIOB, 6, OUTPUT, PUSH_PULL); // cs for imu
    GPIO_Set(GPIOB, 6, HIGH);

    // transfer the who am i byte
    LSM6DSOX_ReadReg(SPI1, TIM3, GPIOB, 6, 0x0F, &byte_recived);
    UART_printf(USART2, "who am i? %d\r\n", byte_recived);

    LSM6DSOX_WriteReg(SPI1, TIM3, GPIOB, 6, 0x10, 0b01000100); // 0100 -> 104 Hz | 01 -> ±16 g

    LSM6DSOX_ReadReg(SPI1, TIM3, GPIOB, 6, 0x10, &byte_recived);

    UART_printf(USART2, "CTRL1_XL: %d\r\n", byte_recived);

    uint8_t zlow, zhigh, ylow, yhigh, xlow, xhigh;
    while(1) {
        LSM6DSOX_ReadReg(SPI1, TIM3, GPIOB, 6, 0x2C, &zlow);
        LSM6DSOX_ReadReg(SPI1, TIM3, GPIOB, 6, 0x2D, &zhigh); 
        LSM6DSOX_ReadReg(SPI1, TIM3, GPIOB, 6, 0x2A, &ylow);
        LSM6DSOX_ReadReg(SPI1, TIM3, GPIOB, 6, 0x2B, &yhigh); 
        LSM6DSOX_ReadReg(SPI1, TIM3, GPIOB, 6, 0x28, &xlow);
        LSM6DSOX_ReadReg(SPI1, TIM3, GPIOB, 6, 0x29, &xhigh); 
        int16_t z = (int16_t)((zhigh << 8) | zlow);
        int16_t y = (int16_t)((yhigh << 8) | ylow);
        int16_t x = (int16_t)((xhigh << 8) | xlow);
        UART_printf(USART2, "Z: %d mg Y: %d mg X: %d mg\r\n", z * 488 / 1000, y * 488 / 1000, x * 488 / 1000);

    }

    //sensorq = xQueueCreate(12, sizeof(Data));
/*
    xTaskCreate(Blinktask, "blink", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
    xTaskCreate(Logtask, "log", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
    xTaskCreate(Sensortask, "sensor", configMINIMAL_STACK_SIZE, NULL, 1, NULL);

    vTaskStartScheduler();

*/
    
} 