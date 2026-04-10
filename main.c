#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

//Carro
#define LED_VERDE 14
#define LED_AMARELO 26
#define LED_VERMELHO 25
#define BOTAO 4

//Pedestre
#define LED_PED_VERDE 21
#define LED_PED_VERMELHO 18
#define BOTAO_PED 23

//Estados
typedef enum {
    VERMELHO,
    VERDE,
    AMARELO,
    PEDESTRE
} Estado;

//Variáveis
int contadorCarros = 0;
int estadoBotaoAnterior = 0;

int pedidoPedestre = 0;
int estadoBotaoPedAnterior = 0;

// Botão do carro ( o contador de carros)
void verificarBotao() {
    int estado = gpio_get_level(BOTAO);

    if (estado == 1 && estadoBotaoAnterior == 0) {
        contadorCarros++;
        printf("🚗 +1 carro | Total: %d\n", contadorCarros);
        vTaskDelay(150 / portTICK_PERIOD_MS);
    }

    estadoBotaoAnterior = estado;
}

//Botão pedestre
void verificarBotaoPedestre() {
    int estado = gpio_get_level(BOTAO_PED);

    if (estado == 1 && estadoBotaoPedAnterior == 0) {
        pedidoPedestre = 1;
        printf("🙎🏾‍♀️ Pedido de travessia\n");
        vTaskDelay(200 / portTICK_PERIOD_MS);
    }

    estadoBotaoPedAnterior = estado;
}


void app_main() {

    // Reset
    gpio_reset_pin(LED_VERDE);
    gpio_reset_pin(LED_AMARELO);
    gpio_reset_pin(LED_VERMELHO);
    gpio_reset_pin(BOTAO);

    gpio_reset_pin(LED_PED_VERDE);
    gpio_reset_pin(LED_PED_VERMELHO);
    gpio_reset_pin(BOTAO_PED);

    // Direções
    gpio_set_direction(LED_VERDE, GPIO_MODE_OUTPUT);
    gpio_set_direction(LED_AMARELO, GPIO_MODE_OUTPUT);
    gpio_set_direction(LED_VERMELHO, GPIO_MODE_OUTPUT);

    gpio_set_direction(BOTAO, GPIO_MODE_INPUT);
    gpio_set_pull_mode(BOTAO, GPIO_PULLDOWN_ONLY);

    gpio_set_direction(LED_PED_VERDE, GPIO_MODE_OUTPUT);
    gpio_set_direction(LED_PED_VERMELHO, GPIO_MODE_OUTPUT);

    gpio_set_direction(BOTAO_PED, GPIO_MODE_INPUT);
    gpio_set_pull_mode(BOTAO_PED, GPIO_PULLDOWN_ONLY);

    Estado estadoAtual = VERMELHO;

    while (1) {

        switch (estadoAtual) {

            //S. vermelho
            case VERMELHO:

                printf("🔴 Vermelho\n");

                gpio_set_level(LED_VERMELHO, 1);
                gpio_set_level(LED_VERDE, 0);
                gpio_set_level(LED_AMARELO, 0);

                gpio_set_level(LED_PED_VERDE, 1);
                gpio_set_level(LED_PED_VERMELHO, 0);

                for (int i = 0; i < 500; i++) {
                    verificarBotaoPedestre();
                    vTaskDelay(10 / portTICK_PERIOD_MS);
                }

                estadoAtual = VERDE;
                break;

            //S. verde
            case VERDE: {

                printf("🟢 Verde\n");

                gpio_set_level(LED_VERMELHO, 0);
                gpio_set_level(LED_VERDE, 1);

                gpio_set_level(LED_PED_VERDE, 0);
                gpio_set_level(LED_PED_VERMELHO, 1);

                int tempoBase = 5000;
                int limiteMax = 15000;
                int tempoAtual = tempoBase;
                int tempoPassado = 0;

                while (tempoPassado < tempoAtual) {

                    verificarBotao();
                    verificarBotaoPedestre();

                    //Aumenta tempo com carros
                    int novoTempo = tempoBase + (contadorCarros * 2000);
                    if (novoTempo > limiteMax) novoTempo = limiteMax;
                    tempoAtual = novoTempo;
                    if (tempoPassado % 1000 == 0) 
                    if (tempoPassado % 1000 == 0) {
                printf("Tempo Verde: %dms ~ Tempo ligado: %dms\n", tempoPassado, tempoAtual);
            }
             

                    // Se pedestre pediu (verde para e vai para o amarelo)
                    if (pedidoPedestre == 1) {
                        printf("🫷🏼 Pedestre solicitou parar\n");
                        break;
                    }

                    vTaskDelay(10 / portTICK_PERIOD_MS);
                    tempoPassado += 10;
                }

                estadoAtual = AMARELO;
                break;
            }

            //S. amarelo
            case AMARELO:

                printf("🟡 Amarelo\n");

                gpio_set_level(LED_VERDE, 0);
                gpio_set_level(LED_AMARELO, 1);

                gpio_set_level(LED_PED_VERDE, 0);
                gpio_set_level(LED_PED_VERMELHO, 1);

                for (int i = 0; i < 300; i++) {
                    verificarBotaoPedestre();
                    vTaskDelay(10 / portTICK_PERIOD_MS);
                }

                gpio_set_level(LED_AMARELO, 0);

                if (pedidoPedestre == 1) {
                    estadoAtual = PEDESTRE;
                } else {
                    estadoAtual = VERMELHO;
                }

                break;

            //Pedestre
            case PEDESTRE:

                printf("🚶 Pedestre liberado\n");

                gpio_set_level(LED_VERMELHO, 1);
                gpio_set_level(LED_VERDE, 0);

                gpio_set_level(LED_PED_VERMELHO, 0);
                gpio_set_level(LED_PED_VERDE, 1);

                vTaskDelay(5000 / portTICK_PERIOD_MS);

                gpio_set_level(LED_PED_VERDE, 0);
                gpio_set_level(LED_PED_VERMELHO, 1);

                pedidoPedestre = 0;
                contadorCarros = 0;

                estadoAtual = VERMELHO;
                break;
        }
    }
}