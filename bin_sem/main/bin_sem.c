#include <stdio.h>
#include <stdlib.h>
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/semphr.h"

SemaphoreHandle_t bin_semaphr;  //Ajuste 1 - Criar handle e semaforo na main

void connect_server(void *params){
    while (true)
    {
        ESP_LOGI("Servidor", "Conectado ao servidor");
        xSemaphoreGive(bin_semaphr);    //Ajuste 2 - Criar give
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
    
}

void data_process(void *params){
    while (true)
    {   
        xSemaphoreTake(bin_semaphr, portMAX_DELAY); //Ajuste 3 - Criar take
        printf("Página carregada!\n");
    }
    
}

void app_main(void)
{
    bin_semaphr = xSemaphoreCreateBinary();

    xTaskCreate(&connect_server, "connect", 2048, NULL, 1, NULL);
    xTaskCreate(&data_process, "plot", 2048, NULL, 1, NULL);

}
