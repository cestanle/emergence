#pragma once

#include <stdint.h>

void clock_init(void);
void delay_ms(uint32_t ms);

extern volatile uint32_t system_ticks;