/*co
 * InterruptFrequency.c
 *
 *  Created on: Dec 30, 2026
 *      Author: bronsonf
 */

#include "InterruptFrequency.h"

FrequencyResult InterruptFrequency(TIM_TypeDef *pwm_tim,
                                   uint8_t pwm_channel,
                                   TIM_TypeDef *counter_tim,
                                   uint8_t counter_channel,
                                   uint32_t frequency,
                                   uint32_t duration_ms)
{
    FrequencyResult result = {0};

    result.frequency = frequency;
    result.duration_ms = duration_ms;

    uint64_t expected = ((uint64_t)frequency * duration_ms) / 1000U;

    if (frequency == 0U || frequency > 2000000U ||
        expected == 0U || expected > UINT32_MAX ||
        pwm_tim == counter_tim ||
        pwm_channel < 1U || pwm_channel > 4U ||
        counter_channel < 1U || counter_channel > 2U)
    {
        result.error = 1U;
        return result;
    }

    result.expected = (uint32_t)expected;

    // Configure PWM
    TIM_Init(pwm_tim);
    PWM_Init(pwm_tim, pwm_channel);
    PWM_SetFrequency(pwm_tim, 4000000U, frequency);
    PWM_SetDutyCycle(pwm_tim, pwm_channel, 50U);

    // Configure response counter
    PulseCounter_Init(counter_tim, counter_channel);
    PulseCounter_Reset(counter_tim);

    // Run test
    PulseCounter_Start(counter_tim);
    PWM_Start(pwm_tim, pwm_channel);

    delay_ms(duration_ms);

    // Stop stimulus
    PWM_Stop(pwm_tim, pwm_channel);
    TIM_Stop(pwm_tim);

    delay_ms(1);

    // Collect results
    PulseCounter_Stop(counter_tim);

    result.received = PulseCounter_Read(counter_tim);

    if (result.received > result.expected)
    {
        result.error = 2U;
        return result;
    }

    result.missed = result.expected - result.received;

    result.success_rate = ((float)result.received /
                           result.expected) * 100.0f;

    return result;
}
