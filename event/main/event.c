#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "freertos/event_groups.h"
#include "esp_log.h"

EventGroupHandle_t eventGroupConectividade; //Ajuste 1 - Criar handle e flags
const int conexaoWifi = BIT0;
const int conexaoMQTT = BIT1;

SemaphoreHandle_t ligarMQTT;

void conectaWifi(void *params)
{
  while (true)
  {
    xEventGroupSetBits(eventGroupConectividade, conexaoWifi); //Ajuste 2 - setbit flag0
    ESP_LOGI("WIFI", "Conectado ao Wifi");
    xSemaphoreGive(ligarMQTT);
    vTaskDelay(pdMS_TO_TICKS(3000));
  }
}

void conectaMQTT(void *params)
{
  while (true)
  {
    xSemaphoreTake(ligarMQTT, portMAX_DELAY);
    ESP_LOGI("MQTT", "Conectado ao MQTT");
    xEventGroupSetBits(eventGroupConectividade, conexaoMQTT);   //Ajuste 3 - setbit flag1
  }
}

void processa_dados(void *params)
{
  while (true)
  {
    xEventGroupWaitBits(eventGroupConectividade, conexaoWifi | conexaoMQTT, true, true, portMAX_DELAY); //Ajuste 4 - waitbits
    printf("\nProcessando Dados\n\n");
    vTaskDelay(pdMS_TO_TICKS(1000));
    ESP_LOGI("TASK", "Desconecta da internet\n");
  }
}

void app_main(void)
{
  eventGroupConectividade = xEventGroupCreate(); //Ajuste 5 - criar evento
  ligarMQTT = xSemaphoreCreateBinary();

  xTaskCreate(&conectaWifi, "Conecta ao Wifi", 2048, NULL, 1, NULL);
  xTaskCreate(&conectaMQTT, "Conecta ao servidor MQTT", 2048, NULL, 1, NULL);
  xTaskCreate(&processa_dados, "Processa dados", 2048, NULL, 1, NULL);
}