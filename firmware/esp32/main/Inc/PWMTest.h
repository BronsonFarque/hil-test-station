#pragma once

#define DUTY_RESOLUTION 10
#define DUTY_CYCLE_50 512
#define DUTY_CYCLE_25 256

#define PWM_CHANNEL LEDC_CHANNEL_0
#define PWM_TIMER   LEDC_TIMER_0
#define PWM_MODE    LEDC_LOW_SPEED_MODE
#define PWM_IDLE    0

#include <stdint.h>

void PWMTest_Init();

void PWMTest_SetFrequency(uint32_t frequency);
void PWMTest_SetDutyCycle(uint8_t duty_percent);

void PWMTest_Stop();