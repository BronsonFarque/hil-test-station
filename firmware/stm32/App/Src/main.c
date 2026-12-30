#include "../Inc/PinMap.h"
#include "../Drivers/Inc/EXTI.h"
#include "../Drivers/Inc/GPIO.h"
#include "../Drivers/Inc/NVIC.h"
#include "../Drivers/Inc/RCC.h"
#include "../Drivers/Inc/TIM.h"
#include "../Drivers/Inc/Captures.h"
#include "../Tests/Inc/InterruptLatency.h"

#include <stdio.h>
#include <inttypes.h>

int main(void)
{
    RCC_AHB2_Enable(BOARD_LED_CLOCK);

    GPIO_Init(HIL_RESPONSE_PORT, HIL_IRQ1_PIN, GPIO_MODE_OUTPUT);
    GPIO_Init(HIL_RESPONSE_PORT, HIL_RESPONSE_PIN, GPIO_MODE_INPUT);
    TIM_Init(TIM2);
    UART_Init(USART2);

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


}



