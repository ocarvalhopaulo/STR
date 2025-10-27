//Questão 11B

//b - usar uma variável global simples causaria uma condição de corrida, pois as duas tasks poderiam ler e escrever o valor ao mesmo tempo, sem controle.
// O semáforo binário é mais adequado porque garante sincronização da task do sensor e do sinal quando há presença. A task da lâmpada pegaria o semáforo para acender.De modo,
// o kernel controlaria o acesso e evitaria leituras incorretas.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "driver/gpio.h"
#include "esp_log.h"

#define SENSOR GPIO_NUM_11
#define LAMPADA GPIO_NUM_10

QueueHandle_t fila;

void sensor(void *params)
{
    int leitura = 1;
    gpio_set_direction(GPIO_NUM_11,GPIO_MODE_INPUT);
  while (true)
  {    
    int nivel = gpio_get_level(GPIO_NUM_11);
    
    if (nivel)
    {
      ESP_LOGI("SENSOR", "Presença detectada!\n");
      xQueueSend(fila, &leitura, portMAX_DELAY);      
    }
    else
    {
      vTaskDelay(pdMS_TO_TICKS(200));
    }
    
  }
}

void lampada(void *params)
{
  int leitura = 0;  
  while (true)
  {
    gpio_set_direction(GPIO_NUM_10,GPIO_MODE_OUTPUT);   
    if (xQueueReceive(fila, &leitura, portMAX_DELAY))
    {
      gpio_set_level(GPIO_NUM_10, 1);  
      ESP_LOGI("LAMPADA", "Lâmpada ligada!\n");      
      vTaskDelay(pdMS_TO_TICKS(5000));       
    }
    else
    {
      gpio_set_level(GPIO_NUM_10, 0);  
      ESP_LOGI("LAMPADA", "Lâmpada desligada!\n"); 
    }        
  }
}

void app_main(void)
{
  fila = xQueueCreate(10, sizeof(int));
  xTaskCreate(&sensor, "Leitura Sensor", 2048, NULL, 2, NULL);
  xTaskCreate(&lampada, "Acionamento", 2048, NULL, 1, NULL); 
}