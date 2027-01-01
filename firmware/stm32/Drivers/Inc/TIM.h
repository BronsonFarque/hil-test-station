
#ifndef TIM_H
#define TIM_H

#include <stdint.h>
typedef struct
{
    volatile uint32_t CR1;       // 0x00
    volatile uint32_t CR2;       // 0x04
    volatile uint32_t SMCR;      // 0x08
    volatile uint32_t DIER;      // 0x0C
    volatile uint32_t SR;        // 0x10
    volatile uint32_t EGR;       // 0x14
    volatile uint32_t CCMR1;     // 0x18
    volatile uint32_t CCMR2;     // 0x1C
    volatile uint32_t CCER;      // 0x20
    volatile uint32_t CNT;       // 0x24
    volatile uint32_t PSC;       // 0x28
    volatile uint32_t ARR;       // 0x2C
    uint32_t RESERVED0;          // 0x30
    volatile uint32_t CCR1;      // 0x34
    volatile uint32_t CCR2;      // 0x38
    volatile uint32_t CCR3;      // 0x3C
    volatile uint32_t CCR4;      // 0x40
} TIM_TypeDef;

#define TIM2_BASE 0x40000000UL
#define TIM2 ((TIM_TypeDef *)TIM2_BASE)

#define TIM5_BASE 0x40000C00UL
#define TIM5 ((TIM_TypeDef *)TIM5_BASE)

typedef struct
{
	volatile uint32_t CTRL;
	volatile uint32_t LOAD;
	volatile uint32_t VAL;
	volatile const uint32_t CALIB;
} SYSTICK_TypeDef;


#define SYSTICK_BASE 0xE000E010UL
#define SYSTICK ((SYSTICK_TypeDef *)SYSTICK_BASE)

void SysTick_Init(void);
void delay_ms(uint32_t ms);


// General timer control
void TIM_Init(TIM_TypeDef *tim);
void TIM_Start(TIM_TypeDef *tim);
void TIM_Stop(TIM_TypeDef *tim);
void TIM_ResetCounter(TIM_TypeDef *tim);

void TIM_SetPrescaler(TIM_TypeDef *tim, uint16_t psc);
void TIM_SetAutoReload(TIM_TypeDef *tim, uint32_t arr);
void TIM_GenerateUpdate(TIM_TypeDef *tim);

uint32_t TIM_GetCounter(TIM_TypeDef *tim);

// PWM configuration
void PWM_Init(TIM_TypeDef *tim, uint8_t channel);
void PWM_Start(TIM_TypeDef *tim, uint8_t channel);
void PWM_Stop(TIM_TypeDef *tim, uint8_t channel);

void PWM_SetFrequency(TIM_TypeDef *tim, uint32_t timer_clk, uint32_t freq_hz);
void PWM_SetDutyCycle(TIM_TypeDef *tim, uint8_t channel, uint32_t duty_percent);
void PWM_SetPolarity(TIM_TypeDef *tim, uint8_t channel, uint8_t polarity);

// Direct compare register access
void TIM_SetCompare(TIM_TypeDef *tim, uint8_t channel, uint32_t value);
uint32_t TIM_GetCompare(TIM_TypeDef *tim, uint8_t channel);

#endif
