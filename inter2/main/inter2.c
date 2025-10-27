#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"
#include "esp_attr.h"
#include "driver/gpio.h"

#define LED_1 GPIO_NUM_2
#define BOTAO1 GPIO_NUM_15


QueueHandle_t fila;

static void IRAM_ATTR isr_botao(void *arg) {
    int pino = (int) arg;                 // mesmo tipo da fila
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    xQueueSendFromISR(fila, &pino, NULL);   
}


void inter(void *params){
    int pino;
    int count = 0;
    while (1)
    {
        if (xQueueReceive(fila, &pino, portMAX_DELAY))
        {
            count++;
            printf("Numero de acionamentos: %d vezes\n", count);
        }
        
    }    
}

void app_main()
{
  // Configuração dos pinos dos LEDs 
  gpio_pad_select_gpio(LED_1);   
  // Configura os pinos dos LEDs como Output
  gpio_set_direction(LED_1, GPIO_MODE_OUTPUT);  
  // Configuração do pino do Botão
  gpio_pad_select_gpio(BOTAO1);

  // Configura o pino do Botão como Entrada
  gpio_set_direction(BOTAO1, GPIO_MODE_INPUT);

  // Configura o resistor de Pulldown para o botão (por padrão a entrada estará em Zero)
  gpio_pulldown_dis(BOTAO1);
    // Desabilita o resistor de Pull-up por segurança.
  gpio_pullup_en(BOTAO1);


  // Configura pino para interrupção
  gpio_set_intr_type(BOTAO1, GPIO_INTR_NEGEDGE); 

  fila = xQueueCreate(10, sizeof(int));
  xTaskCreate(&inter, "botao", 2048, NULL, 1, NULL);

  gpio_install_isr_service(0);
  gpio_isr_handler_add(BOTAO1, isr_botao, (void *) BOTAO1);

}