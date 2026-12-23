
#include "Device_Headers/RCC.h"

// Enable peripheral clocks

void RCC_AHB1_Enable(uint32_t mask)
{
    RCC->AHB1ENR |= mask;
    (void)RCC->AHB1ENR;
}

void RCC_AHB2_Enable(uint32_t mask)
{
    RCC->AHB2ENR |= mask;
    (void)RCC->AHB2ENR;
}

void RCC_AHB3_Enable(uint32_t mask)
{
    RCC->AHB3ENR |= mask;
    (void)RCC->AHB3ENR;
}

void RCC_APB1_Enable(uint32_t mask)
{
    RCC->APB1ENR1 |= mask;
    (void)RCC->APB1ENR1;
}

void RCC_APB1_2_Enable(uint32_t mask)
{
    RCC->APB1ENR2 |= mask;
    (void)RCC->APB1ENR2;
}

void RCC_APB2_Enable(uint32_t mask)
{
    RCC->APB2ENR |= mask;
    (void)RCC->APB2ENR;
}


// Disable peripheral clocks

void RCC_AHB1_Disable(uint32_t mask)
{
    RCC->AHB1ENR &= ~mask;
}

void RCC_AHB2_Disable(uint32_t mask)
{
    RCC->AHB2ENR &= ~mask;
}

void RCC_AHB3_Disable(uint32_t mask)
{
    RCC->AHB3ENR &= ~mask;
}

void RCC_APB1_Disable(uint32_t mask)
{
    RCC->APB1ENR1 &= ~mask;
}

void RCC_APB1_2_Disable(uint32_t mask)
{
    RCC->APB1ENR2 &= ~mask;
}

void RCC_APB2_Disable(uint32_t mask)
{
    RCC->APB2ENR &= ~mask;
}


// Reset selected AHB2 peripherals

void RCC_AHB2_Reset(uint32_t mask)
{
    RCC->AHB2RSTR |= mask;  // Assert reset
    RCC->AHB2RSTR &= ~mask; // Release reset
}
