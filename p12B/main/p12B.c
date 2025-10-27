//Questão 12 - P1B

// b - O mutex  garante exclusão mutua no acesso ao cartão SD. Assim, apenas uma task por vez executa a escrita física, evitando que
// comandos de SPI se sobreponham e corrompam dados ou travem o barramento. Já a fila, organiza a comunicação entre as tasks produtoras 
// e a task consumidora. Cada envio faz cópia do item, e o kernel controla ordem e bloqueio.

//c - Sem o mutex, duas tasks poderiam acessar o SD simultaneamente, enviando comandos SPI sobrepostos. Isso causaria corrupção de arquivos,
// ou travamento do barramento e perda de determinismo no sistema.

#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"
#include "esp_log.h"

struct dados {
    int   tipo;   
    float valor;
};


QueueHandle_t fila;
SemaphoreHandle_t mutex_sd;

void task1(void *p){
    struct dados dado;
    dado.tipo = 0;
    while(true){
        dado.valor = 20.0 + (rand() % 100)/10.0;
        xQueueSend(fila, &dado, portMAX_DELAY);
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void task2(void *p){
    struct dados dado;
    dado.tipo = 1;
    while(true){
        dado.valor = 100.0 + (rand() % 50);
        xQueueSend(fila, &dado, portMAX_DELAY);
        vTaskDelay(pdMS_TO_TICKS(3000));
    }
}

void task3(void *p){
    struct dados dado;
    dado.tipo = 2;
    while(true){
        dado.valor = (rand() % 100);
        xQueueSend(fila, &dado, portMAX_DELAY);
        vTaskDelay(pdMS_TO_TICKS(7000));
    }
}

void task4(void *p){
    struct dados dado;
    float t=0, l=0, q=0;
    bool tem_t=false, tem_l=false, tem_q=false;

    while(true){
        if(xQueueReceive(fila, &dado, portMAX_DELAY)){
            if(dado.tipo == 0){ 
                t = dado.valor; tem_t = true; 
            }
            if(dado.tipo == 1){ 
                l = dado.valor; tem_l = true; 
            }
            if(dado.tipo == 2){ 
                q = dado.valor; tem_q = true;
            }
            if(tem_t && tem_l && tem_q){
                if(xSemaphoreTake(mutex_sd, portMAX_DELAY)){
                    ESP_LOGI("SD","Gravando: T=%.1f L=%.1f Q=%.1f", t,l,q);
                    xSemaphoreGive(mutex_sd);
                }
                tem_t = tem_l = tem_q = false; 
            }
        }
    }
}

void app_main(void){
    fila = xQueueCreate(10, sizeof(struct dados));
    mutex_sd = xSemaphoreCreateMutex();
    xTaskCreate(task1, "Temperatura", 2048, NULL, 1, NULL);
    xTaskCreate(task2, "Luminosidade",  2048, NULL, 1, NULL);
    xTaskCreate(task3, "Qualidade",   2048, NULL, 1, NULL);
    xTaskCreate(task4, "Registro", 4096, NULL, 2, NULL);
}
