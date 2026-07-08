// Definición de pines
const int pinPotenciometro = A0; 
const int pinMotor = 9; // Pin que soporta PWM (tiene una tilde ~)

// Variables para almacenar las lecturas
int lecturaPotenciometro = 0;
int velocidadMotor = 0;

void setup() {
  // Configuramos el pin del motor como salida
  pinMode(pinMotor, OUTPUT);
  // Los pines analógicos no necesitan pinMode
  Serial.begin(9600);
}

void loop() {
  // 1. Leemos el valor del potenciómetro (0 a 1023)
  lecturaPotenciometro = analogRead(pinPotenciometro);

  // 2. Mapeamos la escala analógica a la escala PWM
  // map(valor, fromLow, fromHigh, toLow, toHigh)
  velocidadMotor = map(lecturaPotenciometro, 0, 1023, 0, 255);
  Serial.println(velocidadMotor);

  // 3. Enviamos la señal PWM al transistor
  analogWrite(pinMotor, velocidadMotor);

  // Una pequeña pausa para dar estabilidad a las lecturas
  delay(10);
}