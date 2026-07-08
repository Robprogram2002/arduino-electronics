const int LEDPIN = 2;
const int BUTTONPIN = 5;

// En lugar de medir la duración de una pulsación ahora contamos los eventos dentro de una ventana de tiempo

// Aquí hay un pequeño "truco" de experiencia de usuario (UX): no puedes encender el LED en el instante en que haces el primer clic.

// 1. Primer clic: Anotamos la hora y empezamos a esperar.

// 2. La Ventana: Le damos al usuario un tiempo límite corto (ej. 300 milisegundos) para hacer un segundo clic.

// 3. La Decisión: * Si ocurre un segundo clic antes de que se acabe el tiempo: ¡Es un doble clic!

//    Si se acaba el tiempo y no hubo un segundo clic: Era un clic simple.

// --- Variables para los clics ---
bool currentButtonState = HIGH;
bool previousButtonState = HIGH;

int clickCount = 0;                          // Cuántos clics llevamos
unsigned long lastClickTime = 0;             // Momento del último clic detectado
const unsigned long doubleClickTimeout = 300;// Ventana de tiempo máximo entre clics (en ms)
bool clickPending = false;                   // Bandera para saber si estamos esperando un

// Variables para el rebote (debounce)
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

// ledMode: 0 = Apagado | 1 = Encendido Fijo | 2 = Parpadeando
int ledMode = 0;

// Variables para el parpadeo con millis()
unsigned long previousBlinkTime = 0;
const int blinkInterval = 250;       // Velocidad del parpadeo (250 ms)
bool ledState = LOW;                 // Estado físico actual del LED al parpadear

void setup() {
  // Configuramos el botón con la resistencia interna PULLUP
  // Al no estar presionado leerá HIGH. Al presionarlo leerá LOW.
  pinMode(BUTTONPIN, INPUT_PULLUP);

  pinMode(LEDPIN, OUTPUT);
  digitalWrite(LEDPIN, ledState);

  Serial.begin(9600);
}

void loop() {
  // 1. LEER EL BOTÓN (Con filtro antirrebote o 'debounce')
  int reading = digitalRead(BUTTONPIN);
  
  // Si el estado cambió (por ruido o por presionar)
  if (reading != previousButtonState) {
    lastDebounceTime = millis();
  }

  // Si el estado se ha mantenido estable por más de 50ms
  if ((millis() - lastDebounceTime) > debounceDelay) {
    // Si el estado estable es diferente al que teníamos registrado
    if (reading != currentButtonState) {
      currentButtonState = reading;

      // ¡Se presionó el botón! (pasa de HIGH a LOW)
      if (currentButtonState == LOW) {
        lastClickTime = millis(); // Guardamos la hora de este clic
        clickCount++;             // Sumamos 1 al contador
        clickPending = true;      // Avisamos que estamos esperando a ver qué pasa
      }
    }
  }
  // Guardamos el estado para la siguiente vuelta
  previousButtonState = reading;


  // 2. EVALUAR LOS CLICS (La máquina de decisiones)
  if (clickPending) {
    // Escenario A: Ya pasó el tiempo límite y solo hubo 1 clic
    if ((millis() - lastClickTime) > doubleClickTimeout) {
      if (clickCount == 1) {
        Serial.println("Clic SIMPLE detectado");
        if (ledMode == 1) {
          ledMode = 0; // Si estaba fijo, lo apaga
        } else {
          ledMode = 1; // Si estaba apagado o parpadeando, lo enciende fijo
        }
      }
      // Reiniciamos el sistema para el próximo evento
      clickCount = 0;
      clickPending = false;
    } 
    // Escenario B: No ha pasado el tiempo límite, ¡pero ya logramos 2 clics!
    else if (clickCount == 2) {
      Serial.println("DOBLE CLIC detectado");

      if (ledMode == 2) {
        ledMode = 0; // si ya esta parpadeando apagalo
      } else {
        ledMode = 2; // Activa el modo parpadeo
      }
      
      // Reiniciamos el sistema para el próximo evento
      clickCount = 0;
      clickPending = false;
    }
  }


  // 3. EJECUTAR EL COMPORTAMIENTO DEL LED SEGÚN EL MODO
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
  }
}


// Antirrebote (Debounce) estructurado: Los botones físicos son resortes mecánicos. Al presionarlos, la corriente eléctrica 
// "rebota" y el Arduino es tan rápido que podría leer un solo clic físico como si fueran 5 o 6 clics en menos de un milisegundo.
// Agregamos lastDebounceTime para asegurarnos de que el Arduino solo cuente un clic cuando el botón esté mecánicamente estable.






