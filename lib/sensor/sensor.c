#include "sensor.h"
#include "driver/gpio.h"

#define SENSOR_FIM GPIO_NUM_21 
#define SENSOR_IND GPIO_NUM_22 

void sensor_init(void){

    gpio_config_t io_conf = {
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_ENABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    io_conf.pin_bit_mask = (1ULL << SENSOR_FIM) | (1ULL << SEEK_END);

    gpio_config(&io_conf);
}

bool sensor_door_closed(void){
    return gpio_get_level(SENSOR_FIM);
}

bool sensor_piece_present(void){
    return gpio_get_level(SENSOR_IND);
}