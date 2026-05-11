#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

/// tiempos de tareas
#define T_TAREA_PANTALLA 800
#define T_TAREA_DHT11 2100
#define T_TAREA_LUZ 500
#define T_TAREA_LLUVIA 500

#define DHTPIN 2       
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Crear el objeto lcd: dirección 0x27, 16 columnas y 2 filas
LiquidCrystal_I2C lcd(0x27, 16, 2);

uint32_t pasado_1 = 0;
uint32_t pasado_2 = 0;
uint32_t pasado_3 = 0;
uint32_t pasado_4 = 0;
uint8_t contador = 0;
float h = 0, t = 0;
uint8_t lluvia = 0, luz = 0;

int sensor_lluvia = A1;
int fotoresistencia = A0;

void mostrar_temperatura(void);
void mostrar_lluvia_luz(void);

void setup() {
  lcd.init();
  lcd.backlight();
  
  lcd.setCursor(0, 0);
  lcd.print("ESTACION");
  lcd.setCursor(0, 1);
  lcd.print("METEOROLOGICA");
  delay(2000);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("INICIANDO");
  for(int i = 0; i < 16; i ++){
  lcd.setCursor(i, 1);
  lcd.print("#");
  delay(100);
  }
}

void loop() {
  /// leer temperatura y humedad
  if((millis() - pasado_1) >= T_TAREA_DHT11){
    h = dht.readHumidity();
    t = dht.readTemperature();
    pasado_1 = millis();
  }

  if((millis() - pasado_2) >= T_TAREA_LUZ){ /// leer luz
    luz = analogRead(fotoresistencia);
    pasado_2 = millis();
  }

  if((millis() - pasado_3) >= T_TAREA_LLUVIA){ /// leer lluvia
    lluvia = analogRead(sensor_lluvia);
    pasado_3 = millis();
  }
  

 if((millis() - pasado_4) >= T_TAREA_PANTALLA){ /// actualizar pantalla

    if(contador > 10){
      contador = 0;
    }
    else if(contador <= 5){
      mostrar_temperatura();
    }
    else{
      mostrar_lluvia_luz();
    }
    contador ++;
    pasado_4 = millis();
  }
}

/// funciones

void mostrar_temperatura(void){
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Temperatura: ");
    lcd.setCursor(13, 0);
    lcd.print(t);

    lcd.setCursor(0, 1);
    lcd.print("Humedad: ");
    lcd.setCursor(9, 1);
    lcd.print(h);
}

void mostrar_lluvia_luz(void){
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Lluvia: ");
    lcd.setCursor(8, 0);
    lcd.print(lluvia);

    lcd.setCursor(0, 1);
    lcd.print("Candelas: ");
    lcd.setCursor(10, 1);
    lcd.print(luz);
}