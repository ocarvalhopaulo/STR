#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"
#include "driver/gpio.h"

#define LED_1 GPIO_NUM_2
#define BOTAO1 GPIO_NUM_15
#define BOTAO2 GPIO_NUM_12

void app_main()
{
  // Configuração dos pinos dos LEDs 
  gpio_reset_pin(LED_1);   
 
  // Configura os pinos dos LEDs como Output
  gpio_set_direction(LED_1, GPIO_MODE_OUTPUT); 

  // Configuração do pino do Botão
  gpio_reset_pin(BOTAO1);
  gpio_reset_pin(BOTAO2);
  // Configura o pino do Botão como Entrada
  gpio_set_direction(BOTAO1, GPIO_MODE_INPUT);
  gpio_set_direction(BOTAO2, GPIO_MODE_INPUT);
  // Configura o resistor de Pulldown para o botão (por padrão a entrada estará em Zero)
  gpio_pulldown_dis(BOTAO1);
  gpio_pulldown_dis(BOTAO2);
  // Desabilita o resistor de Pull-up por segurança.
  gpio_pullup_en(BOTAO1);
  gpio_pullup_en(BOTAO2);
  
  gpio_set_intr_type(BOTAO1,GPIO_INTR_NEGEDGE);
  gpio_set_intr_type(BOTAO1,GPIO_INTR_NEGEDGE);
 }
