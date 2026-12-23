#ifndef RCC_H
#define RCC_H

#include <stdint.h>

// Peripheral and RCC base addresses
#define PERIPH_BASE     0x40000000UL
#define AHB1PERIPH_BASE (PERIPH_BASE + 0x20000UL)
#define RCC_BASE        (AHB1PERIPH_BASE + 0x1000UL)

// Reset and Clock Control register layout
typedef struct {
    // Clock configuration
    volatile uint32_t CR;          // 0x00: Clock control
    volatile uint32_t ICSCR;       // 0x04: Internal clock calibration
    volatile uint32_t CFGR;        // 0x08: System clock configuration
    volatile uint32_t PLLCFGR;     // 0x0C: Main PLL configuration
    volatile uint32_t PLLSAI1CFGR; // 0x10: PLLSAI1 configuration
    volatile uint32_t PLLSAI2CFGR; // 0x14: PLLSAI2 configuration

    // Clock interrupts
    volatile uint32_t CIER;        // 0x18: Interrupt enable
    volatile uint32_t CIFR;        // 0x1C: Interrupt flags
    volatile uint32_t CICR;        // 0x20: Interrupt flag clear
    uint32_t RESERVED0;            // 0x24: Reserved

    // Peripheral reset registers
    volatile uint32_t AHB1RSTR;    // 0x28: AHB1 reset
    volatile uint32_t AHB2RSTR;    // 0x2C: AHB2 reset
    volatile uint32_t AHB3RSTR;    // 0x30: AHB3 reset
    uint32_t RESERVED1;            // 0x34: Reserved
    volatile uint32_t APB1RSTR1;   // 0x38: APB1 reset group 1
    volatile uint32_t APB1RSTR2;   // 0x3C: APB1 reset group 2
    volatile uint32_t APB2RSTR;    // 0x40: APB2 reset
    uint32_t RESERVED2;            // 0x44: Reserved

    // Peripheral clock enable registers
    volatile uint32_t AHB1ENR;     // 0x48: AHB1 clock enable
    volatile uint32_t AHB2ENR;     // 0x4C: AHB2 clock enable
    volatile uint32_t AHB3ENR;     // 0x50: AHB3 clock enable
    uint32_t RESERVED3;            // 0x54: Reserved
    volatile uint32_t APB1ENR1;    // 0x58: APB1 clock enable group 1
    volatile uint32_t APB1ENR2;    // 0x5C: APB1 clock enable group 2
    volatile uint32_t APB2ENR;     // 0x60: APB2 clock enable
    uint32_t RESERVED4;            // 0x64: Reserved

    // Peripheral clocks during Sleep and Stop modes
    volatile uint32_t AHB1SMENR;   // 0x68: AHB1 sleep/stop enable
    volatile uint32_t AHB2SMENR;   // 0x6C: AHB2 sleep/stop enable
    volatile uint32_t AHB3SMENR;   // 0x70: AHB3 sleep/stop enable
    uint32_t RESERVED5;            // 0x74: Reserved
    volatile uint32_t APB1SMENR1;  // 0x78: APB1 sleep/stop group 1
    volatile uint32_t APB1SMENR2;  // 0x7C: APB1 sleep/stop group 2
    volatile uint32_t APB2SMENR;   // 0x80: APB2 sleep/stop enable
    uint32_t RESERVED6;            // 0x84: Reserved

    // Additional clock configuration
    volatile uint32_t CCIPR;       // 0x88: Peripheral clock selection
    uint32_t RESERVED7;            // 0x8C: Reserved
    volatile uint32_t BDCR;        // 0x90: Backup domain control
    volatile uint32_t CSR;         // 0x94: Clock control and status
} RCC_TypeDef;

// Pointer to RCC register block
#define RCC ((RCC_TypeDef *)RCC_BASE)

// GPIO clock enable masks (AHB2ENR)
#define RCC_GPIOAEN (1U << 0)
#define RCC_GPIOBEN (1U << 1)
#define RCC_GPIOCEN (1U << 2)
#define RCC_GPIODEN (1U << 3)
#define RCC_GPIOEEN (1U << 4)
#define RCC_GPIOFEN (1U << 5)
#define RCC_GPIOGEN (1U << 6)
#define RCC_GPIOHEN (1U << 7)

// Enable selected peripheral clocks
void RCC_AHB1_Enable(uint32_t mask);
void RCC_AHB2_Enable(uint32_t mask);
void RCC_AHB3_Enable(uint32_t mask);
void RCC_APB1_Enable(uint32_t mask);
void RCC_APB1_2_Enable(uint32_t mask);
void RCC_APB2_Enable(uint32_t mask);

// Disable selected peripheral clocks
void RCC_AHB1_Disable(uint32_t mask);
void RCC_AHB2_Disable(uint32_t mask);
void RCC_AHB3_Disable(uint32_t mask);
void RCC_APB1_Disable(uint32_t mask);
void RCC_APB1_2_Disable(uint32_t mask);
void RCC_APB2_Disable(uint32_t mask);



// Reset selected AHB2 peripherals to their default state
void RCC_AHB2_Reset(uint32_t mask);

#endif
