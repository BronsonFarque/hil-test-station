/*
 * PulseCounter.c
 *
 *  Created on: Dec 30, 2026
 *      Author: bronsonf
 */

void PulseCounter_Init(TIM_TypeDef *tim, uint8_t channel)
{
    if (channel < 1U || channel > 2U)
        return;

    TIM_Init(tim);

    uint32_t cc_shift = (channel - 1U) * 4U;
    uint32_t ic_shift = (channel - 1U) * 8U;

    tim->CCER &= ~(1U << cc_shift);        // CCxE
    tim->CCER &= ~(1U << (cc_shift + 1U)); // CCxP
    tim->CCER &= ~(1U << (cc_shift + 3U)); // CCxNP

    tim->CCMR1 &= ~(3U << ic_shift);        // CCxS
    tim->CCMR1 |= (1U << ic_shift);         // Direct input
    tim->CCMR1 &= ~(3U << (ic_shift + 2U)); // ICxPSC
    tim->CCMR1 &= ~(15U << (ic_shift + 4U));// ICxF

    tim->SMCR &= ~(7U << 4); // TS

    if (channel == 1U)
        tim->SMCR |= (5U << 4); // TI1FP1
    else
        tim->SMCR |= (6U << 4); // TI2FP2

    tim->SMCR &= ~(7U << 0);  // SMS[2:0]
    tim->SMCR &= ~(1U << 16); // SMS[3]
    tim->SMCR |= (7U << 0);   // External clock mode 1

    tim->PSC = 0U;
    tim->ARR = UINT32_MAX;

    TIM_GenerateUpdate(tim);
    TIM_ResetCounter(tim);

    tim->SR = 0U;
}

void PulseCounter_Start(TIM_TypeDef *tim)
{
	tim->CR1 |= (1U << 0U);
}

void PulseCounter_Stop(TIM_TypeDef *tim)
{
	tim->CR1 &= ~(1U << 0U);
}

void PulseCounter_Reset(TIM_TypeDef *tim)
{
	tim->CNT = 0U;
}

uint32_t PulseCounter_Read(TIM_TypeDef *tim)
{
	return tim->CNT;
}
