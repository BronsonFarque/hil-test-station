#include "Device_Headers/RCC.h"
#include "Device_Headers/GPIO.h"
#include "Device_Headers/TIM.h"
#include "Device_Headers/UART.h"

int main(void)
{
    // Enable peripheral clocks
    RCC_AHB2_Enable(RCC_GPIOAEN);
    RCC_APB1_Enable(1U << 17);

    // Configure PA2 as USART2 TX
    GPIO_Init(GPIOA, 2, GPIO_MODE_ALTERNATE);
    GPIO_SetAlternate(GPIOA, 2, AF7);

    // Configure PA3 as USART2 RX
    GPIO_Init(GPIOA, 3, GPIO_MODE_ALTERNATE);
    GPIO_SetAlternate(GPIOA, 3, AF7);

    // Configure USART2
    UART_Init(USART2);
    UART_SetBaudRate(USART2, 4000000, 115200);
    UART_Enable(USART2);

    SysTick_Init();

    while (1) {
        UART_WriteString(USART2, "1");
        delay_ms(1000);
        UART_WriteString(USART2, "0");
        delay_ms(1000);
    }
}



