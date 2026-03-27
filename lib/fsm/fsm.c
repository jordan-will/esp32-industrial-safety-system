#include "button.h"
#include "fsm.h"
#include "sensor.h"
#include "actuador.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include <stdbool.h>
#include <stdio.h>

#define ERROR_LED GPIO_NUM_4
#define LATCH_TIMER 6000000

typedef enum
{
    STATE_IDLE,
    STATE_WAIT_BTN2,
    STATE_ACTUATING,
    STATE_ERROR
} system_state_t;

static system_state_t state;

// timer control
static int64_t btn1_timer = 0;

static void error_led_on()
{
    gpio_set_level(ERROR_LED, 1);
}

static void error_led_off(void)
{
    gpio_set_level(ERROR_LED, 0);
}

void fsm_init(void)
{
    // button_init();

    state = STATE_IDLE;

    gpio_config_t io_conf = {
        .mode = GPIO_MODE_OUTPUT,
        .intr_type = GPIO_INTR_DISABLE};

    io_conf.pin_bit_mask = (1ULL << ERROR_LED);
    gpio_config(&io_conf);

    error_led_off();
}

void fsm_update(void)
{
    
    int64_t now = esp_timer_get_time();

    switch (state)
    {
    case STATE_IDLE:
        printf("DEBUG: IDLE STATE\n");
        if (button1_event())
        {
            printf("DEBUG: BTN1 EVT IDLE\n");
            btn1_timer = now;
            state = STATE_WAIT_BTN2;
        }
        else if (button2_event())
        {
            printf("DEBUG: BTN2 EVT IDLE\n");
            state = STATE_ERROR;
        }
        break;
    case STATE_WAIT_BTN2:
        printf("DEBUG: STATE_WAIT_BTN2 STATE\n");
        if ((now - btn1_timer) > LATCH_TIMER) //
        {
            printf("DEBUG: TIME REACHED\n");
            state = STATE_ERROR;
        }
        else if (button2_event())
        {
            printf("DEBUG: BTN2 EVT WAIT_BTN2\n");
            if (sensor_door_closed() && sensor_piece_present())
            {
                printf("DEBUG: SYSTEM STARTED\n");
                actuador_pulse(2000); // 300
                state = STATE_ACTUATING;
            }
            else
            {
                printf("DEBUG: SYSTEM STARTED ERROR\n");
                state = STATE_ERROR;
            }
        }
        /*else if (button1_event())
        {
            printf("DEBUG: BTN1 EVT ERROR\n");
            state = STATE_ERROR;
        }*/
        break;

    case STATE_ACTUATING:
        printf("DEBUG: STATE_ACTUATING\n");
        if (!actuator_is_active())
        {
            printf("DEBUG:: SYSTEM WORK FINISHED\n");
            state = STATE_IDLE;
        }
        break;

    case STATE_ERROR:
        printf("DEBUG:: STATE_ERROR\n");
        
        error_led_on();
        
        if (reset_event())
        {
            printf("DEBUG:: RESET TRIGGED\n");
            error_led_off();
            state = STATE_IDLE;
        }
        break;
    }
}