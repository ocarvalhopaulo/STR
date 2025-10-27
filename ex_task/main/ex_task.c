#include <stdio.h>
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"

void task1(void *paramms){
  while(true){
    ESP_LOGI("TASK1","Leitura de sensores");
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void task2(void *paramms){
  while(true){
    ESP_LOGI("TASK2","Escrita no display");
    vTaskDelay(pdMS_TO_TICKS(5000));
  }
}

void app_main(void) {
    
  xTaskCreate(&task1, "leitura", 1024, NULL, 1, NULL);
  xTaskCreate(&task2, "Display", 1024, NULL, 1, NULL);
  
}