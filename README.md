# Sistema de Monitoreo y Control Remoto de PCs mediante ESP32 y Flask

Este proyecto consiste en un sistema embebido basado en el microcontrolador **ESP32** y un servidor web **Flask** (Python) diseñado para monitorizar el estado (encendido/apagado) y controlar de manera remota estaciones de trabajo (PCs) a través de una red local Wi-Fi. 

---

##  Características principales
* **Monitoreo en tiempo real**: Realiza consultas de estado (*Ping*) a los ordenadores de la red local.
* **Control de energía inalámbrico**: Envía solicitudes remotas para encender o apagar las estaciones de trabajo de forma segura.
* **Interfaz física intuitiva**: Dispone de un menú interactivo en una pantalla LCD 16x2 y 3 botones físicos dedicados.
* **Arquitectura Cliente-Servidor**: El ESP32 actúa como cliente enviando peticiones HTTP GET a instancias centralizadas de Flask que ejecutan comandos nativos del sistema operativo.
* **Mando empotrable**: El diseño físico está concebido para ser integrado directamente en la pared de la oficina, evitando accesos no autorizados a la sala de servidores.

---

##  Requisitos de Hardware y Conexiones

### Componentes utilizados
| Componente | Cantidad | Descripción |
|---|---|---|
| ESP32 (ESP32-WROOM-32) | 1 | Cerebro del dispositivo con Wi-Fi integrado |
| Pantalla LCD 16x2 (I2C) | 1 | Interfaz visual de estado |
| Pulsadores físicos | 3 | Navegación y envío de comandos |
| Protoboard y Cables | 1 | Plataforma de conexiones |
| Fuente de Alimentación 5V / 2.4A | 1 | Alimentación mediante adaptador Micro-USB |

### Esquema de Pines (Pinout)
* **Pantalla LCD (I2C)**:
  * `VCC` -> Pin `5V` / `3V3` del ESP32
  * `GND` -> Pin `GND`
  * `SDA` -> Pin `GPIO 21` (I2C)
  * `SCL` -> Pin `GPIO 22` (I2C)
* **Botones Físicos (Configurados en Modo `INPUT_PULLUP`)**:
  * **Botón Cambio de Página**: Conectado al `GPIO 14`
  * **Botón Apagar**: Conectado al `GPIO 25`
  * **Botón Encender**: Conectado al `GPIO 26`
  * *Nota: El otro extremo de cada pulsador va directamente a un pin `GND`.*

---

##  Requisitos de Software e Instalación

### 1. Servidor Remoto (PCs a Controlar)
El sistema requiere que las computadoras objetivo tengan asignada una **IP estática** dentro de la misma subred (LAN) que el ESP32 y cuenten con Python instalado.

1. Instala el framework **Flask** abriendo tu consola (CMD/Terminal):
   ```bash
   pip install flask
