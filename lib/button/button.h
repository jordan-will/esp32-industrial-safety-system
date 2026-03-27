#pragma once
#include <stdbool.h>

#define BTN1 GPIO_NUM_18 
#define BTN2 GPIO_NUM_19 
#define BTN_RESET GPIO_NUM_23

extern volatile bool btn1_flag;
extern volatile bool btn2_flag;
extern volatile bool reset_flag;

void button_init(void);

bool button1_event(void);
bool button2_event(void);
bool reset_event(void);