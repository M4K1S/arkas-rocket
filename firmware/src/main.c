#include <stdint.h>
#include "uart.h"

int main(void) {
    UART_Init(USART2, 115200);
    UART_SendString(USART2, "Hello from Arkas!");
}