#include "actuador.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include "esp_err.h"
#include <stdbool.h>

#define ACTUADOR_GPIO GPIO_NUM_2

static esp_timer_handle_t actuador_timer;
static volatile bool actuador_active = false;

static void actuador_timer_callback(void* arg){
    //printf("TIMER CALLBACK\n");
    gpio_set_level(ACTUADOR_GPIO, 0);
    actuador_active = false;
}

void actuador_init(void){

    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << ACTUADOR_GPIO),
        .mode = GPIO_MODE_OUTPUT,
        .intr_type = GPIO_INTR_DISABLE
    };

    gpio_config(&io_conf);

    gpio_set_level(ACTUADOR_GPIO, 0);

    esp_timer_create_args_t timer_args = {
        .callback = &actuador_timer_callback,
        .dispatch_method = ESP_TIMER_TASK, 
        .name = "actuador_timer"
    };

    ESP_ERROR_CHECK(esp_timer_create(&timer_args, &actuador_timer));
}

void actuador_pulse(uint32_t duration_ms){

    if(actuador_active) return;

    actuador_active = true;
    gpio_set_level(ACTUADOR_GPIO, 1);

    esp_timer_stop(actuador_timer);  // segurança

    uint64_t duration_us = duration_ms * 1000;
    ESP_ERROR_CHECK(esp_timer_start_once(actuador_timer, duration_us));
}

bool actuator_is_active(void) {
    return actuador_active;
}