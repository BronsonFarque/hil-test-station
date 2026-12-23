
#include "Device_Headers/TIM.h"

void TIM_Init(TIM_TypeDef *tim)
{
    tim->CR1 &= ~(1U << 0);  // Stop counter
    tim->CR1 &= ~(1U << 1);  // Enable update events
    tim->CR1 &= ~(1U << 3);  // Continuous operation
    tim->CR1 &= ~(1U << 4);  // Upcounting
    tim->CR1 &= ~(3U << 5);  // Edge-aligned
    tim->CR1 |=  (1U << 7);  // ARR preload

    tim->SMCR = 0;           // Internal clock
}

void TIM_Start(TIM_TypeDef *tim)
{
    tim->CR1 |= (1U << 0);
}

void TIM_Stop(TIM_TypeDef *tim)
{
    tim->CR1 &= ~(1U << 0);
}

void TIM_ResetCounter(TIM_TypeDef *tim)
{
    tim->CNT = 0;
}

void TIM_SetPrescaler(TIM_TypeDef *tim, uint16_t psc)
{
    tim->PSC = psc;
}

void TIM_SetAutoReload(TIM_TypeDef *tim, uint32_t arr)
{
    tim->ARR = arr;
}

void TIM_GenerateUpdate(TIM_TypeDef *tim)
{
    tim->EGR = (1U << 0);
}

uint32_t TIM_GetCounter(TIM_TypeDef *tim)
{
    return tim->CNT;
}

void PWM_Init(TIM_TypeDef *tim, uint8_t channel)
{
    if (channel < 1 || channel > 4)
        return;

    uint8_t ccmr_shift = ((channel - 1) % 2) * 8;
    uint8_t ccer_shift = (channel - 1) * 4;

    volatile uint32_t *ccmr;

    if (channel <= 2)
        ccmr = &tim->CCMR1;
    else
        ccmr = &tim->CCMR2;

    tim->CCER &= ~(1U << ccer_shift); // Disable channel
    *ccmr &= ~(3U << ccmr_shift);     // Output mode

    // Clear previous mode and select PWM mode 1
    *ccmr &= ~((7U << (ccmr_shift + 4)) |
               (1U << (ccmr_shift + 16)));

    *ccmr |= (6U << (ccmr_shift + 4));

    // Disable fast mode and external clearing
    *ccmr &= ~((1U << (ccmr_shift + 2)) |
               (1U << (ccmr_shift + 7)));

    *ccmr |= (1U << (ccmr_shift + 3)); // CCR preload

    // Active-high polarity
    tim->CCER &= ~((1U << (ccer_shift + 1)) |
                   (1U << (ccer_shift + 3)));
}

void PWM_Start(TIM_TypeDef *tim, uint8_t channel)
{
    if (channel < 1 || channel > 4)
        return;

    // Load buffered registers if timer is stopped
    if (!(tim->CR1 & (1U << 0)))
        TIM_GenerateUpdate(tim);

    tim->CCER |= (1U << ((channel - 1) * 4));

    TIM_Start(tim);
}

void PWM_Stop(TIM_TypeDef *tim, uint8_t channel)
{
    if (channel < 1 || channel > 4)
        return;

    // Disable channel without stopping other channels
    tim->CCER &= ~(1U << ((channel - 1) * 4));
}

void TIM_SetCompare(TIM_TypeDef *tim, uint8_t channel,
                    uint32_t value)
{
    switch (channel)
    {
        case 1: tim->CCR1 = value; break;
        case 2: tim->CCR2 = value; break;
        case 3: tim->CCR3 = value; break;
        case 4: tim->CCR4 = value; break;
    }
}

uint32_t TIM_GetCompare(TIM_TypeDef *tim, uint8_t channel)
{
    switch (channel)
    {
        case 1: return tim->CCR1;
        case 2: return tim->CCR2;
        case 3: return tim->CCR3;
        case 4: return tim->CCR4;
        default: return 0;
    }
}

void PWM_SetDutyCycle(TIM_TypeDef *tim, uint8_t channel,
                      uint32_t duty_percent)
{
    if (duty_percent > 100U)
        return;

    uint32_t arr = tim->ARR;

    if (arr == 0 || arr > 65534U)
        return;

    // CCR = (ARR + 1) * duty / 100
    uint32_t compare = ((arr + 1U) * duty_percent) / 100U;

    TIM_SetCompare(tim, channel, compare);
}

void PWM_SetFrequency(TIM_TypeDef *tim,
                      uint32_t timer_clk,
                      uint32_t freq_hz)
{
    if (freq_hz == 0 || freq_hz > timer_clk / 2U)
        return;

    // Choose smallest prescaler division that fits ARR
    uint64_t denominator = (uint64_t)freq_hz * 65535U;

    uint32_t divider =
        (timer_clk + denominator - 1U) / denominator;

    if (divider > 65536U)
        return;

    // Calculate period rounded to nearest counter tick
    uint64_t tick_freq = (uint64_t)freq_hz * divider;

    uint32_t period =
        (timer_clk + tick_freq / 2U) / tick_freq;

    if (period < 2 || period > 65535U)
        return;

    TIM_SetPrescaler(tim, divider - 1U);
    TIM_SetAutoReload(tim, period - 1U);
}

// 0 = active high, 1 = active low
void PWM_SetPolarity(TIM_TypeDef *tim,
                     uint8_t channel, uint8_t polarity)
{
    if (channel < 1 || channel > 4 || polarity > 1)
        return;

    uint8_t shift = ((channel - 1) * 4) + 1;

    tim->CCER &= ~(1U << shift);
    tim->CCER |= ((uint32_t)polarity << shift);
}

void SysTick_Init(void)
{
    SYSTICK->CTRL = 0;
    SYSTICK->LOAD = 3999; // 1 ms at 4 MHz
    SYSTICK->VAL = 0;

    SYSTICK->CTRL = (1U << 2) | (1U << 0);
}

void delay_ms(uint32_t ms)
{
    SYSTICK->VAL = 0;

    for (uint32_t i = 0; i < ms; i++)
    {
        while (!(SYSTICK->CTRL & (1U << 16)))
        {
        }
    }
}



