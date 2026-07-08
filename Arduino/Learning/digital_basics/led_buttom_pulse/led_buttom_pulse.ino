const int LEDPIN = 2;
const int BUTTONPIN = 5;

unsigned long initialPressedTime = 0;
unsigned long finalPressedTime = 0;
bool isButtonPressed = false;
bool prevButtonState = HIGH;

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

  // 1. LEER EL BOTÓN y ESTABLECER EL MODO DEL LED

  bool currentButtonState = digitalRead(BUTTONPIN);

  // Detectar el momento exacto en que se PRESIONA el botón (pasa de HIGH a LOW)
  if (currentButtonState == LOW && prevButtonState == HIGH) {
    isButtonPressed = true;
    initialPressedTime = millis();
    delay(50); // Pequeña pausa para evitar el "rebote" (debounce) mecánico del botón
  } 

  // Detectar el momento exacto en que se SUELTA el botón (pasa de LOW a HIGH)
  if (currentButtonState == HIGH && prevButtonState == LOW && isButtonPressed) {
    finalPressedTime = millis();
    isButtonPressed = false;

    unsigned long pressDuration = finalPressedTime - initialPressedTime;

    if (pressDuration < 1000) {
      // --- Pulsación Corta (< 1 seg) ---
      Serial.println("Pulsacion CORTA detectada");
      if (ledMode == 1) {
        ledMode = 0; // Si estaba encendido fijo, lo apaga
      } else {
        ledMode = 1; // Si estaba apagado o parpadeando, lo enciende fijo
      }
    } else {
      // --- Pulsación Larga (> 1 seg) ---
      Serial.println("Pulsacion LARGA detectada");
      ledMode = 2; // Activa el modo parpadeo
    }

    delay(50); // Pequeño debounce al soltar
  }

  // Guardamos el estado actual para la siguiente vuelta del loop
  prevButtonState = currentButtonState;


  // 2. EJECUTAR EL COMPORTAMIENTO DEL LED SEGÚN EL MODO
  if (ledMode == 0) {
    digitalWrite(LEDPIN, LOW); // Modo apagado
  } 
  else if (ledMode == 1) {
    digitalWrite(LEDPIN, HIGH); // Modo encendido fijo
  } else if (ledMode == 2) {
    // Modo Parpadeo: usamos millis() de nuevo para no bloquear el código con delay()
    unsigned long currentMillis = millis();
    if (currentMillis - previousBlinkTime >= blinkInterval) {
      previousBlinkTime = currentMillis; // Reiniciamos el cronómetro del parpadeo
      ledState = !ledState;              // Invertimos el estado (si estaba HIGH pasa a LOW y viceversa)
      digitalWrite(LEDPIN, ledState);
    }
  }


}



// Variables unsigned long: Siempre que uses millis(), las variables que guarden ese tiempo deben ser de este tipo, 
// ya que el número crece muy rápido 

// Máquina de estados (ledMode): En lugar de decirle al Arduino exactamente qué hacer con el LED dentro de la lógica del 
// botón, simplemente cambiamos el "modo" (0, 1 o 2). Luego, al final del código, el Arduino lee en qué modo está 
// y actúa en consecuencia.












