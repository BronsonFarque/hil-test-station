#ifndef NVIC_H
#define NVIC_H

#include <stdint.h>

#define SCS_BASE  0xE000E000UL
#define NVIC_BASE (SCS_BASE + 0x0100UL)

typedef struct
{
    volatile uint32_t ISER[8];       // 0x000 - Interrupt Set Enable
    uint32_t RESERVED0[24];

    volatile uint32_t ICER[8];       // 0x080 - Interrupt Clear Enable
    uint32_t RESERVED1[24];

    volatile uint32_t ISPR[8];       // 0x100 - Interrupt Set Pending
    uint32_t RESERVED2[24];

    volatile uint32_t ICPR[8];       // 0x180 - Interrupt Clear Pending
    uint32_t RESERVED3[24];

    volatile const uint32_t IABR[8]; // 0x200 - Interrupt Active Bit
    uint32_t RESERVED4[56];

    volatile uint8_t IPR[240];       // 0x300 - Interrupt Priority

} NVIC_TypeDef;

#define NVIC ((NVIC_TypeDef *)NVIC_BASE)

// Implemented priority bits
#define NVIC_PRIORITY_BITS 4U
#define NVIC_MAX_PRIORITY_VALUE 15U

// External interrupt IRQ numbers
#define EXTI0_IRQ       6U
#define EXTI1_IRQ       7U
#define EXTI2_IRQ       8U
#define EXTI3_IRQ       9U
#define EXTI4_IRQ       10U
#define EXTI9_5_IRQ     23U
#define EXTI15_10_IRQ   40U

// Timer IRQ numbers
#define TIM2_IRQ        28U
#define TIM3_IRQ        29U
#define TIM4_IRQ        30U
#define TIM5_IRQ        50U
#define TIM6_DAC_IRQ    54U
#define TIM7_IRQ        55U

// UART IRQ numbers
#define USART1_IRQ      37U
#define USART2_IRQ      38U
#define USART3_IRQ      39U
#define UART4_IRQ       52U
#define UART5_IRQ       53U

// SPI IRQ numbers
#define SPI1_IRQ        35U
#define SPI2_IRQ        36U
#define SPI3_IRQ        51U

// I2C IRQ numbers
#define I2C1_EV_IRQ     31U
#define I2C1_ER_IRQ     32U
#define I2C2_EV_IRQ     33U
#define I2C2_ER_IRQ     34U
#define I2C3_EV_IRQ     72U
#define I2C3_ER_IRQ     73U

// ADC IRQ numbers
#define ADC1_2_IRQ      18U
#define ADC3_IRQ        47U

// DMA IRQ numbers
#define DMA1_CH1_IRQ    11U
#define DMA1_CH2_IRQ    12U
#define DMA1_CH3_IRQ    13U
#define DMA1_CH4_IRQ    14U
#define DMA1_CH5_IRQ    15U
#define DMA1_CH6_IRQ    16U
#define DMA1_CH7_IRQ    17U

// Interrupt control
void NVIC_EnableIRQ(uint32_t irq);
void NVIC_DisableIRQ(uint32_t irq);

// Pending interrupt control
void NVIC_SetPendingIRQ(uint32_t irq);
void NVIC_ClearPendingIRQ(uint32_t irq);

// Status
uint8_t NVIC_GetEnableIRQ(uint32_t irq);
uint8_t NVIC_GetPendingIRQ(uint32_t irq);
uint8_t NVIC_GetActiveIRQ(uint32_t irq);

// Priority configuration
void NVIC_SetPriority(uint32_t irq, uint8_t priority);
uint8_t NVIC_GetPriority(uint32_t irq);

#endif // NVIC_H
