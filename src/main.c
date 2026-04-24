#include <stm32f0xx.h>
#include "clock.h"
#include "uart.h"
#include <stdint.h>
#include "stdio.h"

// crude delay fallback (in case SysTick not used yet)
void delay(volatile uint32_t count)
{
    while (count--) {
        __NOP();
    }
}



int main(void)
{
    // Init system clock (48 MHz + SysTick)
    clock_init();
    gpio_setup_inputs();
    gpio_setup_uart();
    uart_setup();
    
    adc_init();

    char buf[64];

while (1)
{
    uint16_t a = adc_read(0);  // PA0
    uint16_t b = adc_read(1);  // PA1
    uint16_t c = adc_read(4);  // PA4

    // simple print (no float yet)
    sprintf(buf, "%u,%u,%u\r\n", a, b, c);
    uart_write_string(buf);

    delay_ms(100);
}

    
}