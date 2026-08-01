# Sistemas Embebidos - Tarea 5: ESP32-UART, I2C y FreeRTOS
## Ejercicio 1: Comunicación Serial Avanzada con UART2

**Institución:** Escuela Superior Politécnica del Litoral (ESPOL)    
**Autor:**  
* Dilan Matthew Chele Marcillo  

---

## 📖 Descripción del Proyecto
Este repositorio contiene la solución al Ejercicio 1 de la Tarea 5. Consiste en una aplicación desarrollada para el microcontrolador ESP32 utilizando el framework **ESP-IDF**. El sistema implementa un intérprete de comandos mediante comunicación serial utilizando exclusivamente el puerto **UART2**. 

El sistema es capaz de recibir comandos de texto mediante una lectura no bloqueante y responder de forma estructurada según la instrucción recibida.

### Comandos Soportados:
* `status`: Devuelve el estado actual del sistema y del actuador.
* `led on`: Enciende el LED conectado al pin 2.
* `led off`: Apaga el LED conectado al pin 2.
* `info`: Muestra información técnica del sistema (Baud Rate, Puerto, Contador de comandos).
* `reset`: Reinicia las variables internas del sistema.

---

## ⚙️ Código Fuente Organizado
El proyecto está estructurado utilizando el entorno de desarrollo PlatformIO. Los archivos principales son:
* `src/main.c`: Contiene la lógica principal en C, la configuración de pines UART y las tareas de FreeRTOS para la recepción de datos.
* `platformio.ini`: Archivo de configuración del entorno, frameworks y velocidad del monitor serial.
* `diagram.json` y `wokwi.toml`: Archivos de configuración para la simulación virtual.

---

## 🚀 Instrucciones de Compilación y Ejecución

### Requisitos Previos:
* Visual Studio Code.
* Extensión **PlatformIO IDE** instalada.
* Extensión **Wokwi Simulator** instalada y activada.

### Pasos para Ejecutar en Simulación (Wokwi):
1. Clonar este repositorio en tu máquina local.
2. Abrir la carpeta del proyecto en Visual Studio Code. PlatformIO inicializará automáticamente las dependencias.
3. Hacer clic en el icono del visto bueno (`✓`) **"Build"** en la barra inferior de PlatformIO para compilar el firmware (`firmware.bin` y `firmware.elf`).
4. Una vez que la terminal muestre `[SUCCESS]`, abrir el archivo `diagram.json`.
5. Presionar el botón **Play (verde)** en la pestaña del simulador de Wokwi.
6. Hacer clic en la terminal serial de Wokwi y escribir los comandos (ej. `led on`, `info`) presionando `Enter` para interactuar con el ESP32.