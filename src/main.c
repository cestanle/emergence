#include <stm32f0xx.h>
#include "clock.h"
#include "uart.h"
#include <stdint.h>
#include "stdio.h"

#define ADC_AVG_SAMPLES  32
#define ADC_DEADBAND     4

// crude delay fallback (in case SysTick not used yet)
void delay(volatile uint32_t count)
{
    while (count--) {
        __NOP();
    }
}

uint16_t adc_read_avg(uint8_t channel)
{
    uint32_t sum = 0;

    for (uint8_t i = 0; i < ADC_AVG_SAMPLES; i++) {
        sum += adc_read(channel);
    }

    return (uint16_t)(sum / ADC_AVG_SAMPLES);
}

uint16_t latch_adc(uint16_t current_avg, uint16_t latched)
{
    if ((current_avg > latched + ADC_DEADBAND) ||
        (current_avg + ADC_DEADBAND < latched)) {
        return current_avg;
    }

    return latched;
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

    uint16_t a_latched = adc_read_avg(0);  // PA0
    uint16_t b_latched = adc_read_avg(1);  // PA1
    uint16_t c_latched = adc_read_avg(4);  // PA4

    while (1)
    {
        uint16_t a_avg = adc_read_avg(0);  // PA0
        uint16_t b_avg = adc_read_avg(1);  // PA1
        uint16_t c_avg = adc_read_avg(4);  // PA4

        a_latched = latch_adc(a_avg, a_latched);
        b_latched = latch_adc(b_avg, b_latched);
        c_latched = latch_adc(c_avg, c_latched);

        // same print as before
        sprintf(buf, "ADC,%u,%u\r\n", a_latched, b_latched);
        uart_write_string(buf);

        delay_ms(100);
    }
}