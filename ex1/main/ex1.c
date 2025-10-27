#include <stdio.h>
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define LED GPIO_NUM_33

void app_main(void) {
 
    gpio_reset_pin(LED);
    gpio_set_direction(LED, GPIO_MODE_OUTPUT);

    int estado = 0;
    while (1) {
        gpio_set_level(LED, estado);
        estado = !estado;
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

