#include "../Inc/PinMap.h"

#include "../Drivers/Inc/EXTI.h"
#include "../Drivers/Inc/GPIO.h"
#include "../Drivers/Inc/NVIC.h"
#include "../Drivers/Inc/RCC.h"
#include "../Drivers/Inc/TIM.h"
#include "../Drivers/Inc/UART.h"
#include "../Drivers/Inc/Captures.h"
#include "../Drivers/Inc/PulseCounter.h"

#include "../Tests/Inc/InterruptLatency.h"
#include "../Tests/Inc/InterruptFrequency.h"

#include <stdio.h>
#include <inttypes.h>

void Hardware_Init(void);
LatencyResult Test1(void);
void Test2(LatencyResult result);
void Test3(void);


void SystemInit(void)
{
    volatile uint32_t *CPACR = (volatile uint32_t *)0xE000ED88UL;

    *CPACR |= (0xFU << 20); // Enable FPU (CP10 and CP11)

    __asm volatile ("dsb" ::: "memory");
    __asm volatile ("isb" ::: "memory");
}


int main(void)
{
    Hardware_Init();

    LatencyResult result = Test1();
    Test2(result);
    Test3();

    while (1) {}
}

void Hardware_Init(void)
{
    RCC_AHB2_Enable(RCC_GPIOAEN);

    // TIM2, TIM5, USART2
    RCC_APB1_Enable((1U << 0) | (1U << 3) | (1U << 17));

    // PA1 - Stimulus
    GPIO_Init(HIL_IRQ1_PORT, HIL_IRQ1_PIN, GPIO_MODE_ALTERNATE);
    GPIO_SetAlternate(HIL_IRQ1_PORT, HIL_IRQ1_PIN, HIL_IRQ1_AF);

    // PA0 - Response
    GPIO_Init(HIL_RESPONSE_PORT, HIL_RESPONSE_PIN, GPIO_MODE_ALTERNATE);

    // PA2 - USART2 TX
    GPIO_Init(GPIOA, 2U, GPIO_MODE_ALTERNATE);
    GPIO_SetAlternate(GPIOA, 2U, AF_USART2);

    UART_Init(USART2);
    UART_SetBaudRate(USART2, 4000000U, 9600U);
    UART_Enable(USART2);

    SysTick_Init();
}

LatencyResult Test1(void)
{
    // PA0 - TIM2 CH1
    GPIO_SetAlternate(HIL_RESPONSE_PORT, HIL_RESPONSE_PIN, 1U);

    TIM_Init(TIM2);
    TIM_SetPrescaler(TIM2, 0U);
    TIM_SetAutoReload(TIM2, UINT32_MAX);
    TIM_GenerateUpdate(TIM2);

    LatencyResult result = InterruptLatency(TIM2, 1, 2, 4000);

    char buffer[256];

    snprintf(buffer, sizeof(buffer),
             "\r\nTest 1 - Interrupt Latency\r\n"
             "--------------------------\r\n"
             "Minimum: %" PRIu32 " ticks\r\n"
             "Maximum: %" PRIu32 " ticks\r\n"
             "Average: %" PRIu32 " ns\r\n"
             "Samples: %" PRIu32 "\r\n"
             "Error:   %" PRIu32 "\r\n",
             result.minimum,
             result.maximum,
             result.average,
             result.samples,
             result.error);

    UART_WriteString(USART2, buffer);

    return result;
}

void Test2(LatencyResult result)
{
    if (result.error != 0U)
    {
        UART_WriteString(USART2, "\r\nTest 2 - Skipped\r\n");
        return;
    }

    char buffer[256];

    snprintf(buffer, sizeof(buffer),
             "\r\nTest 2 - Response Jitter\r\n"
             "--------------------------\r\n"
             "Jitter:  %" PRIu32 " ticks\r\n"
             "Std Dev: %.3f ticks\r\n"
             "P50:     %" PRIu32 " ticks\r\n"
             "P95:     %" PRIu32 " ticks\r\n"
             "P99:     %" PRIu32 " ticks\r\n",
             result.jitter,
             result.standard_deviation,
             result.p50,
             result.p95,
             result.p99);

    UART_WriteString(USART2, buffer);
}

void Test3(void)
{
    // PA0 - TIM5 CH1
    GPIO_SetAlternate(HIL_RESPONSE_PORT, HIL_RESPONSE_PIN, 2U);

    uint32_t frequencies[] = {
        1000, 5000, 10000, 25000, 50000, 100000, 200000
    };

    uint32_t length = sizeof(frequencies) / sizeof(frequencies[0]);

    char buffer[256];

    UART_WriteString(USART2, "\r\nTest 3 - Interrupt Frequency\r\n");
    UART_WriteString(USART2, "--------------------------\r\n");

    for (uint32_t i = 0; i < length; i++)
    {
        FrequencyResult result = InterruptFrequency(
            TIM2, 2, TIM5, 1, frequencies[i], 1000
        );

        snprintf(buffer, sizeof(buffer),
                 "\r\nFrequency: %" PRIu32 " Hz\r\n"
                 "Expected:  %" PRIu32 "\r\n"
                 "Received:  %" PRIu32 "\r\n"
                 "Missed:    %" PRIu32 "\r\n"
                 "Success:   %.2f%%\r\n"
                 "Error:     %" PRIu32 "\r\n",
                 result.frequency,
                 result.expected,
                 result.received,
                 result.missed,
                 result.success_rate,
                 result.error);

        UART_WriteString(USART2, buffer);
    }
}



