#include "Device_Headers/RCC.h"
#include "Device_Headers/GPIO.h"
#include "Device_Headers/TIM.h"
#include "Device_Headers/EXTI.h"
#include "Device_Headers/NVIC.h"

int main(void)
{
    RCC_AHB2_Enable(RCC_GPIOAEN);

    GPIO_Init(GPIOA, 5, GPIO_MODE_OUTPUT);

    SysTick_Init();

    EXTI_ClearPending(1);
    EXTI_Enable(1);

    NVIC_SetPriority(EXTI1_IRQ, 2);
    NVIC_EnableIRQ(EXTI1_IRQ);

    while (1)
    {
        EXTI_SoftwareTrigger(1);
        delay_ms(1000);
    }
}

void EXTI1_IRQHandler(void)
{
    if (EXTI_IsPending(1))
    {
        EXTI_ClearPending(1);
        GPIO_Toggle(GPIOA, 5);
    }
}


