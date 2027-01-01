/*
 * PWMFrequency.h
 *
 *  Created on: Dec 31, 2026
 *      Author: bronsonf
 */

#ifndef PWM_FREQUENCY_H
#define PWM_FREQUENCY_H

#include <stdint.h>
#include "TIM.h"

typedef struct
{
    // Test 4
    uint32_t target_frequency;
    float measured_frequency;
    float frequency_error;

    // Test 5
    float target_duty;
    float measured_duty;
    float duty_error;

    // Test 6
    uint32_t minimum_period;
    uint32_t maximum_period;
    float average_period;
    uint32_t jitter;
    float standard_deviation;

    uint32_t samples;
    uint32_t error;

} PWMResult;

PWMResult PWMMeasurement(TIM_TypeDef *tim,
                         uint32_t target_frequency,
                         float target_duty,
                         uint32_t sample_count);
#endif
