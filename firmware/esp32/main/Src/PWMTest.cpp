#include "PWMTest.h"
#include "PinMap.h"

#include "driver/gpio.h"
#include "esp_rom_sys.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/ledc.h"

#include <stdio.h>

void PWMTest_Init() 
{
    ledc_timer_config_t timer = {};

    timer.speed_mode = LEDC_LOW_SPEED_MODE;
    timer.timer_num = LEDC_TIMER_0;
    timer.duty_resolution = LEDC_TIMER_10_BIT;
    timer.freq_hz = 1000;
    timer.clk_cfg = LEDC_AUTO_CLK;

    ESP_ERROR_CHECK(ledc_timer_config(&timer));

    ledc_channel_config_t channel = {};

    channel.gpio_num = PWM_PIN;
    channel.channel = LEDC_CHANNEL_0;
    channel.intr_type = LEDC_INTR_DISABLE;
    channel.timer_sel = LEDC_TIMER_0;
    channel.duty = DUTY_CYCLE_50;
    channel.hpoint = 0U;
    channel.speed_mode = LEDC_LOW_SPEED_MODE;

    ESP_ERROR_CHECK(ledc_channel_config(&channel));

}

void PWMTest_SetDutyCycle(uint8_t duty_percent)
{
    if (duty_percent > 100U)
        return;

    uint32_t duty = ((1U << DUTY_RESOLUTION) * duty_percent) / 100U;

    ESP_ERROR_CHECK(ledc_set_duty(PWM_MODE, PWM_CHANNEL, duty));
    ESP_ERROR_CHECK(ledc_update_duty(PWM_MODE, PWM_CHANNEL));
}

void PWMTest_SetFrequency(uint32_t frequency)
{
    if (frequency == 0U)
        return;

    ESP_ERROR_CHECK(ledc_set_freq(PWM_MODE, PWM_TIMER, frequency));
}

void PWMTest_Stop()
{
    ESP_ERROR_CHECK(ledc_stop(PWM_MODE, PWM_CHANNEL, PWM_IDLE));
}