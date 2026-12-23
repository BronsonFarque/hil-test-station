#include "Device_Headers/RCC.h"
#include "Device_Headers/GPIO.h"
#include "Device_Headers/TIM.h"

int main(void)
{
    RCC_AHB2_Enable(RCC_GPIOAEN);
    RCC_APB1_Enable(1U << 0);

    GPIO_Init(GPIOA, 0, GPIO_MODE_ALTERNATE);
    GPIO_SetAlternate(GPIOA, 0, AF1);

    TIM_Init(TIM2);
    PWM_Init(TIM2, 1);

    PWM_SetFrequency(TIM2, 4000000, 50);
    PWM_SetDutyCycle(TIM2, 1, 25);
    PWM_Start(TIM2, 1);

    SysTick_Init();

    while (1)
    {
        PWM_SetDutyCycle(TIM2, 1, 100);
        delay_ms(2000);

        PWM_SetDutyCycle(TIM2, 1, 50);
        delay_ms(2000);

        PWM_SetDutyCycle(TIM2, 1, 25);
        delay_ms(2000);

        PWM_SetDutyCycle(TIM2, 1, 50);
        delay_ms(2000);
    }
}





