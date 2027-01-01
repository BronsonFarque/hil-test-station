/*
 * PWMFrequency.c
 *
 *  Created on: Dec 31, 2026
 *      Author: bronsonf
 */

#include "PWMFrequency.h"
#include "InterruptLatency.h"
#include "../Drivers/Inc/Captures.h"

#include <stddef.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

PWMResult PWMMeasurement(TIM_TypeDef *tim,
                         uint32_t target_frequency,
                         float target_duty,
                         uint32_t sample_count)
{
    PWMFrequencyResult result = {0};

    result.target_frequency = target_frequency;

    if (channel < 1U || channel > 4U ||
        target_frequency == 0U || sample_count == 0U)
    {
        result.error = 1U;
        return result;
    }

    TIM_Init(tim);
    TIM_SetPrescaler(tim, 0U);
    TIM_SetAutoReload(tim, 65535U);
    TIM_GenerateUpdate(tim);

    InputCapture_Init(tim, channel);
    InputCapture_SetEdge(tim, channel, IC_RISING);

    TIM_ResetCounter(tim);
    InputCapture_ClearFlag(tim, channel);
    InputCapture_ClearOvercapture(tim, channel);

    TIM_Start(tim);
    InputCapture_Start(tim, channel);

    uint64_t total_ticks = 0U;
    uint32_t start = tim->CNT;

    // Wait for first rising edge
    while (!InputCapture_Available(tim, channel))
    {
        if ((uint16_t)(tim->CNT - start) >= 40000U)
        {
            result.error = 2U;
            break;
        }
    }

    if (result.error == 0U)
    {
        uint32_t previous = InputCapture_Read(tim, channel);

        for (uint32_t i = 0; i < sample_count; i++)
        {
            start = tim->CNT;

            while (!InputCapture_Available(tim, channel))
            {
                if ((uint16_t)(tim->CNT - start) >= 40000U)
                {
                    result.error = 2U;
                    break;
                }
            }

            if (result.error != 0U)
                break;

            uint32_t current = InputCapture_Read(tim, channel);

            if (InputCapture_Overcapture(tim, channel))
            {
                result.error = 3U;
                break;
            }

            // Handle 16-bit counter rollover
            uint16_t period = (uint16_t)(current - previous);

            if (period == 0U)
            {
                result.error = 4U;
                break;
            }

            total_ticks += period;
            previous = current;
            result.samples++;
        }
    }

    TIM_Stop(tim);
    InputCapture_Stop(tim, channel);

    // Calculate frequency and percentage error
    if (result.samples > 0U)
    {
        result.measured_frequency =
            (4000000.0f * result.samples) / total_ticks;

        result.error_percent =
            (fabsf(result.measured_frequency - target_frequency)
            / target_frequency) * 100.0f;
    }

    return result;
}




