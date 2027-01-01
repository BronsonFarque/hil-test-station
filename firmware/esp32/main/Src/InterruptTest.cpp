#include "InterruptTest.h"
#include "PinMap.h"

#include "driver/gpio.h"
#include "esp_rom_sys.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/ledc.h"

#include <stdio.h>


static volatile uint32_t interrupt_count = 0;

static void InterruptHandler(void *arg)
{
    gpio_set_level(RESPONSE_PIN, 1);
    gpio_set_level(RESPONSE_PIN, 0);

}

void InterruptTest_Init()
{
    gpio_config_t output = {};

    output.pin_bit_mask = (1ULL << RESPONSE_PIN);
    output.mode = GPIO_MODE_OUTPUT;
    output.pull_up_en = GPIO_PULLUP_DISABLE;
    output.pull_down_en = GPIO_PULLDOWN_DISABLE;
    output.intr_type = GPIO_INTR_DISABLE;

    ESP_ERROR_CHECK(gpio_config(&output));

    gpio_set_level(RESPONSE_PIN, 0);

    gpio_config_t input = {};

    input.pin_bit_mask = (1ULL << IRQ_INPUT_PIN);
    input.mode = GPIO_MODE_INPUT;
    input.pull_up_en = GPIO_PULLUP_DISABLE;
    input.pull_down_en = GPIO_PULLDOWN_ENABLE;
    input.intr_type = GPIO_INTR_POSEDGE;

    ESP_ERROR_CHECK(gpio_config(&input));

    ESP_ERROR_CHECK(gpio_install_isr_service(0));

    ESP_ERROR_CHECK(gpio_isr_handler_add(IRQ_INPUT_PIN, InterruptHandler, nullptr));

}


