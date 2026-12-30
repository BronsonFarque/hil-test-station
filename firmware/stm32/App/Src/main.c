#include "../Inc/PinMap.h"
#include "../Drivers/Inc/EXTI.h"
#include "../Drivers/Inc/GPIO.h"
#include "../Drivers/Inc/NVIC.h"
#include "../Drivers/Inc/RCC.h"
#include "../Drivers/Inc/TIM.h"
#include "../Drivers/Inc/UART.h"
#include "../Drivers/Inc/Captures.h"
#include "../Tests/Inc/InterruptLatency.h"

#include <stdio.h>
#include <inttypes.h>

int main(void)
{
    RCC_AHB2_Enable(RCC_GPIOAEN);
    RCC_APB1_Enable((1U << 0) | (1U << 17));

    // PA1 - TIM2 CH2 Output Compare
    GPIO_Init(HIL_IRQ1_PORT, HIL_IRQ1_PIN, GPIO_MODE_ALTERNATE);
    GPIO_SetAlternate(HIL_IRQ1_PORT, HIL_IRQ1_PIN, HIL_IRQ1_AF);

    // PA0 - TIM2 CH1 Input Capture
    GPIO_Init(HIL_RESPONSE_PORT, HIL_RESPONSE_PIN, GPIO_MODE_ALTERNATE);
    GPIO_SetAlternate(HIL_RESPONSE_PORT, HIL_RESPONSE_PIN, HIL_RESPONSE_AF);

    GPIO_Init(GPIOA, 2U, GPIO_MODE_ALTERNATE);
    GPIO_SetAlternate(GPIOA, 2U, AF_USART2);

    TIM_Init(TIM2);
    TIM_SetPrescaler(TIM2, 3U);
    TIM_SetAutoReload(TIM2, UINT32_MAX);
    TIM_GenerateUpdate(TIM2);

    UART_Init(USART2);
    UART_SetBaudRate(USART2, 4000000U, 9600U);
    UART_Enable(USART2);

    LatencyResult result = InterruptLatency(TIM2, 1, 2, 1000);
    char buffer[256];

    snprintf(buffer, sizeof(buffer),
             "Interrupt Latency Test\r\n"
             "Minimum: %" PRIu32 "\r\n"
             "Maximum: %" PRIu32 "\r\n"
             "Average: %" PRIu32 "\r\n"
             "Samples: %" PRIu32 "\r\n"
             "Error: %u\r\n",
             result.minimum,
             result.maximum,
             result.average,
             result.samples,
             (unsigned int)result.error);

    UART_WriteString(USART2, buffer);

    while (1) {}

}



