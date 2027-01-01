/*
 * InterruptFrequency.h
 *
 *  Created on: Dec 30, 2026
 *      Author: bronsonf
 */

#ifndef INTERRUPT_FREQUENCY_H
#define INTERRUPT_FREQUENCY_H

#include <stdint.h>
#include "TIM.h"

typedef struct
{
    uint32_t frequency;
    uint32_t duration_ms;
    uint32_t expected;
    uint32_t received;
    uint32_t missed;
    float success_rate;
    uint32_t error;

} FrequencyResult;

FrequencyResult InterruptFrequency(TIM_TypeDef *pwm_tim,
                                   uint8_t pwm_channel,
                                   TIM_TypeDef *counter_tim,
                                   uint8_t counter_channel,
                                   uint32_t frequency,
                                   uint32_t duration_ms);

#endif // INTERRUPT_FREQUENCY_H
