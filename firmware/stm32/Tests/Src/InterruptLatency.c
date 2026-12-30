/*
 * InterruptLatency.c
 *
 *  Created on: Dec 29, 2026
 *      Author: bronsonf
 */

#include "InterruptLatency.h"
#include <stddef.h>

#define SAMPLE_COUNT 10U
#define TIMEOUT_TICKS 10000U



LatencyResult InterruptLatency(TIM_TypeDef *tim,
                               uint8_t in_channel,
                               uint8_t out_channel,
                               uint32_t trigger_ticks)
{
    LatencyResult result = {0};
    result.minimum = UINT32_MAX;

    uint32_t i = 0;
    uint32_t captures[SAMPLE_COUNT] = {0};

    if (tim == NULL ||
        in_channel < 1U || in_channel > 4U ||
        out_channel < 1U || out_channel > 4U ||
        in_channel == out_channel ||
        trigger_ticks == 0U ||
        trigger_ticks > UINT32_MAX - TIMEOUT_TICKS ||
        trigger_ticks + TIMEOUT_TICKS > tim->ARR)
    {
        result.error = LATENCY_INVALID_CONFIG;
        result.minimum = 0U;
        return result;
    }

    uint32_t deadline = trigger_ticks + TIMEOUT_TICKS;

    InitCapture(tim, in_channel, out_channel, trigger_ticks);

    while (i < SAMPLE_COUNT)
    {
        if (InputCapture_Available(tim, in_channel))
        {
            uint32_t response = InputCapture_Read(tim, in_channel);

            if (InputCapture_Overcapture(tim, in_channel))
            {
                result.error = LATENCY_OVERCAPTURE;
                break;
            }

            if (response < trigger_ticks || response >= deadline)
            {
                result.error = LATENCY_INVALID_CAPTURE;
                break;
            }

            uint32_t latency = response - trigger_ticks;

            if (latency < result.minimum)
                result.minimum = latency;

            if (latency > result.maximum)
                result.maximum = latency;

            captures[i] = latency;
            i++;

            if (i < SAMPLE_COUNT)
                ResetCapture(tim, in_channel, out_channel, trigger_ticks);
        }
        else if (tim->CNT >= deadline)
        {
            result.error = LATENCY_TIMEOUT;
            break;
        }
    }

    TIM_Stop(tim);
    OutputCompare_SetMode(tim, out_channel, OC_FORCE_INACTIVE);
    InputCapture_Stop(tim, in_channel);

    result.samples = i;
    result.average = GetAverage(captures, i);

    if (i == 0U)
        result.minimum = 0U;

    return result;
}

uint32_t GetAverage(const uint32_t captures[], uint32_t length)
{
    if (length == 0U)
        return 0U;

    uint64_t sum = 0U;

    for (uint32_t i = 0; i < length; i++)
    {
        sum += captures[i];
    }

    return (uint32_t)(sum / length);
}

void ResetCapture(TIM_TypeDef *tim,
                  uint8_t in_channel,
                  uint8_t out_channel,
                  uint32_t trigger_ticks) {
    TIM_Stop(tim);

    OutputCompare_SetMode(tim, out_channel, OC_FORCE_INACTIVE);

    TIM_ResetCounter(tim);

    InputCapture_ClearFlag(tim, in_channel);
    InputCapture_ClearOvercapture(tim, in_channel);
    OutputCompare_ClearFlag(tim, out_channel);

    OutputCompare_SetValue(tim, out_channel, trigger_ticks);
    OutputCompare_SetMode(tim, out_channel, OC_ACTIVE);

    TIM_Start(tim);
}

void InitCapture(TIM_TypeDef *tim,
                 uint8_t in_channel,
                 uint8_t out_channel,
                 uint32_t trigger_ticks) {

    TIM_Stop(tim);

    InputCapture_Init(tim, in_channel);
    InputCapture_SetEdge(tim, in_channel, IC_RISING);

    OutputCompare_Init(tim, out_channel);
    OutputCompare_Start(tim, out_channel);

    InputCapture_Start(tim, in_channel);

    ResetCapture(tim, in_channel, out_channel, trigger_ticks);
}
