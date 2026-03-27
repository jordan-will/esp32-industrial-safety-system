#include "button.h"
#include "driver/gpio.h"
#include "esp_attr.h"
#include "esp_timer.h"
#include <stdint.h>
#include <stdbool.h>

#define DEBOUNCE_TIME_US 50000

volatile bool btn1_flag = false;
volatile bool btn2_flag = false;
volatile bool reset_flag = false;

static int64_t last_btn1_time = 0;
static int64_t last_btn2_time = 0;
static int64_t last_reset_time = 0;

static void IRAM_ATTR isr_handler(void* arg)
{
    int gpio = (int) arg;

    if (gpio == BTN1) {
        btn1_flag = true;
    }
    else if (gpio == BTN2) {
        btn2_flag = true;
    }
    else if (gpio == BTN_RESET) {
        reset_flag = true;
    }
}

void button_init(void)
{
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << BTN1) |
                        (1ULL << BTN2) |
                        (1ULL << BTN_RESET),

        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_NEGEDGE
    };

    gpio_config(&io_conf);

    gpio_install_isr_service(0);

    gpio_isr_handler_add(BTN1, isr_handler, (void*) BTN1);
    gpio_isr_handler_add(BTN2, isr_handler, (void*) BTN2);
    gpio_isr_handler_add(BTN_RESET, isr_handler, (void*) BTN_RESET);
}


bool button1_event(void)
{
    int64_t now = esp_timer_get_time();

    if (btn1_flag && (now - last_btn1_time > DEBOUNCE_TIME_US))
    {
        btn1_flag = false;
        last_btn1_time = now;
        return true;
    }

    return false;
}

bool button2_event(void)
{
    int64_t now = esp_timer_get_time();

    if (btn2_flag && (now - last_btn2_time > DEBOUNCE_TIME_US))
    {
        btn2_flag = false;
        last_btn2_time = now;
        return true;
    }

    return false;
}

bool reset_event(void)
{
    int64_t now = esp_timer_get_time();

    if (reset_flag && (now - last_reset_time > DEBOUNCE_TIME_US))
    {
        reset_flag = false;
        last_reset_time = now;
        return true;
    }

    return false;
}