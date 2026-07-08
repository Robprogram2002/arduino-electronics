// Definición de pines
const int pinMotor = 9; // Pin que soporta PWM (tiene una tilde ~)

// Definición de pines para los botones
const int btnPower = 2;
const int btnBaja = 3;
const int btnMedia = 4;
const int btnAlta = 5;

// Arreglo para los LEDs (Nivel 1, Nivel 2, Nivel 3)
const int pinesLeds[] = {6, 7, 8};

// Variables de estado
bool encendido = false;
int nivelActual = 1; // 1 = Baja, 2 = Media, 3 = Alta
const int velocidad_baja = 75;
const int velocidad_media = 150;
const int velocidad_alta = 235;

void setup() {
  // Configuramos el pin del motor como salida
  pinMode(pinMotor, OUTPUT);

  // Configuramos los botones con la resistencia interna
  pinMode(btnPower, INPUT_PULLUP);
  pinMode(btnBaja, INPUT_PULLUP);
  pinMode(btnMedia, INPUT_PULLUP);
  pinMode(btnAlta, INPUT_PULLUP);

  // Configuramos los LEDs usando un bucle for
  for (int i = 0; i < 3; i++) {
    pinMode(pinesLeds[i], OUTPUT);
  }

  // Los pines analógicos no necesitan pinMode
  Serial.begin(9600);
}

void loop() {

  if (digitalRead(btnPower) == LOW) {
    encendido = !encendido; // Invierte el estado (de apagado a encendido o viceversa)
    
    // Antirrebote simple
    while (digitalRead(btnPower) == LOW) { delay(10); }
  }

    // 2. Lectura de los botones de velocidad
  if (digitalRead(btnBaja) == LOW) {
    nivelActual = 1; // ~33% de potencia
    while (digitalRead(btnBaja) == LOW) { delay(10); }
  }

  if (digitalRead(btnMedia) == LOW) {
    nivelActual = 2; // ~66% de potencia
    while (digitalRead(btnMedia) == LOW) { delay(10); }
  }

  if (digitalRead(btnAlta) == LOW) {
    nivelActual = 3; // 100% de potencia
    while (digitalRead(btnAlta) == LOW) { delay(10); }
  }


  if (encendido == true) {
    // 3. Enviamos la señal PWM al transistor

    if (nivelActual == 1) {
      analogWrite(pinMotor, velocidad_baja);
    }
    if (nivelActual == 2) {
      analogWrite(pinMotor, velocidad_media);
    }
    if (nivelActual == 3) {
      analogWrite(pinMotor, velocidad_alta);
    }

    Serial.println(nivelActual);

    // Actualizamos los LEDs visuales según el nivel
    for (int i = 0; i < 3; i++) {
      if (i < nivelActual) {
        digitalWrite(pinesLeds[i], HIGH); // Enciende los necesarios
      } else {
        digitalWrite(pinesLeds[i], LOW);  // Apaga el resto
      }
    }

  } else {
    analogWrite(pinMotor, 0);

    for (int i = 0; i < 3; i++) {
      digitalWrite(pinesLeds[i], LOW);
    }
  }

  // Una pequeña pausa para dar estabilidad a las lecturas
  delay(10);
}