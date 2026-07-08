#include <EEPROM.h> // Incluimos la librería nativa para la memoria permanente
#include <LiquidCrystal.h>


// --- Configuración Pantalla LCD (RS, EN, D4, D5, D6, D7) ---
LiquidCrystal lcd(7, 8, 10, 11, 12, 13);

unsigned long tiempoUltimoLCD = 0;
const int intervaloLCD = 200; // Actualizar pantalla cada 200ms

const int modeAddress = 0; // El "casillero" 0 de la EEPROM donde guardaremos el modo


// --- Pines ---
const int ButtonPin = 2;
const int BuzzerPin = 4;

// Usamos pines 5, 6 y 9 para evitar conflicto de Timer con el zumbador
const int RedPin = 5;
const int GreenPin = 6;
const int BluePin = 9;

const int RedPot = A0;
const int BluePot = A1;
const int GreenPot = A2;
const int PotPin = A3;


// Global settings table

// Buton : Change between the 4 led modes (Off, On, Blink, Fade in-out)
// Pot : Change the global brightness of the led
// RGB pots: Change the rgb color
// Buzzer: Sounds for the button actions

// --- Variables de los 4 Potenciómetros ---
int redPWM = 0;  
int bluePWM = 0; 
int greenPWM = 0; 

int globalBrightness = 0;

// --- Variables de Tiempo ---
unsigned long timePressed = 0;
unsigned long lastClickTime = 0;
const unsigned long longPressLimit = 1000;
const unsigned long doubleClickWindow = 300;

// --- Variables para los clics ---
bool currentButtonState = HIGH;
bool previousButtonState = HIGH;
bool lastBrightButtonState = HIGH;

int clickCount = 0;
bool clickPending = false;

// Variables para el rebote (debounce)
unsigned long lastDebounceTime = 0;
unsigned long lastBrightDebounce = 0;
const unsigned long debounceDelay = 50;

// ledMode: 0 = Apagado | 1 = Encendido Fijo | 2 = Parpadeando | Fade in-out
int ledMode = 0;

// Variables para el parpadeo con millis()
unsigned long previousBlinkTime = 0;
const int blinkInterval = 250;  // Velocidad del parpadeo (250 ms)

// Variables para el fade con millis()
int redBrightness = 0;                  
int blueBrightness = 0;                  
int greenBrightness = 0;          
int fadeBrightness = 0;        

int fadeAmount = 5;                  // Dicta cuántos puntos de brillo sumamos o restamos en cada paso temporal.
unsigned long previousFadeTime = 0;  // control del cronómetro.
const int fadeInterval = 30;         // La velocidad de la "respiración".

bool ledState = LOW;


void setup() {
  // Configuramos el botón con la resistencia interna PULLUP
  pinMode(ButtonPin, INPUT_PULLUP);

  pinMode(RedPin, OUTPUT);
  pinMode(BluePin, OUTPUT);
  pinMode(GreenPin, OUTPUT);
  pinMode(BuzzerPin, OUTPUT);

  analogWrite(RedPin, ledState);
  analogWrite(BluePin, ledState);
  analogWrite(GreenPin, ledState);

  // Leemos el casillero 0 de la memoria
  ledMode = EEPROM.read(modeAddress);

  // Control de seguridad: Si la placa es nueva, los casilleros de la EEPROM vienen con el valor 255 por defecto. 
  // Si leemos un valor inválido, lo forzamos a 0 (Apagado).
  if (ledMode > 3 || ledMode < 0) {
    ledMode = 0;
  }

  lcd.begin(16, 2);
  lcd.clear();

  Serial.begin(9600);
}


// Solo debes escribir datos en la memoria de la placa  en el momento exacto en que ocurre el cambio de modo
// agregamos el comando de guardado en la memoria justo después de asignar el nuevo modo del LED

void loop() {
  unsigned long currentMillis = millis();

  // map it to the range of the analog out:
  globalBrightness = map(analogRead(PotPin), 0, 1023, 0, 255);

  redPWM = map(analogRead(RedPot), 0, 1023, 0, globalBrightness);
  bluePWM = map(analogRead(BluePot), 0, 1023, 0, globalBrightness);
  greenPWM = map(analogRead(GreenPot), 0, 1023, 0, globalBrightness);

  // ==========================================
  // 0. ACTUALIZACIÓN NO BLOQUEANTE DEL LCD
  // ==========================================
  if (currentMillis - tiempoUltimoLCD >= intervaloLCD) {
    tiempoUltimoLCD = currentMillis;
    
    // Fila 0: Colores
    lcd.setCursor(0, 0);
    lcd.print("R:"); printPadded(redPWM);
    lcd.print(" G:"); printPadded(bluePWM);
    lcd.print(" B:"); printPadded(greenPWM);
    
    // Fila 1: Brillo y Modo
    lcd.setCursor(0, 1);
    lcd.print("Bri:"); printPadded(globalBrightness);
    lcd.print(" Mod:"); lcd.print(ledMode);
  }

  // ==========================================
  // 1. LEER BOTON CON FILTRO ANTIRREBOTE (DEBOUNCE)
  // ==========================================
  int reading = digitalRead(ButtonPin);

  if (reading != previousButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != currentButtonState) {
      currentButtonState = reading;


      // ==========================================
      // 2. DETECTAR PRESIONADO (HIGH a LOW)
      // ==========================================
      if (currentButtonState == LOW) {
        // Serial.println("Button pressed !!");
        timePressed = millis();
        beepCorto();
      }

      // ==========================================
      // 3. DETECTAR SOLTADO (LOW a HIGH) Y MEDIR
      // ==========================================
      if (currentButtonState == HIGH) {
        // Serial.println("Button released !!");

        unsigned long pressDuration = millis() - timePressed;
        if (pressDuration >= longPressLimit) {
          // --- MODO 3: PULSACIÓN LARGA ---
          Serial.println("Long click");

          if (ledMode == 3) {
            ledMode = 0;
            tonoDescendente();
          } else {
            ledMode = 3;
            tonoAscendente();
          }

          EEPROM.update(modeAddress, ledMode); // Guardamos el estado en la memoria

          clickCount = 0;  // Reiniciamos los clics
          clickPending = false;
        } else {
          // --- Pulso CORTO: Empezamos a esperar ---
          clickCount++;
          lastClickTime = millis();
          clickPending = true;
        }
      }
    }
  }

  // Guardamos el estado para la siguiente vuelta
  previousButtonState = reading;

  // 3. Evaluar la Ventana de Tiempo (solo para clics cortos)
  if (clickPending) {
    // Se acabó el tiempo
    if ((millis() - lastClickTime) > doubleClickWindow) {

      if (clickCount == 1) {
        // --- MODO 0/1: CLIC SIMPLE ---
        Serial.println("Short click");

        if (ledMode == 0) ledMode = 1;
        else ledMode = 0;
      }
      EEPROM.update(modeAddress, ledMode); 

      // Reiniciamos el sistema
      clickCount = 0;
      clickPending = false;
    }
    // Si NO se ha acabado el tiempo, pero ya registramos 2 clics
    else if (clickCount == 2) {
      Serial.println("DOBLE Clic");

      if (ledMode == 2) ledMode = 0;
      else ledMode = 2;

      beepCorto(); // ¡Confirmación sonora del doble clic!
      EEPROM.update(modeAddress, ledMode); 

      // Reiniciamos el sistema
      clickCount = 0;
      clickPending = false;
    }
  }

  // 4. Ejecutar ledMode (Apagado/Fijo, Parpadeo, o Respiración)
  if (ledMode == 0) {
    escribirColor(0, 0, 0); // Apagado
  } else if (ledMode == 1) {
    analogWrite(RedPin, redPWM);
    analogWrite(BluePin, bluePWM);
    analogWrite(GreenPin, greenPWM);
  } else if (ledMode == 2) {
    unsigned long currentMillis = millis();
    if (currentMillis - previousBlinkTime >= blinkInterval) {
      previousBlinkTime = currentMillis;
      ledState = !ledState;
      if (ledState) {
        analogWrite(RedPin, redPWM);
        analogWrite(BluePin, bluePWM);
        analogWrite(GreenPin, greenPWM);
      } else {
        analogWrite(RedPin, 0);
        analogWrite(BluePin, 0);
        analogWrite(GreenPin, 0);
      }
    }
  } else if (ledMode == 3) {
    // Efecto Respiración / Fade ---
    unsigned long currentMillis = millis();

    // Verificamos si ya es momento de dar el siguiente "paso" de brillo
    if (currentMillis - previousFadeTime >= fadeInterval) {
      previousFadeTime = currentMillis;  // Reiniciamos el cronómetro del fade

      // Actualizamos el brillo del LED

      // Calculamos la proporción matemática para cada canal
      // Usamos 'long' en la multiplicación temporal para evitar desbordes antes de dividir
      int currentR = ((long)redPWM * fadeBrightness) / globalBrightness;
      int currentG = ((long)bluePWM * fadeBrightness) / globalBrightness;
      int currentB = ((long)greenPWM * fadeBrightness) / globalBrightness;

      analogWrite(RedPin, currentR);
      analogWrite(BluePin, currentB);
      analogWrite(GreenPin, currentG);

      // Avanzamos el nivel de brillo general
      fadeBrightness += fadeAmount;

      // Rebotamos si llegamos a los límites absolutos de brillo (0 o 255)
      if (fadeBrightness <= 0 || fadeBrightness >= globalBrightness) {
        fadeAmount = -fadeAmount;
      }

      // Corrección de seguridad:
      // Si el usuario baja el brillo global mientras el fade estaba muy alto,
      // forzamos a que baje inmediatamente para evitar parpadeos raros.
      if (fadeBrightness > globalBrightness + 2*fadeAmount) {
        fadeBrightness = 0;
        fadeAmount = abs(fadeAmount);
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
  analogWrite(RedPin, r);
  analogWrite(GreenPin, g);
  analogWrite(BluePin, b);
}


void beepCorto() {
  // Tono de 1000 Hz durante 50 milisegundos
  tone(BuzzerPin, 1000, 80);
}

void beepDoble() {
  // Dos tonos agudos y rápidos
  tone(BuzzerPin, 1500, 50);
  delay(75); // Pequeña pausa para separar los tonos
  tone(BuzzerPin, 1500, 50);
}

void tonoAscendente() {
  // Un bucle que sube la frecuencia gradualmente para crear el efecto ascendente
  for (int freq = 1000; freq <= 2000; freq += 100) {
    tone(BuzzerPin, freq, 20);
    delay(20);
  }
}

void tonoDescendente() {
  for (int freq = 2000; freq >= 1000; freq -= 100) {
    tone(BuzzerPin, freq, 20);
    delay(20);
  }
}
