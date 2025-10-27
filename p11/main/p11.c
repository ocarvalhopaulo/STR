//Questão 11- Controle Bomba

// Em sistemas multitarefa, duas tasks podem acessar a mesma variável ao mesmo tempo. Se isso for feito sem sincronização ocorrerá o que chamamos de race conditions, 
// podendo ler valores antigos ou inconsistentes. O semáforo binário garante que a task da bomba só leia estado_sensor depois do valor estar estável e validado pela task do sensor.


#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "driver/gpio.h"
#include "esp_log.h"

ww

SemaphoreHandle_t semaforo_bomba; 
volatile int estado_sensor = 0;    

void task_sensor(void *pvParameters) {
    int leitura_atual = 0;
    int contador = 0;
    int ultima_leitura = 0;

    gpio_set_direction(SENSOR_PIN, GPIO_MODE_INPUT);
    gpio_pullup_en(SENSOR_PIN);
    gpio_pulldown_dis(SENSOR_PIN);

    while (1) {
        leitura_atual = gpio_get_level(SENSOR_PIN);

        
        if (leitura_atual == ultima_leitura) {
            contador++;
        } 

        if (contador >= 3) {
            estado_sensor = leitura_atual;
            
            xSemaphoreGive(semaforo_bomba);
            contador = 0; 
        }

        vTaskDelay(pdMS_TO_TICKS(200)); 
    }
}

void task_bomba(void *pvParameters) {
    gpio_set_direction(BOMBA_PIN, GPIO_MODE_OUTPUT);

    while (1) {
        
        if (xSemaphoreTake(semaforo_bomba, portMAX_DELAY)) {
            if (estado_sensor == 0) {
                gpio_set_level(BOMBA_PIN, 1);  
                ESP_LOGI("BOMBA", "Nível alto detectado — bomba LIGADA");
            } else {
                gpio_set_level(BOMBA_PIN, 0);  
                ESP_LOGI("BOMBA", "Nível baixo — bomba DESLIGADA");
            }
        }
    }
}

void app_main(void) {
    semaforo_bomba = xSemaphoreCreateBinary();

    xTaskCreate(task_sensor, "Sensor", 2048, NULL, 1, NULL);
    xTaskCreate(task_bomba, "Bomba", 2048, NULL, 1, NULL);
}
