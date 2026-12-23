#include "Device_Headers/GPIO.h"

// Configure the operating mode of a pin
void GPIO_Init(GPIO_TypeDef *port, uint8_t pin, uint8_t mode)
{
    port->MODER &= ~(3U << (pin * 2));           // Clear mode bits
    port->MODER |= ((mode & 3U) << (pin * 2));  // Set desired mode
}

// Set an output pin HIGH or LOW
void GPIO_Write(GPIO_TypeDef *port, uint8_t pin, uint8_t state)
{
    if (state == GPIO_HIGH) {
        port->BSRR = (1U << pin);        // Set pin HIGH
    } else {
        port->BSRR = (1U << (pin + 16)); // Set pin LOW
    }
}

// Read the digital logic level of a pin
uint8_t GPIO_Read(GPIO_TypeDef *port, uint8_t pin)
{
    return (port->IDR >> pin) & 1U; // Isolate the desired input bit
}

// Invert the current output state
void GPIO_Toggle(GPIO_TypeDef *port, uint8_t pin)
{
    port->ODR ^= (1U << pin); // Flip the desired output bit
}

// Configure the internal pull-up or pull-down resistor
void GPIO_SetPull(GPIO_TypeDef *port, uint8_t pin, uint8_t pull)
{
    port->PUPDR &= ~(3U << (pin * 2));          // Clear pull bits
    port->PUPDR |= ((pull & 3U) << (pin * 2)); // Set desired pull
}

// Configure the output transition speed
void GPIO_SetSpeed(GPIO_TypeDef *port, uint8_t pin, uint8_t speed)
{
    port->OSPEEDR &= ~(3U << (pin * 2));           // Clear speed bits
    port->OSPEEDR |= ((speed & 3U) << (pin * 2)); // Set desired speed
}

// Configure the output as push-pull or open-drain
void GPIO_SetType(GPIO_TypeDef *port, uint8_t pin, uint8_t type)
{
    port->OTYPER &= ~(1U << pin);          // Clear type bit
    port->OTYPER |= ((type & 1U) << pin); // Set desired type
}


void GPIO_SetAlternate(GPIO_TypeDef *port, uint8_t pin, uint8_t AF)
{
    if (pin > 15 || AF > 15)
        return;

    if (pin <= 7)
    {
        port->AFRL &= ~(0xFU << (pin * 4));
        port->AFRL |=  ((uint32_t)AF << (pin * 4));
    }
    else
    {
        port->AFRH &= ~(0xFU << ((pin - 8) * 4));
        port->AFRH |=  ((uint32_t)AF << ((pin - 8) * 4));
    }
}
