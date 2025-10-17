
// *** MAIN SETTINGS ***
// Replace this block with correct template settings.
// You can find it for every template here:
//
//   https://blynk.cloud/dashboard/templates

#include <SPI.h>
#include <Wire.h>  // 🔹 sirve para la comunicación I2C con la OLED
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>



#include <WiFi.h> // permite conectar el esp32 al wifi junto con el wificlient
#include <WiFiClient.h> 
#include <BlynkSimpleEsp32.h> // sirve para que el blynk se pueda comunicar con el esp

char ssid[] = "Estudiantes"; // el nombre de la red a la que esta conectado el esp
char pass[] = "Escuelas_2025"; // la contraseña de la red


// 🔹 configuración de la pantalla OLED
#define SCREEN_WIDTH 128  
#define SCREEN_HEIGHT 64  
#define OLED_RESET -1  
#define SCREEN_ADDRESS 0x3C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define VALVULA_PIN 17 // el pin del rele q uso

// 🔹 variable para saber si el botón está ON u OFF
int estado = 0;     
int estado_anterior = 0;
int xPos = SCREEN_WIDTH; // para el movimiento del texto

// este es el dibujo del matecito pero c pone asi para ahorrar espacio
const unsigned char cebando [] PROGMEM = {
};

#define BLYNK_TEMPLATE_ID "TMPL2l5gcuN5N"
#define BLYNK_TEMPLATE_NAME "CEBADOR DE MATE"


//#define BLYNK_TEMPLATE_ID "TMPL2VupCpP-n" // identifica tu proyecto
//#define BLYNK_TEMPLATE_NAME "CEBADOR DE MATE" // el nombre de tu proyecto
#define BLYNK_AUTH_TOKEN "jizlQK03tLrJrDWALezB_Saujrhl8S9G" // clave que conecta el esp32 con la cuenta d blynk

#define BLYNK_FIRMWARE_VERSION        "0.1.0"

#define BLYNK_PRINT Serial
//#define BLYNK_DEBUG

#define APP_DEBUG

#include "BlynkEdgent.h"

#define LED_PIN 2  // Use pin 2 for LED (change it, if your board uses another pin)


// V0 is a datastream used to transfer and store LED switch state.
// Evey time you use the LED switch in the app, this function
// will listen and update the state on device
BLYNK_WRITE(V0)
{
  int boton = param.asInt(); // la variable del boton v0 y el param.asint para que convierta los datos recibidos en numeros enteros, osea 1= encendido y 0= apagado
  digitalWrite(VALVULA_PIN, boton);
  estado = boton;  // 🔹 le ponemos nombre al boton y lo identificamos como estado

}


void ActualizarPantalla(){
    
    display.setTextSize(1.5);   // 🔹 es el tamaño del texto 
    display.setTextColor(WHITE);
    display.setCursor(xPos, 0);
  
    display.clearDisplay();
    
    //xPos = SCREEN_WIDTH; 

    if (estado) {  // 🔹 Si el botón está en ON
      display.drawBitmap(80, 20, cebando, 47, 47, BLACK, WHITE);
      display.println("cebando");
      display.println("su");
      display.println("terere");
    } else {            // 🔹 Si el botón está en OFF
      display.println("Cebador listo");
      display.println("y preparado");
      display.println("para su terere");
    }

    display.display();
    // 🔹 es la animacion de movimiento horizontal
    xPos -= 3; 
    if (xPos < -60) {  
      xPos = SCREEN_WIDTH;  
    }
  
}


void setup()
{
  pinMode(VALVULA_PIN, OUTPUT);
  digitalWrite(VALVULA_PIN, LOW); // esto es para que el pin este apagado desde un principio, osea este en 0

  Serial.begin(115200); // los bits por segundo

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass); // conecta el blynk a la red wifi

  // 🔹 Inicializar pantalla OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);  // 🔹 Si no detecta la pantalla se queda trabado acá
  }

  BlynkEdgent.begin();
}

void loop() {
  //BlynkEdgent.run();
 
  Blynk.run(); // sirve para que la conexion se mantenga y ve si hay cambios en la app
 
  ActualizarPantalla();
  
  delay(2);
}

