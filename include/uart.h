#pragma once

#include <stdint.h>

// Initialize USART2 on PA2 (TX) / PA3 (RX)
void gpio_setup_uart(void);

void uart_setup(void);

// Send a single character
void uart_write_char(char c);

// Send a null-terminated string
void uart_write_string(const char *s);