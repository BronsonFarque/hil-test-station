#include "InterruptTest.h"
#include "PWMTest.h"

extern "C" void app_main(void)
{
    PWMTest_Init();
    PWMTest_SetDutyCycle(50);
    PWMTest_SetFrequency(1000);
    InterruptTest_Init();
}
