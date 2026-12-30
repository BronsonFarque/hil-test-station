/*
 * InterruptLatency.h
 *
 *  Created on: Dec 29, 2026
 *      Author: bronsonf
 */

#ifndef INTERRUPTLATENCY_H
#define INTERRUPTLATENCY_H

#include "../Drivers/Inc/Captures.h"
#include <stdint.h>

#define LATENCY_SUCCESS          0U
#define LATENCY_INVALID_CONFIG   1U
#define LATENCY_INVALID_CAPTURE  2U
#define LATENCY_TIMEOUT          3U
#define LATENCY_OVERCAPTURE      4U

typedef struct
{
    uint32_t minimum;
    uint32_t maximum;
    uint32_t average;
    uint32_t error;
    uint32_t samples;

} LatencyResult;

LatencyResult InterruptLatency(TIM_TypeDef *tim,
                          uint8_t in_channel,
                          uint8_t out_channel,
                          uint32_t trigger_ticks);

uint32_t GetAverage(const uint32_t captures[], uint32_t length);

void ResetCapture(TIM_TypeDef *tim,
				const uint8_t in_channel,
				const uint8_t out_channel,
				const uint32_t trigger_ticks);

void InitCapture(TIM_TypeDef *tim,
		const uint8_t in_channel,
		const uint8_t out_channel,
		const uint32_t trigger_ticks);

#endif /* TESTS_INC_INTERRUPTLATENCY_H_ */
