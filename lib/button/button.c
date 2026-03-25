#include "button.h"
#include "driver/gpio.h"
#include "esp_attr.h"
#include <stdint.h>

#define BTN1 GPIO_NUM_18 
#define BTN2 GPIO_NUM_19 

static volatile bool btn1_flag = false;
static volatile bool btn2_flag = false;

static void IRAM_ATTR isr_handler(void* arg){
    int gpio = (int) arg;
    if(gpio == BTN1){
        btn1_flag = true;
    }else if(gpio == BTN2){
        btn2_flag = true;
    }
}

void button_init(void){
    gpio_config_t io_conf = {
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .intr_type = GPIO_INTR_NEGEDGE
    };


    io_conf.pin_bit_mask = (1ULL << BTN1) | (1ULL << BTN2);
    
    gpio_config(&io_conf);  

    gpio_install_isr_service(0);

    gpio_isr_handler_add(BTN1, isr_handler, (void*) BTN1);
    gpio_isr_handler_add(BTN2, isr_handler, (void*) BTN2);
}

bool button1_event(void){
    if(btn1_flag){
        btn1_flag = true;
        return true;
    }
    return false;
}

bool button2_event(void){
    if(btn2_flag){
        btn2_flag = false;
        return true;
    }
    return false;
}