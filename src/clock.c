#include "stm32f0xx.h"

volatile uint32_t system_ticks = 0;

void SysTick_Handler(void)
{
    system_ticks++;
}

// ----------------------------------------
// Simple delay (ms)
// ----------------------------------------
void delay_ms(uint32_t ms)
{
    uint32_t start = system_ticks;
    while ((system_ticks - start) < ms);
}

// ----------------------------------------
// System Clock: 48 MHz from HSI via PLL
// ----------------------------------------
void clock_init(void)
{
    // 1. Enable HSI (8 MHz)
    RCC->CR |= RCC_CR_HSION;
    while (!(RCC->CR & RCC_CR_HSIRDY));

    // 2. Configure PLL
    // HSI / 2 * 12 = 48 MHz
    RCC->CFGR &= ~RCC_CFGR_PLLSRC;          // HSI/2
    RCC->CFGR &= ~RCC_CFGR_PLLMUL;
    RCC->CFGR |= RCC_CFGR_PLLMUL12;         // x12

    // 3. Enable PLL
    RCC->CR |= RCC_CR_PLLON;
    while (!(RCC->CR & RCC_CR_PLLRDY));

    // 4. Set Flash latency (required for 48 MHz)
    FLASH->ACR |= FLASH_ACR_LATENCY;

    // 5. Switch system clock to PLL
    RCC->CFGR &= ~RCC_CFGR_SW;
    RCC->CFGR |= RCC_CFGR_SW_PLL;

    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL);

    // 6. Configure SysTick (1 ms)
    SysTick_Config(48000);
}