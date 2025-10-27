#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "esp_log.h"

QueueHandle_t fila_de_temperaturas;  // Ajuste 1 - criar handle e a fila na main
float temperatura_media;

void leitura_de_sensores(void *params)
{
  float temperatura;
  while (true)
  {
    // Leitura da temperatura do sensor
    temperatura = 20.0 + ((float)rand() / (float)(RAND_MAX / 10));
    // Ajuste 2 - criar send e a resposta
    long resposta = xQueueSend(fila_de_temperaturas, &temperatura, pdMS_TO_TICKS(1000));
    // Ajuste 3 - criar o if/else 
    if (resposta)
    {
      ESP_LOGI("Leitura", "Temperatura adicionada à Fila");
    }
    else
    {
      ESP_LOGE("Leitura", "Falha no envio da temperatura\n");
    }
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void calcula_media_movel(void *params)
{
  float temperatura = 0.0;
  float temperatura_anterior = 0.0;
  while (true)
  {
    // Ajuste 4 - criar if com receive
    if (xQueueReceive(fila_de_temperaturas, &temperatura, pdMS_TO_TICKS(5000)))
    {
      temperatura_media = (temperatura_anterior + temperatura) / 2.0;
      temperatura_anterior = temperatura;
      printf("Temperatura média %f\n", temperatura_media);
    }
  }
}

void app_main(void)
{
  fila_de_temperaturas = xQueueCreate(5, sizeof(float));
  xTaskCreate(&leitura_de_sensores, "Le Temperatura", 2048, NULL, 1, NULL);
  // Ajuste 5 - comentar task abaixo e testar. Depois descomentar e testar
  xTaskCreate(&calcula_media_movel, "Calcula temperatura média media", 2048, NULL, 2, NULL);
}