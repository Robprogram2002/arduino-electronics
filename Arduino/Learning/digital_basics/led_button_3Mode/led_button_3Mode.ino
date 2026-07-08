const int LEDPIN = 9;
const int BUTTONPIN = 5;

// Al presionar: El Arduino mira su reloj interno (millis()) y anota la hora.

// Al soltar: Calcula la diferencia de tiempo.

//    Si la diferencia es mayor a 1 segundo (1000 ms), es directamente una Pulsación Larga.

//    Si es menor a 1 segundo, sumamos un clic y abrimos una ventana de tiempo de 300 ms para ver si el usuario vuelve a presionar.

// La Ventana de Decisión:

//    Si hay un segundo clic antes de los 300 ms, es un Doble Clic.

//    Si pasan los 300 ms y no hubo otro clic, se confirma el Clic Simple

// --- Variables de Tiempo ---
unsigned long timePressed = 0;
unsigned long lastClickTime = 0;
const unsigned long longPressLimit = 1000;
const unsigned long doubleClickWindow = 300;

// --- Variables para los clics ---
bool currentButtonState = HIGH;
bool previousButtonState = HIGH;

int clickCount = 0;   
bool clickPending = false;  

// Variables para el rebote (debounce)
unsigned long lastDebounceTime = 0;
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

  pinMode(LEDPIN, OUTPUT);
  digitalWrite(LEDPIN, ledState);

  Serial.begin(9600);
}

void loop() {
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
    digitalWrite(LEDPIN, LOW); 
  } 
  else if (ledMode == 1) {
    digitalWrite(LEDPIN, HIGH); 
  } 
  else if (ledMode == 2) {
    unsigned long currentMillis = millis();
    if (currentMillis - previousBlinkTime >= blinkInterval) {
      previousBlinkTime = currentMillis; 
      ledState = !ledState;              
      digitalWrite(LEDPIN, ledState);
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
      if (brightness <= 0 || brightness >= 255) {
        fadeAmount = -fadeAmount; 
      }
    }
  }
}























