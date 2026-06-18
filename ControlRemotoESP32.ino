// =====================================================
// SISTEMA DE CONTROL REMOTO CON ESP32
// Proyecto Final TFG - Iván Rodríguez Moraleda
// Control remoto de PCs mediante ESP32 + Servidor Flask
// =====================================================

#include <WiFi.h>                    // Biblioteca para gestionar la conexión WiFi del ESP32
#include <LiquidCrystal_I2C.h>       // Biblioteca para controlar la pantalla LCD mediante I2C
#include <ESP32Ping.h>               // Biblioteca para realizar ping a dispositivos en la red
#include <ESPAsyncWebServer.h>       // Biblioteca para crear servidor web asíncrono en el ESP32

// ================== CONFIGURACIÓN LCD ==================
#define LCD_ADDRESS 0x3F             // Dirección I2C de la pantalla LCD (0x27 o 0x3F según modelo)
#define LCD_ROWS 2                   // Número de filas de la pantalla
#define LCD_COLS 16                  // Número de columnas de la pantalla

// ================== PINES DE BOTONES ==================
#define BUTTON_PIN          14       // Botón para cambiar entre PC1 y PC2
#define BUTTON_PIN_APAGAR   25       // Botón para apagar el PC seleccionado
#define BUTTON_PIN_ENCENDER 26       // Botón para encender el PC seleccionado

// ================== OBJETO LCD ==================
LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLS, LCD_ROWS);

// ================== CREDENCIALES WiFi ==================
const char* ssid = "Galaxy A51 4F42";
const char* password = "galaxy51a";

// ================== IPs DE LOS SERVIDORES (Flask) ==================
const IPAddress serverIP1(192, 168, 238, 157);   // PC 1
const int serverPort1 = 5000;

const IPAddress serverIP2(192, 168, 238, 158);   // PC 2
const int serverPort2 = 5000;

// ================== IPs PARA PING ==================
IPAddress ip_pc1(192, 168, 238, 157);
IPAddress ip_pc2(192, 168, 238, 158);

// ================== VARIABLES GLOBALES ==================
int currentPage = 1;           // 1 = PC1, 2 = PC2
bool buttonState = false;
bool previousButtonState = false;

AsyncWebServer server(80);     // Servidor web asíncrono en puerto 80

// =====================================================
// SETUP - Configuración inicial
// =====================================================
void setup() {
    Serial.begin(115200);                    // Iniciar comunicación serial para debugging
    
    // Inicializar LCD
    lcd.init();
    lcd.backlight();
    lcd.setCursor(0, 0);
    lcd.print("Estado del equipo");
    
    Serial.println("LCD inicializado");
    
    // Conexión WiFi
    Serial.println("Conectando a WiFi...");
    WiFi.begin(ssid, password);
    
    while (WiFi.status() != WL_CONNECTED) {
        delay(1000);
        Serial.println("Conectando a WiFi...");
        lcd.setCursor(0, 1);
        lcd.print("Conectando...");
    }
    
    Serial.println("Conexión WiFi establecida");
    lcd.setCursor(0, 1);
    lcd.print("WiFi conectado");
    delay(2000);
    lcd.clear();
    
    // Configurar pines de botones con pull-up interno
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    pinMode(BUTTON_PIN_APAGAR, INPUT_PULLUP);
    pinMode(BUTTON_PIN_ENCENDER, INPUT_PULLUP);
    
    // Iniciar servidor web
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send(200, "text/plain", "Presiona el botón 25 para apagar el equipo\nPresiona el botón 26 para encenderlo");
    });
    
    server.begin();
    Serial.println("Servidor web iniciado en ESP32");
}

// =====================================================
// LOOP PRINCIPAL
// =====================================================
void loop() {
    // Realizar ping al PC seleccionado
    bool pingResult;
    if (currentPage == 1) {
        pingResult = Ping.ping(ip_pc1);
    } else {
        pingResult = Ping.ping(ip_pc2);
    }
    
    // Mostrar información en LCD
    lcd.setCursor(0, 0);
    lcd.print("Estado del equipo");
    
    lcd.setCursor(0, 1);
    if (currentPage == 1) {
        lcd.print("PC 1: ");
    } else {
        lcd.print("PC 2: ");
    }
    
    lcd.setCursor(5, 1);
    if (pingResult) {
        lcd.print("on ");
    } else {
        lcd.print("off");
    }
    
    // Botón de cambio de PC
    buttonState = digitalRead(BUTTON_PIN);
    if (buttonState != previousButtonState && buttonState == LOW) {
        currentPage = (currentPage == 1) ? 2 : 1;
        delay(1000);                     // Debounce
    }
    previousButtonState = buttonState;
    
    // Botón Apagar
    if (digitalRead(BUTTON_PIN_APAGAR) == LOW) {
        Serial.println("Botón de apagado presionado");
        lcd.setCursor(0, 1);
        lcd.print("Apagando... ");
        enviarSolicitudApagado();
        delay(1000);
        lcd.clear();
    }
    
    // Botón Encender
    if (digitalRead(BUTTON_PIN_ENCENDER) == LOW) {
        Serial.println("Botón de encendido presionado");
        lcd.setCursor(0, 1);
        lcd.print("Encendiendo...");
        enviarSolicitudEncendido();
        delay(1000);
        lcd.clear();
    }
    
    delay(1000);   // Pausa principal del loop
}

// =====================================================
// FUNCIONES AUXILIARES
// =====================================================

void enviarSolicitudApagado() {
    WiFiClient client;
    IPAddress serverIP = (currentPage == 1) ? serverIP1 : serverIP2;
    int serverPort = (currentPage == 1) ? serverPort1 : serverPort2;
    
    if (client.connect(serverIP, serverPort)) {
        Serial.println("Conectado al servidor, enviando solicitud de apagado...");
        
        client.print("GET /shutdown HTTP/1.1\r\n");
        client.print("Host: ");
        client.print(serverIP.toString());
        client.print("\r\n");
        client.print("Connection: close\r\n\r\n");
        client.flush();
        client.stop();
        
        Serial.println("Solicitud de apagado enviada");
        lcd.setCursor(0, 1);
        lcd.print("Apagado enviado ");
        delay(2000);
        lcd.clear();
    } else {
        Serial.println("Error al conectar con el servidor web del equipo");
        lcd.setCursor(0, 1);
        lcd.print("Error al apagar ");
        delay(2000);
        lcd.clear();
    }
}

void enviarSolicitudEncendido() {
    WiFiClient client;
    IPAddress serverIP = (currentPage == 1) ? serverIP1 : serverIP2;
    int serverPort = (currentPage == 1) ? serverPort1 : serverPort2;
    
    if (client.connect(serverIP, serverPort)) {
        Serial.println("Conectado al servidor, enviando solicitud de encendido...");
        
        client.print("GET /startup HTTP/1.1\r\n");
        client.print("Host: ");
        client.print(serverIP.toString());
        client.print("\r\n");
        client.print("Connection: close\r\n\r\n");
        client.flush();
        client.stop();
        
        Serial.println("Solicitud de encendido enviada");
        lcd.setCursor(0, 1);
        lcd.print("Encendido enviado");
        delay(2000);
        lcd.clear();
    } else {
        Serial.println("Error al conectar con el servidor web del equipo");
        lcd.setCursor(0, 1);
        lcd.print("Error al encender");
        delay(2000);
        lcd.clear();
    }
}