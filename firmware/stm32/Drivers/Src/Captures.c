/*
 * Captures.c
 *
 *  Created on: Dec 29, 2026
 *      Author: bronsonf
 */


#include "Captures.h"

// Input Capture


void InputCapture_Init(TIM_TypeDef *tim, uint8_t channel)
{
    if (channel < 1U || channel > 4U)
        return;

    uint32_t cc_shift = (channel - 1U) * 4U;
    uint32_t ic_shift = ((channel - 1U) % 2U) * 8U;

    volatile uint32_t *ccmr;

    if (channel <= 2U)
        ccmr = &tim->CCMR1;
    else
        ccmr = &tim->CCMR2;

    tim->CCER &= ~(1U << cc_shift);        // CCxE
    tim->CCER &= ~(1U << (cc_shift + 1U)); // CCxP
    tim->CCER &= ~(1U << (cc_shift + 3U)); // CCxNP

    *ccmr &= ~(3U << ic_shift);            // CCxS
    *ccmr |= (1U << ic_shift);             // Direct input
    *ccmr &= ~(3U << (ic_shift + 2U));     // ICxPSC
    *ccmr &= ~(15U << (ic_shift + 4U));    // ICxF

    InputCapture_ClearFlag(tim, channel);
    InputCapture_ClearOvercapture(tim, channel);
}

void InputCapture_Start(TIM_TypeDef *tim, uint8_t channel)
{
    if (channel < 1U || channel > 4U)
        return;

    uint32_t shift = (channel - 1U) * 4U;

    tim->CCER |= (1U << shift);
}

void InputCapture_Stop(TIM_TypeDef *tim, uint8_t channel)
{
    if (channel < 1U || channel > 4U)
        return;

    uint32_t shift = (channel - 1U) * 4U;

    tim->CCER &= ~(1U << shift);
}

void InputCapture_SetEdge(TIM_TypeDef *tim, uint8_t channel,
                          uint8_t edge)
{
    if (channel < 1U || channel > 4U || edge > IC_BOTH)
        return;

    uint32_t shift = (channel - 1U) * 4U;
    uint32_t enabled = tim->CCER & (1U << shift);

    tim->CCER &= ~(1U << shift);

    tim->CCER &= ~(1U << (shift + 1U)); // CCxP
    tim->CCER &= ~(1U << (shift + 3U)); // CCxNP

    if (edge == IC_FALLING || edge == IC_BOTH)
        tim->CCER |= (1U << (shift + 1U));

    if (edge == IC_BOTH)
        tim->CCER |= (1U << (shift + 3U));

    tim->CCER |= enabled;
}

uint32_t InputCapture_Read(TIM_TypeDef *tim, uint8_t channel)
{
    switch (channel)
    {
        case 1: return tim->CCR1;
        case 2: return tim->CCR2;
        case 3: return tim->CCR3;
        case 4: return tim->CCR4;
        default: return 0U;
    }
}

uint8_t InputCapture_Available(TIM_TypeDef *tim, uint8_t channel)
{
    if (channel < 1U || channel > 4U)
        return 0U;

    return (tim->SR >> channel) & 1U;
}

uint8_t InputCapture_Overcapture(TIM_TypeDef *tim, uint8_t channel)
{
    if (channel < 1U || channel > 4U)
        return 0U;

    return (tim->SR >> (channel + 8U)) & 1U;
}

void InputCapture_ClearFlag(TIM_TypeDef *tim, uint8_t channel)
{
    if (channel < 1U || channel > 4U)
        return;

    tim->SR = ~(1U << channel);
}

void InputCapture_ClearOvercapture(TIM_TypeDef *tim, uint8_t channel)
{
    if (channel < 1U || channel > 4U)
        return;

    tim->SR = ~(1U << (channel + 8U));
}


// Output Captures

void OutputCompare_Init(TIM_TypeDef *tim, uint8_t channel)
{
    if (channel < 1U || channel > 4U)
        return;

    uint32_t cc_shift = (channel - 1U) * 4U;
    uint32_t oc_shift = ((channel - 1U) % 2U) * 8U;

    volatile uint32_t *ccmr;

    if (channel <= 2U)
        ccmr = &tim->CCMR1;
    else
        ccmr = &tim->CCMR2;

    tim->CCER &= ~(1U << cc_shift);        // CCxE
    tim->CCER &= ~(1U << (cc_shift + 1U)); // CCxP
    tim->CCER &= ~(1U << (cc_shift + 3U)); // CCxNP

    *ccmr &= ~(3U << oc_shift);            // CCxS: Output
    *ccmr &= ~(1U << (oc_shift + 2U));     // OCxFE
    *ccmr &= ~(1U << (oc_shift + 3U));     // OCxPE
    *ccmr &= ~(1U << (oc_shift + 7U));     // OCxCE

    OutputCompare_SetMode(tim, channel, OC_FORCE_INACTIVE);
    OutputCompare_ClearFlag(tim, channel);
}

void OutputCompare_Start(TIM_TypeDef *tim, uint8_t channel)
{
    if (channel < 1U || channel > 4U)
        return;

    uint32_t shift = (channel - 1U) * 4U;

    tim->CCER |= (1U << shift);
}

void OutputCompare_Stop(TIM_TypeDef *tim, uint8_t channel)
{
    if (channel < 1U || channel > 4U)
        return;

    uint32_t shift = (channel - 1U) * 4U;

    tim->CCER &= ~(1U << shift);
}

void OutputCompare_SetMode(TIM_TypeDef *tim, uint8_t channel, uint8_t mode)
{
    if (channel < 1U || channel > 4U || mode > 5U)
        return;

    uint32_t shift = ((channel - 1U) % 2U) * 8U;

    volatile uint32_t *ccmr;

    if (channel <= 2U)
        ccmr = &tim->CCMR1;
    else
        ccmr = &tim->CCMR2;

    *ccmr &= ~(7U << (shift + 4U));  // OCxM[2:0]
    *ccmr &= ~(1U << (shift + 16U)); // OCxM[3]

    *ccmr |= ((uint32_t)mode << (shift + 4U));
}

void OutputCompare_SetValue(TIM_TypeDef *tim, uint8_t channel, uint32_t value)
{
    switch (channel)
    {
        case 1:
            tim->CCR1 = value;
            break;

        case 2:
            tim->CCR2 = value;
            break;

        case 3:
            tim->CCR3 = value;
            break;

        case 4:
            tim->CCR4 = value;
            break;

        default:
            return;
    }
}

uint8_t OutputCompare_Matched(TIM_TypeDef *tim, uint8_t channel)
{
    if (channel < 1U || channel > 4U)
        return 0U;

    return (tim->SR >> channel) & 1U;
}

void OutputCompare_ClearFlag(TIM_TypeDef *tim, uint8_t channel)
{
    if (channel < 1U || channel > 4U)
        return;

    tim->SR = ~(1U << channel);
}
