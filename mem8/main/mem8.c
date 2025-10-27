#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_heap_caps.h" 
#include "esp_log.h"


void Task1(void * param)
{
  int stack_task = uxTaskGetStackHighWaterMark(NULL);
  ESP_LOGI("TASK", "Tamanho livre na Stack %d", stack_task); 

  
  char array1 [8000];
  memset(array1, 1, sizeof(array1));

  stack_task = uxTaskGetStackHighWaterMark(NULL);
  ESP_LOGI("TASK", "Tamanho livre na Stack %d",  stack_task);
  

  while(true)
  {
    vTaskDelay(pdMS_TO_TICKS(1000)); 
    //A8 - alocação dinamica dentro da task
    char *array;
    array = (char *) malloc(15000 * sizeof(char));
    memset(array, 1, 15000);
    ESP_LOGI("Task 1", "Espaço livre na HEAP %dkb", xPortGetFreeHeapSize()); 
    free(array);
    //A8 - verificando espaço
  }
}



void app_main(void)
{
    int quantidade = 3;
    float valor = 15.0;    

    printf("Quantidade: %d | Valor: %f \n", quantidade, valor);

    ESP_LOGI("RAM", "Espaço livre na HEAP - Pré-alocação: %d Bytes", xPortGetFreeHeapSize());
    
    char *array;
    array = (char *) malloc(2048 * sizeof(char));
     if(array == NULL){
    ESP_LOGE("RAM", "Falha na alocação de memória");
    }
    else
    {
        memset(array, 1, 2048);
        for(int i = 0; i < 2048; i++)
        {
            quantidade += array[i];
        }      
    }
    printf("Quantidade %d\n", quantidade);
    ESP_LOGI("RAM", "Espaço livre na HEAP - Pós-alocação    %d Bytes", xPortGetFreeHeapSize()); 
    free(array);
    ESP_LOGI("RAM", "Espaço livre na HEAP - Pós-desalocação    %d Bytes", xPortGetFreeHeapSize());

    int DRAM = heap_caps_get_free_size(MALLOC_CAP_8BIT);
    int IRAM = heap_caps_get_free_size(MALLOC_CAP_32BIT) - heap_caps_get_free_size(MALLOC_CAP_8BIT);

    ESP_LOGI("RAM", "Data RAM:        %d b", DRAM);
    ESP_LOGI("RAM", "Instruction RAM: %d b", IRAM);  
    
    
    int stack_main = uxTaskGetStackHighWaterMark(NULL);
    ESP_LOGI("RAM", "Tamanho livre na Stack %d", stack_main);
    
    
    xTaskCreate(&Task1, "Tarefa", 10000, NULL, 1, NULL);
    
    
    vTaskDelay(pdMS_TO_TICKS(1000));
    ESP_LOGI("RAM", "Espaço livre na HEAP - Após iniciar TASK %dkb", xPortGetFreeHeapSize());
    
}
