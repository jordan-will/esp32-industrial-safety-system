#include <stdio.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "button.h"
#include "sensor.h"

void app_main()
{

    sensor_init();
    button_init();

    while (1)
    {

        if (sensor_door_closed())
        {
            printf("Door CLOSED\n");
        }else{
            printf("Door OPENED\n");
        }

        if (sensor_piece_present())
        {
            printf("Piece PRESENT\n");
        }

        /*if(button1_event()){
            printf("BTN1 pressed\n");
        }
        if(button2_event()){
            printf("BTN2 pressed\n");
        }*/
    }

    vTaskDelay(500 / portTICK_PERIOD_MS);
}