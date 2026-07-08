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

bool ledState = LOW;

void setup() {
  // Configuramos el botón con la resistencia interna PULLUP
  pinMode(BUTTONPIN, INPUT);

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

  // Si el estado se ha mantenido estable por más de debounceDelay
  if ((millis() - lastDebounceTime) > debounceDelay) {
    // Si el estado estable es diferente al que teníamos registrado
    if (reading != currentButtonState) {
      currentButtonState = reading;

      // ¡Se presionó el botón!

      if (currentButtonState == LOW) {
        Serial.println("Button pressed !!");
      }

      if (currentButtonState == HIGH) {
        Serial.println("Button released !!");
      }
    }
  }

  // Guardamos el estado para la siguiente vuelta
  previousButtonState = reading;


}



