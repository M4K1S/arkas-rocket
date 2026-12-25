#include <stdint.h>
#include "stm32f4xx.h"

int main(void) {
    // turn on gpio clock
    RCC->AHB1ENR |= (1U << 0);

    // clear and set PA5 mode bits to output
    GPIOA->MODER &= ~(0b11U << 10);
    GPIOA->MODER |=  (1U << 10);

    while (1) {
        // toggle
        GPIOA->ODR ^= (1U << 5);
        for (volatile uint32_t i = 0; i < 100000; i++) {}
    }
}