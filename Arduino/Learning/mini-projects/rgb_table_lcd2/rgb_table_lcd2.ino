#include <EEPROM.h>
#include <LiquidCrystal.h>

// --- Configuración Pantalla LCD (RS, EN, D4, D5, D6, D7) ---
LiquidCrystal lcd(7, 8, 10, 11, 12, 13);
unsigned long tiempoUltimoLCD = 0;
const int intervaloLCD = 200; // Actualizar pantalla cada 200ms

// --- Pines ---
const int pinBoton = 2;
const int pinBuzzer = 4;
// Usamos pines 5, 6 y 9 para evitar conflicto de Timer con el zumbador
const int pinRojo = 5;   
const int pinVerde = 6;
const int pinAzul = 9;   

// --- Variables del EEPROM y Estados ---
int ledMode = 0; // 0=Apagado, 1=Fijo, 2=Parpadeo, 3=Respiración
const int modeAddress = 0;

// --- Variables de los 4 Potenciómetros ---
int maxR = 0, maxG = 0, maxB = 0;
int globalBrightness = 0;

// --- Variables Botón y Antirrebote ---
bool estadoActualBoton = HIGH;
bool estadoAnteriorBoton = HIGH;
unsigned long ultimoTiempoRebote = 0;
const unsigned long tiempoRebote = 50;

// --- Variables de Tiempo de Clics ---
unsigned long tiempoPresionado = 0;               
unsigned long ultimoTiempoClic = 0;             
const unsigned long limitePulsacionLarga = 1000;   
const unsigned long ventanaDobleClic = 300; 
int contadorClics = 0;                          
bool clicPendiente = false;                   

// --- Variables Modo 2 (Parpadeo) y Modo 3 (Respiración) ---
unsigned long previousBlinkTime = 0;
bool ledState = LOW;

int fadeBrightness = 0;
int fadeAmount = 5;
unsigned long previousFadeTime = 0;

void setup() {
  pinMode(pinBoton, INPUT_PULLUP);
  pinMode(pinRojo, OUTPUT);
  pinMode(pinVerde, OUTPUT);
  pinMode(pinAzul, OUTPUT);
  pinMode(pinBuzzer, OUTPUT);

  // Inicializar LCD
  lcd.begin(16, 2);
  lcd.clear();
  
  // Leer memoria
  ledMode = EEPROM.read(modeAddress);
  if (ledMode > 3 || ledMode < 0) ledMode = 0;
}

void loop() {
  unsigned long currentMillis = millis();

  // ==========================================
  // 1. LECTURA DE LOS 4 POTENCIÓMETROS
  // ==========================================
  maxR = map(analogRead(A0), 0, 1023, 0, 255);
  maxG = map(analogRead(A1), 0, 1023, 0, 255);
  maxB = map(analogRead(A2), 0, 1023, 0, 255);
  globalBrightness = map(analogRead(A3), 0, 1023, 0, 255);

  // ==========================================
  // 2. ACTUALIZACIÓN NO BLOQUEANTE DEL LCD
  // ==========================================
  if (currentMillis - tiempoUltimoLCD >= intervaloLCD) {
    tiempoUltimoLCD = currentMillis;
    
    // Fila 0: Colores
    lcd.setCursor(0, 0);
    lcd.print("R:"); printPadded(maxR);
    lcd.print(" G:"); printPadded(maxG);
    lcd.print(" B:"); printPadded(maxB);
    
    // Fila 1: Brillo y Modo
    lcd.setCursor(0, 1);
    lcd.print("Bri:"); printPadded(globalBrightness);
    lcd.print(" Mod:"); lcd.print(ledMode);
  }

  // ==========================================
  // 3. LECTURA DE BOTÓN CON RESPUESTA AUDITIVA
  // ==========================================
  int lectura = digitalRead(pinBoton);
  if (lectura != estadoAnteriorBoton) ultimoTiempoRebote = currentMillis;

  if ((currentMillis - ultimoTiempoRebote) > tiempoRebote) {
    if (lectura != estadoActualBoton) {
      estadoActualBoton = lectura;

      // Al presionar físicamente el botón
      if (estadoActualBoton == LOW) {
        tiempoPresionado = currentMillis; 
        beepCorto(); 
      }
      // Al soltar el botón
      else {
        unsigned long duracionPresion = currentMillis - tiempoPresionado; 
        if (duracionPresion >= limitePulsacionLarga) {
          ledMode = 3; 
          EEPROM.update(modeAddress, ledMode); 
          tonoAscendente(); 
          contadorClics = 0; 
        } else {
          contadorClics++;
          ultimoTiempoClic = currentMillis;
          clicPendiente = true; 
        }
      }
    }
  }
  estadoAnteriorBoton = lectura;

  // --- EVALUACIÓN DE VENTANA DE TIEMPO ---
  if (clicPendiente) {
    if ((currentMillis - ultimoTiempoClic) > ventanaDobleClic) {
      if (contadorClics == 1) {
        if (ledMode == 1) ledMode = 0;
        else ledMode = 1;
        EEPROM.update(modeAddress, ledMode); 
      }
      contadorClics = 0;
      clicPendiente = false;
    } 
    else if (contadorClics == 2) {
      if (ledMode == 2) ledMode = 0;
      else ledMode = 2;
      EEPROM.update(modeAddress, ledMode);
      beepDoble(); 
      contadorClics = 0;
      clicPendiente = false;
    }
  }

  // ==========================================
  // 4. EJECUCIÓN DEL LED RGB
  // ==========================================
  if (ledMode == 0) {
    escribirColor(0, 0, 0); // Apagado
  } 
  else if (ledMode == 1) {
    // Fijo escalado al brillo global
    int r = ((long)maxR * globalBrightness) / 255;
    int g = ((long)maxG * globalBrightness) / 255;
    int b = ((long)maxB * globalBrightness) / 255;
    escribirColor(r, g, b);
  } 
  else if (ledMode == 2) {
    if (currentMillis - previousBlinkTime >= 250) {
      previousBlinkTime = currentMillis;
      ledState = !ledState;
      if (ledState) {
        int r = ((long)maxR * globalBrightness) / 255;
        int g = ((long)maxG * globalBrightness) / 255;
        int b = ((long)maxB * globalBrightness) / 255;
        escribirColor(r, g, b);
      } else {
        escribirColor(0, 0, 0);
      }
    }
  }
  else if (ledMode == 3) {
    if (currentMillis - previousFadeTime >= 30) {
      previousFadeTime = currentMillis;
      
      // Matemática del Fade
      int currentR = ((long)maxR * fadeBrightness) / 255;
      int currentG = ((long)maxG * fadeBrightness) / 255;
      int currentB = ((long)maxB * fadeBrightness) / 255;
      
      escribirColor(currentR, currentG, currentB);
      fadeBrightness += fadeAmount;
      
      // Rebote dinámico basado en el potenciómetro de brillo global
      if (fadeBrightness <= 0 || fadeBrightness >= globalBrightness) {
        fadeAmount = -fadeAmount; 
      }
      
      if (fadeBrightness > globalBrightness) {
        fadeBrightness = globalBrightness;
        fadeAmount = -abs(fadeAmount); 
      }
    }
  }
}

// --- FUNCIONES AUXILIARES ---

// Imprimir en LCD manteniendo siempre 3 dígitos (evita caracteres fantasma)
void printPadded(int val) {
  if (val < 100) lcd.print(" ");
  if (val < 10) lcd.print(" ");
  lcd.print(val);
}

// Escribir los 3 canales PWM limpios
void escribirColor(int r, int g, int b) {
  analogWrite(pinRojo, r);
  analogWrite(pinVerde, g);
  analogWrite(pinAzul, b);
}

// Funciones del Zumbador
void beepCorto() {
  tone(pinBuzzer, 1000, 50);
}

void beepDoble() {
  tone(pinBuzzer, 1500, 50);
  delay(75); 
  tone(pinBuzzer, 1500, 50);
}

void tonoAscendente() {
  for (int freq = 1000; freq <= 2000; freq += 100) {
    tone(pinBuzzer, freq, 20);
    delay(20);
  }
}