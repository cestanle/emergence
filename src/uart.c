#include <stm32f0xx.h>


void gpio_setup_uart(void) {

    RCC->AHBENR  |= RCC_AHBENR_GPIOAEN;
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

    // Set PA2, PA3 to Alternate Function
    GPIOA->MODER &= ~(3 << (2 * 2));
    GPIOA->MODER &= ~(3 << (3 * 2));

    GPIOA->MODER |=  (2 << (2 * 2)); // AF
    GPIOA->MODER |=  (2 << (3 * 2)); // AF

    // Select AF1 (USART2)
    GPIOA->AFR[0] &= ~(0xF << (2 * 4));
    GPIOA->AFR[0] &= ~(0xF << (3 * 4));

    GPIOA->AFR[0] |=  (1 << (2 * 4));
    GPIOA->AFR[0] |=  (1 << (3 * 4));
}

void uart_setup(void) {

    // Baud rate (assuming 48 MHz clock)
    USART2->BRR = 48000000 / 115200;

    // Enable TX + RX
    USART2->CR1 |= USART_CR1_TE | USART_CR1_RE;

    // Enable USART
    USART2->CR1 |= USART_CR1_UE;
}

void uart_write_char(char c)
{
    while (!(USART2->ISR & USART_ISR_TXE));
    USART2->TDR = c;
}

void uart_write_string(const char *s)
{
    while (*s)
    {
        uart_write_char(*s++);
    }
}