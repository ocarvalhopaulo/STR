//Questão 12 - Sensores

// B - Sem a utilização da fila, as duas tasks poderiam escrever/ler ao mesmo tempo causando uma condição de corrida. Já com a fila, cada envio faz cópia do item e o 
//kernel controla acesso exclusivo a estrutura, evitando sobrescrita

// C - na fila de tamanho 1 com dois produtores simultaneos, se ambas as tasks chamarem xQueueSend numa fila cheia uma vai falhar ocorrendo corrompimento de dados
// O kernel mantém a disciplina de acesso e a ordem de desbloqueio é previsível (dependendo da prioridade)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"

QueueHandle_t fila_sensores;

struct dados {
    int   tipo;   
    float valor;
};

void temperatura(void *params)
{
  struct dados temperatura;

  temperatura.tipo = 1;

  while (true)
  {
    
    temperatura.valor = 20.0 + ((float)rand() / (float)(RAND_MAX / 10));
    
    long resposta = xQueueSend(fila_sensores, &temperatura, pdMS_TO_TICKS(1000));
    
    if (resposta)
    {
      ESP_LOGI("TEMPERATURA", "Temperatura adicionada a fila!\n");      
    }
    else
    {
      ESP_LOGE("TEMPERATURA", "Falha no envio da temperatura!\n");
    }
    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}

void umidade(void *params)
{
  struct dados umidade;

  umidade.tipo = 0;

  while (true)
  {
    
    umidade.valor = 20.0 + ((float)rand() / (float)(RAND_MAX / 10));
    
    long resposta = xQueueSend(fila_sensores, &umidade, pdMS_TO_TICKS(1000));
    
    if (resposta)
    {
      ESP_LOGI("UMIDADE", "Umidade adicionada a fila!\n");      
    }
    else
    {
      ESP_LOGE("UMIDADE", "Falha no envio da umidade!\n");
    }
    vTaskDelay(pdMS_TO_TICKS(5000));
  }
}

void UART(void *params)
{
    struct dados leitura;
    float soma = 0.0;
    int  count = 0;

    while (true) {
        if (xQueueReceive(fila_sensores, &leitura, portMAX_DELAY)) {
            if (leitura.tipo == 1) {  
                soma = soma + leitura.valor;
                count++;
            } else {              
                float media = soma/count;
                ESP_LOGI("UART", "Temperatura: %.2f | Umidade: %.2f", media, leitura.valor);
                soma = 0.0;
                count = 0;
            }
        }
    }
}

void app_main(void)
{
  fila_sensores = xQueueCreate(10, sizeof(struct dados));
  xTaskCreate(&temperatura, "Leitura temperatura", 2048, NULL, 1, NULL);
  xTaskCreate(&umidade, "Leitura umidade", 2048, NULL, 1, NULL);
  xTaskCreate(&UART, "Envio de dados", 2048, NULL, 2, NULL);
}