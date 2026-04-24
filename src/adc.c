#include <stm32f0xx.h>

void adc_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_ADCEN;

    // Disable ADC if already on
    if (ADC1->CR & ADC_CR_ADEN)
    {
        ADC1->CR |= ADC_CR_ADDIS;
        while (ADC1->CR & ADC_CR_ADEN);
    }

    // Calibrate
    ADC1->CR |= ADC_CR_ADCAL;
    while (ADC1->CR & ADC_CR_ADCAL);

    // Enable
    ADC1->CR |= ADC_CR_ADEN;
    while (!(ADC1->ISR & ADC_ISR_ADRDY));
}

uint16_t adc_read(uint8_t channel)
{
    ADC1->CHSELR = (1 << channel);

    ADC1->CR |= ADC_CR_ADSTART;

    while (!(ADC1->ISR & ADC_ISR_EOC));

    return ADC1->DR;
}