const int LEDPIN = 9;
const int BUTTONPIN = 5;
const int POWERPIN = 3;

// El plan es crear una variable llamada globalBrightness con niveles predefinidos
// El segundo botón simplemente hará un ciclo entre estos niveles cada vez que se presione con un clic corto.

// --- Variables de Brillo Global ---
int brightLevels[] = {64, 128, 192, 255}; // Niveles de PWM (25%, 50%, 75%, 100%)
int currentBrightIndex = 3;               // Empezamos al 100% (índice 3)
int globalBrightness = brightLevels[currentBrightIndex];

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
const int blinkInterval = 250;       // Velocidad del parpadeo (250 ms)

// Variables para el fade con millis()
int brightness = 0; // Controla el nivel de brillo actual del LED.
int fadeAmount = 5; // Dicta cuántos puntos de brillo sumamos o restamos en cada paso temporal.
unsigned long previousFadeTime = 0; // control del cronómetro.
const int fadeInterval = 30;   // La velocidad de la "respiración".

bool ledState = LOW;


void setup() {
  // Configuramos el botón con la resistencia interna PULLUP
  pinMode(BUTTONPIN, INPUT_PULLUP);
  pinMode(POWERPIN, INPUT_PULLUP);

  pinMode(LEDPIN, OUTPUT);
  digitalWrite(LEDPIN, ledState);

  Serial.begin(9600);
}

void loop() {
  // ==========================================
  // 0. LECTURA DEL BOTÓN 2 (BRILLO)
  // ==========================================
  int readingBright = digitalRead(POWERPIN);
  
  // Antirrebote para que el Arduino solo cuente un clic mecánicamente estable
  if (readingBright != lastBrightButtonState) {
    if (readingBright == LOW && (millis() - lastBrightDebounce) > 50) {
      lastBrightDebounce = millis();
      
      // Cambiamos al siguiente nivel de brillo
      currentBrightIndex++;
      if (currentBrightIndex > 3) {
        currentBrightIndex = 0; // Volvemos al nivel más bajo
      }
      globalBrightness = brightLevels[currentBrightIndex];
      Serial.print("Nuevo nivel de brillo: ");
      Serial.println(globalBrightness);
    }
  }
  lastBrightButtonState = readingBright;



  // ==========================================
  // 1. LEER BOTON CON FILTRO ANTIRREBOTE (DEBOUNCE)
  // ==========================================
  int reading = digitalRead(BUTTONPIN);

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

          if (ledMode == 3) ledMode = 0;
          else ledMode = 3;

          clickCount = 0; // Reiniciamos los clics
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

      // Reiniciamos el sistema
      clickCount = 0;
      clickPending = false;
    } 
    // Si NO se ha acabado el tiempo, pero ya registramos 2 clics
    else if (clickCount == 2) {
      Serial.println("DOBLE Clic");
      
      if (ledMode == 2) ledMode = 0;
      else ledMode = 2;
      
      // Reiniciamos el sistema
      clickCount = 0;
      clickPending = false;
    }
  }

  // 4. Ejecutar ledMode (Apagado/Fijo, Parpadeo, o Respiración)
  if (ledMode == 0) {
    analogWrite(LEDPIN, 0); 
  } 
  else if (ledMode == 1) {
    analogWrite(LEDPIN, globalBrightness); 
  } 
  else if (ledMode == 2) {
    unsigned long currentMillis = millis();
    if (currentMillis - previousBlinkTime >= blinkInterval) {
      previousBlinkTime = currentMillis; 
      ledState = !ledState;
      if (ledState) analogWrite(LEDPIN, globalBrightness);
      else analogWrite(LEDPIN, 0);
    }
  }else if (ledMode == 3) {
    // Efecto Respiración / Fade ---
    unsigned long currentMillis = millis();
    
    // Verificamos si ya es momento de dar el siguiente "paso" de brillo
    if (currentMillis - previousFadeTime >= fadeInterval) {
      previousFadeTime = currentMillis; // Reiniciamos el cronómetro del fade
      
      // Actualizamos el brillo del LED
      analogWrite(LEDPIN, brightness);
      
      // Preparamos el nivel de brillo para el futuro sumando el "fadeAmount"
      brightness = brightness + fadeAmount;
      
      // Si el brillo llega a los límites (0 o 255), invertimos la dirección matemática.
      // Si 'fadeAmount' era 5, ahora es -5 (empieza a apagarse).
      // Si 'fadeAmount' era -5, ahora es 5 (empieza a encenderse).
      if (brightness <= 0 || brightness >= globalBrightness) {
        fadeAmount = -fadeAmount; 
      }
      
      // Corrección de seguridad: 
      // Si el usuario baja el brillo global mientras el fade estaba muy alto, 
      // forzamos a que baje inmediatamente para evitar parpadeos raros.
      if (brightness > globalBrightness+20) {
        brightness = 0;
        fadeAmount = abs(fadeAmount); 
      }
    }
  }
}




















