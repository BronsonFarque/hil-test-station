#include "../Inc/PinMap.h"
#include "../Drivers/Inc/EXTI.h"
#include "../Drivers/Inc/GPIO.h"
#include "../Drivers/Inc/NVIC.h"
#include "../Drivers/Inc/RCC.h"
#include "../Drivers/Inc/TIM.h"

int main(void)
{
    RCC_AHB2_Enable(BOARD_LED_CLOCK);

    GPIO_Init(BOARD_LED_PORT, BOARD_LED_PIN, GPIO_MODE_OUTPUT);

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
        GPIO_Toggle(BOARD_LED_PORT, BOARD_LED_PIN);
    }
}


