#include "Device_Headers/EXTI.h"

// Initialization and configuration

void EXTI_Init(uint8_t port, uint8_t pin, uint8_t trigger)
{
    if (port > 7U || pin > 15U || trigger > EXTI_BOTH)
        return;

    EXTI_Disable(pin);
    EXTI_SetSource(port, pin);
    EXTI_SetTrigger(pin, trigger);
    EXTI_ClearPending(pin);
    EXTI_Enable(pin);
}

void EXTI_SetSource(uint8_t port, uint8_t pin)
{
    if (pin > 15U || port > 7U)
        return;

    uint8_t register_num = pin / 4U;
    uint8_t field = (pin % 4U) * 4U;

    SYSCFG->EXTICR[register_num] &= ~(0xFU << field);
    SYSCFG->EXTICR[register_num] |= ((uint32_t)port << field);
}

void EXTI_SetTrigger(uint8_t pin, uint8_t trigger)
{
    if (pin > 15U || trigger > EXTI_BOTH)
        return;

    // Clear previous trigger configuration
    EXTI->RTSR1 &= ~(1U << pin);
    EXTI->FTSR1 &= ~(1U << pin);

    if (trigger == EXTI_RISING || trigger == EXTI_BOTH)
        EXTI->RTSR1 |= (1U << pin);

    if (trigger == EXTI_FALLING || trigger == EXTI_BOTH)
        EXTI->FTSR1 |= (1U << pin);
}

// Interrupt control

void EXTI_Enable(uint8_t pin)
{
    if (pin > 15U)
        return;

    EXTI->IMR1 |= (1U << pin);
}

void EXTI_Disable(uint8_t pin)
{
    if (pin > 15U)
        return;

    EXTI->IMR1 &= ~(1U << pin);
}

// Rising edge detection

void EXTI_EnableRising(uint8_t pin)
{
    if (pin > 15U)
        return;

    EXTI->RTSR1 |= (1U << pin);
}

void EXTI_DisableRising(uint8_t pin)
{
    if (pin > 15U)
        return;

    EXTI->RTSR1 &= ~(1U << pin);
}

// Falling edge detection

void EXTI_EnableFalling(uint8_t pin)
{
    if (pin > 15U)
        return;

    EXTI->FTSR1 |= (1U << pin);
}

void EXTI_DisableFalling(uint8_t pin)
{
    if (pin > 15U)
        return;

    EXTI->FTSR1 &= ~(1U << pin);
}

// Event control

void EXTI_EnableEvent(uint8_t pin)
{
    if (pin > 15U)
        return;

    EXTI->EMR1 |= (1U << pin);
}

void EXTI_DisableEvent(uint8_t pin)
{
    if (pin > 15U)
        return;

    EXTI->EMR1 &= ~(1U << pin);
}

// Status

uint8_t EXTI_IsPending(uint8_t pin)
{
    if (pin > 15U)
        return 0;

    return (EXTI->PR1 >> pin) & 1U;
}

uint8_t EXTI_IsEnabled(uint8_t pin)
{
    if (pin > 15U)
        return 0;

    return (EXTI->IMR1 >> pin) & 1U;
}

void EXTI_ClearPending(uint8_t pin)
{
    if (pin > 15U)
        return;

    EXTI->PR1 = (1U << pin); // Write 1 to clear
}

// Software interrupt generation

void EXTI_SoftwareTrigger(uint8_t pin)
{
    if (pin > 15U)
        return;

    EXTI->SWIER1 = (1U << pin);
}
