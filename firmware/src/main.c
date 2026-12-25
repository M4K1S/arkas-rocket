#include <stdint.h>
#include "uart.h"

int main(void) {
    UART_Init(USART2, 115200);
    UART_SendInt(USART2, 0);
    UART_SendChar(USART2, '\r');
    UART_SendChar(USART2, '\n');
    UART_SendInt(USART2, 7);
    UART_SendChar(USART2, '\r');
    UART_SendChar(USART2, '\n');
    UART_SendInt(USART2, -57);
    UART_SendChar(USART2, '\r');
    UART_SendChar(USART2, '\n');
    UART_SendInt(USART2, 101325);
    UART_SendChar(USART2, '\r');
    UART_SendChar(USART2, '\n');
}