#include <stdio.h>
#include <stdlib.h>
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/semphr.h"

SemaphoreHandle_t mutexI2C;
float temperatura;

float acessa_i2c(int comando)
{
  if (comando == 1)
  {
    ESP_LOGI("I2C", "Leitura de temperatura");
    return 20.0 + ((float)rand() / (float)(RAND_MAX / 10));
  }
  else
  {
    ESP_LOGI("I2C", "Escrita no LCD");
    printf("TELA LCD: Temperatura Ambinete = %f\n", temperatura);
  }
  return 0;
}

void le_sensor(void *params)
{
  while (true)
  {
    if(xSemaphoreTake(mutexI2C, pdMS_TO_TICKS(1000))){
      temperatura = acessa_i2c(1);
      ESP_LOGI("Le Sensor", "Temperatura: %f\n", temperatura);    
      //xSemaphoreGive(mutexI2C);  
    }
    else{
      ESP_LOGE("Le Sensor", "Falha na leitura!");
    }
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void lcd_display(void *params)
{
  while (true)
  {
    if(xSemaphoreTake(mutexI2C, pdMS_TO_TICKS(1000))){
      ESP_LOGI("Display", "Escreve no display:");
      acessa_i2c(2);
      //xSemaphoreGive(mutexI2C);  
    }
    else{
      ESP_LOGE("Display", "Falha na escrita!");  
    }     
    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}

void app_main(void)
{
  mutexI2C = xSemaphoreCreateMutex();

  xTaskCreate(&le_sensor, "Leitura Sensor 1", 2048, NULL, 2, NULL);
  xTaskCreate(&lcd_display, "Atualização do Display", 2048, NULL, 2, NULL);
}
