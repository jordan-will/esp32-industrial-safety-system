#include "app.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "button.h"
#include "sensor.h"
#include "actuador.h"
#include "fsm.h"

void app_init(void)
{
    button_init();
    sensor_init();
    actuador_init();
    fsm_init();
}


void app_run(void)
{
    while (1)
    {
        fsm_update();
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}