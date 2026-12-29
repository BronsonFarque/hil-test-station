#ifndef EXTI_H
#define EXTI_H

#include <stdint.h>

#define APB2PERIPH_BASE 0x40010000UL

#define SYSCFG_BASE (APB2PERIPH_BASE + 0x0000UL)
#define EXTI_BASE   (APB2PERIPH_BASE + 0x0400UL)

// System configuration controller

typedef struct
{
    volatile uint32_t MEMRMP;     // 0x00
    volatile uint32_t CFGR1;      // 0x04
    volatile uint32_t EXTICR[4];  // 0x08 - 0x14
    volatile uint32_t SCSR;       // 0x18
    volatile uint32_t CFGR2;      // 0x1C
    volatile uint32_t SWPR;       // 0x20
    volatile uint32_t SKR;        // 0x24

} SYSCFG_TypeDef;

// External interrupt/event controller

typedef struct
{
    volatile uint32_t IMR1;       // 0x00
    volatile uint32_t EMR1;       // 0x04
    volatile uint32_t RTSR1;      // 0x08
    volatile uint32_t FTSR1;      // 0x0C
    volatile uint32_t SWIER1;     // 0x10
    volatile uint32_t PR1;        // 0x14
    uint32_t RESERVED0[2];        // 0x18 - 0x1C
    volatile uint32_t IMR2;       // 0x20
    volatile uint32_t EMR2;       // 0x24
    volatile uint32_t RTSR2;      // 0x28
    volatile uint32_t FTSR2;      // 0x2C
    volatile uint32_t SWIER2;     // 0x30
    volatile uint32_t PR2;        // 0x34

} EXTI_TypeDef;

#define SYSCFG ((SYSCFG_TypeDef *)SYSCFG_BASE)
#define EXTI   ((EXTI_TypeDef *)EXTI_BASE)

// SYSCFG peripheral clock
#define RCC_SYSCFGEN (1U << 0)

// GPIO port selection
#define EXTI_PORT_A 0U
#define EXTI_PORT_B 1U
#define EXTI_PORT_C 2U
#define EXTI_PORT_D 3U
#define EXTI_PORT_E 4U
#define EXTI_PORT_F 5U
#define EXTI_PORT_G 6U
#define EXTI_PORT_H 7U

// Trigger modes
#define EXTI_RISING  0U
#define EXTI_FALLING 1U
#define EXTI_BOTH    2U

// Initialization and configuration
void EXTI_Init(uint8_t port, uint8_t pin, uint8_t trigger);
void EXTI_SetSource(uint8_t port, uint8_t pin);
void EXTI_SetTrigger(uint8_t pin, uint8_t trigger);

// Interrupt control
void EXTI_Enable(uint8_t pin);
void EXTI_Disable(uint8_t pin);

// Rising edge detection
void EXTI_EnableRising(uint8_t pin);
void EXTI_DisableRising(uint8_t pin);

// Falling edge detection
void EXTI_EnableFalling(uint8_t pin);
void EXTI_DisableFalling(uint8_t pin);

// Event control
void EXTI_EnableEvent(uint8_t pin);
void EXTI_DisableEvent(uint8_t pin);

// Status
uint8_t EXTI_IsPending(uint8_t pin);
uint8_t EXTI_IsEnabled(uint8_t pin);

// Pending flag control
void EXTI_ClearPending(uint8_t pin);

// Software interrupt generation
void EXTI_SoftwareTrigger(uint8_t pin);

#endif // EXTI_H
