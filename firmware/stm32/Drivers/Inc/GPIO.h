#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>

// AHB2 peripheral bus base address
#define AHB2PERIPH_BASE 0x48000000UL

// GPIO peripheral base addresses
#define GPIOA_BASE (AHB2PERIPH_BASE + 0x0000UL)
#define GPIOB_BASE (AHB2PERIPH_BASE + 0x0400UL)
#define GPIOC_BASE (AHB2PERIPH_BASE + 0x0800UL)
#define GPIOD_BASE (AHB2PERIPH_BASE + 0x0C00UL)
#define GPIOE_BASE (AHB2PERIPH_BASE + 0x1000UL)
#define GPIOF_BASE (AHB2PERIPH_BASE + 0x1400UL)
#define GPIOG_BASE (AHB2PERIPH_BASE + 0x1800UL)
#define GPIOH_BASE (AHB2PERIPH_BASE + 0x1C00UL)

// GPIO register layout
typedef struct {
    volatile uint32_t MODER;    // 0x00: Pin mode configuration
    volatile uint32_t OTYPER;   // 0x04: Output type
    volatile uint32_t OSPEEDR;  // 0x08: Output speed
    volatile uint32_t PUPDR;    // 0x0C: Pull-up/down configuration
    volatile uint32_t IDR;      // 0x10: Input data register
    volatile uint32_t ODR;      // 0x14: Output data register
    volatile uint32_t BSRR;     // 0x18: Atomic bit set/reset
    volatile uint32_t LCKR;     // 0x1C: Pin configuration lock
    volatile uint32_t AFRL;     // 0x20: Alternate functions, pins 0-7
    volatile uint32_t AFRH;     // 0x24: Alternate functions, pins 8-15
    volatile uint32_t BRR;      // 0x28: Atomic bit reset
    volatile uint32_t ASCR;     // 0x2C: ADC analog switch control
} GPIO_TypeDef;

// Pointers to GPIO peripheral register blocks
#define GPIOA ((GPIO_TypeDef *)GPIOA_BASE)
#define GPIOB ((GPIO_TypeDef *)GPIOB_BASE)
#define GPIOC ((GPIO_TypeDef *)GPIOC_BASE)
#define GPIOD ((GPIO_TypeDef *)GPIOD_BASE)
#define GPIOE ((GPIO_TypeDef *)GPIOE_BASE)
#define GPIOF ((GPIO_TypeDef *)GPIOF_BASE)
#define GPIOG ((GPIO_TypeDef *)GPIOG_BASE)
#define GPIOH ((GPIO_TypeDef *)GPIOH_BASE)

// Pin modes (MODER: 2 bits per pin)
#define GPIO_MODE_INPUT      0U  // Digital input
#define GPIO_MODE_OUTPUT     1U  // Digital output
#define GPIO_MODE_ALTERNATE  2U  // Peripheral-controlled pin
#define GPIO_MODE_ANALOG     3U  // Analog mode

// Output types (OTYPER: 1 bit per pin)
#define GPIO_PUSH_PULL       0U  // Actively drives HIGH and LOW
#define GPIO_OPEN_DRAIN      1U  // Drives LOW or high impedance

// Internal resistors (PUPDR: 2 bits per pin)
#define GPIO_NO_PULL         0U  // No internal resistor
#define GPIO_PULL_UP         1U  // Weak connection to VDD
#define GPIO_PULL_DOWN       2U  // Weak connection to GND

// Output transition speed (OSPEEDR: 2 bits per pin)
#define GPIO_SPEED_LOW       0U
#define GPIO_SPEED_MEDIUM    1U
#define GPIO_SPEED_HIGH      2U
#define GPIO_SPEED_VERY_HIGH 3U

// Digital logic states
#define GPIO_LOW             0U
#define GPIO_HIGH            1U


// System
#define AF_SYSTEM       0U

// Timers
#define AF_TIM1         1U
#define AF_TIM2         1U
#define AF_TIM3         2U
#define AF_TIM4         2U
#define AF_TIM5         2U
#define AF_TIM8         3U
#define AF_TIM15        14U
#define AF_TIM16        14U
#define AF_TIM17        14U

// Low-power timers
#define AF_LPTIM1       1U
#define AF_LPTIM2       14U

// I2C
#define AF_I2C1         4U
#define AF_I2C2         4U
#define AF_I2C3         4U

// SPI
#define AF_SPI1         5U
#define AF_SPI2         5U
#define AF_SPI3         6U

// UART / USART
#define AF_USART1       7U
#define AF_USART2       7U
#define AF_USART3       7U
#define AF_UART4        8U
#define AF_UART5        8U
#define AF_LPUART1      8U

// CAN
#define AF_CAN1         9U

// USB
#define AF_USB_OTG_FS   10U

// External memory
#define AF_QUADSPI      10U
#define AF_FMC          12U
#define AF_SDMMC1       12U

// Audio
#define AF_DFSDM1       6U
#define AF_SAI1         13U
#define AF_SAI2         13U

// Other peripherals
#define AF_TSC          9U
#define AF_LCD          11U
#define AF_COMP1        12U
#define AF_COMP2        12U
#define AF_SWPMI1       12U
#define AF_EVENTOUT     15U

// Configure the operating mode of a GPIO pin
void GPIO_Init(GPIO_TypeDef *port, uint8_t pin, uint8_t mode);

// Set an output pin HIGH or LOW
void GPIO_Write(GPIO_TypeDef *port, uint8_t pin, uint8_t state);

// Read the current logic level of a GPIO pin
uint8_t GPIO_Read(GPIO_TypeDef *port, uint8_t pin);

// Invert the current output state
void GPIO_Toggle(GPIO_TypeDef *port, uint8_t pin);

// Configure the internal pull-up/down resistor
void GPIO_SetPull(GPIO_TypeDef *port, uint8_t pin, uint8_t pull);

// Configure the output transition speed
void GPIO_SetSpeed(GPIO_TypeDef *port, uint8_t pin, uint8_t speed);

// Configure push-pull or open-drain output
void GPIO_SetType(GPIO_TypeDef *port, uint8_t pin, uint8_t type);

void GPIO_SetAlternate(GPIO_TypeDef *port, uint8_t pin, uint8_t AF);


#endif // GPIO_H
