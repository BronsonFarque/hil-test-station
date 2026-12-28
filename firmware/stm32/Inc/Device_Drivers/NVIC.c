#include "Device_Headers/NVIC.h"


void NVIC_EnableIRQ(uint32_t irq)
{
	uint32_t register_num = irq / 32U;
	uint32_t field = irq % 32U;

	NVIC->ISER[register_num] = (1U << field);
}

void NVIC_DisableIRQ(uint32_t irq)
{
	uint32_t register_num = irq / 32U;
	uint32_t field = irq % 32U;

	NVIC->ICER[register_num] = (1U << field);
}

void NVIC_SetPendingIRQ(uint32_t irq)
{
	uint32_t register_num = irq / 32U;
	uint32_t field = irq % 32U;

	NVIC->ISPR[register_num] = (1U << field);

}

void NVIC_ClearPendingIRQ(uint32_t irq)
{
	uint32_t register_num = irq / 32U;
	uint32_t field = irq % 32U;

	NVIC->ICPR[register_num] = (1U << field);
}

uint8_t NVIC_GetEnableIRQ(uint32_t irq)
{
    uint32_t register_num = irq / 32U;
    uint32_t field = irq % 32U;

    return (NVIC->ISER[register_num] >> field) & 1U;
}

uint8_t NVIC_GetPendingIRQ(uint32_t irq)
{
    uint32_t register_num = irq / 32U;
    uint32_t field = irq % 32U;

    return (NVIC->ISPR[register_num] >> field) & 1U;
}

uint8_t NVIC_GetActiveIRQ(uint32_t irq)
{
    uint32_t register_num = irq / 32U;
    uint32_t field = irq % 32U;

    return (NVIC->IABR[register_num] >> field) & 1U;
}

void NVIC_SetPriority(uint32_t irq, uint8_t priority)
{
    if (priority > 15U)
        return;

    NVIC->IPR[irq] = (priority << 4);
}

uint8_t NVIC_GetPriority(uint32_t irq)
{
    return NVIC->IPR[irq] >> 4;
}





