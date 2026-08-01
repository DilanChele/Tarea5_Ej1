#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include "driver/gpio.h"

// Configuración exacta para la tarea
#define UART_PORT      UART_NUM_2
#define UART_TX_PIN    17
#define UART_RX_PIN    16
#define UART_BUFFER_SIZE 1024
#define UART_BAUD_RATE 115200

#define LED_PIN 2

volatile int contador_comandos = 0;
volatile bool led_estado = false;

void uart_config_custom(uart_port_t uart_num, int baudrate, uart_word_length_t data_bits, uart_parity_t parity, uart_stop_bits_t stop_bits) {
    uart_config_t uart_config = {
        .baud_rate = baudrate,
        .data_bits = data_bits,
        .parity    = parity,
        .stop_bits = stop_bits,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_APB
    };
    
    uart_driver_delete(uart_num);
    ESP_ERROR_CHECK(uart_param_config(uart_num, &uart_config));
    ESP_ERROR_CHECK(uart_set_pin(uart_num, UART_TX_PIN, UART_RX_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
    ESP_ERROR_CHECK(uart_driver_install(uart_num, UART_BUFFER_SIZE, UART_BUFFER_SIZE, 0, NULL, 0));
}

void enviar_respuesta(const char* mensaje) {
    uart_write_bytes(UART_PORT, mensaje, strlen(mensaje));
}

void uart_rx_task(void *arg) {
    uint8_t rx_byte;
    char comando[100];
    int pos = 0;
    char respuesta[150];

    while (1) {
        // Leemos 1 letra a la vez
        int len = uart_read_bytes(UART_PORT, &rx_byte, 1, pdMS_TO_TICKS(20));

        if (len > 0) {
            // Si el usuario presiona Enter
            if (rx_byte == '\n' || rx_byte == '\r') {
                if (pos > 0) {
                    comando[pos] = '\0'; // Cierra la palabra
                    contador_comandos++;
                    
                    if (strcmp(comando, "status") == 0) {
                        sprintf(respuesta, "\r\n-> RESPUESTA: Estado OK. LED: %s\r\n> ", led_estado ? "ENCENDIDO" : "APAGADO");
                        enviar_respuesta(respuesta);
                    } 
                    else if (strcmp(comando, "led on") == 0) {
                        led_estado = true;
                        gpio_set_level(LED_PIN, 1);
                        enviar_respuesta("\r\n-> RESPUESTA: LED ENCENDIDO\r\n> ");
                    } 
                    else if (strcmp(comando, "led off") == 0) {
                        led_estado = false;
                        gpio_set_level(LED_PIN, 0);
                        enviar_respuesta("\r\n-> RESPUESTA: LED APAGADO\r\n> ");
                    } 
                    else if (strcmp(comando, "info") == 0) {
                        sprintf(respuesta, "\r\n-> RESPUESTA: Baud Rate: %d | Comandos Recibidos: %d\r\n> ", UART_BAUD_RATE, contador_comandos);
                        enviar_respuesta(respuesta);
                    } 
                    else if (strcmp(comando, "reset") == 0) {
                        contador_comandos = 0;
                        led_estado = false;
                        gpio_set_level(LED_PIN, 0);
                        enviar_respuesta("\r\n-> RESPUESTA: Variables reiniciadas.\r\n> ");
                    } 
                    else {
                        sprintf(respuesta, "\r\n-> ERROR: Comando '%s' no reconocido.\r\n> ", comando);
                        enviar_respuesta(respuesta);
                    }
                    pos = 0; // Limpia el buffer para la siguiente palabra
                }
            } 
            else {
                // Guarda la letra normal y la imprime en pantalla (Eco)
                if (pos < sizeof(comando) - 1) {
                    comando[pos++] = (char)rx_byte;
                    uart_write_bytes(UART_PORT, &rx_byte, 1); 
                }
            }
        }
    }
}

void app_main(void) {
    gpio_reset_pin(LED_PIN);
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);
    gpio_set_level(LED_PIN, 0);

    uart_config_custom(UART_PORT, UART_BAUD_RATE, UART_DATA_8_BITS, UART_PARITY_DISABLE, UART_STOP_BITS_1);
    
    enviar_respuesta("\r\n--- SISTEMA INICIADO UART2 ---\r\nEscribe un comando:\r\n> ");
    
    xTaskCreate(uart_rx_task, "uart_rx_task", 4096, NULL, 10, NULL);
}