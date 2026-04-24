#include <stm32f0xx.h>

void gpio_setup_inputs(void)
{
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

    // PA0, PA1, PA4 → analog mode (11)
    GPIOA->MODER |= (3 << (0 * 2));
    GPIOA->MODER |= (3 << (1 * 2));
    GPIOA->MODER |= (3 << (4 * 2));
}