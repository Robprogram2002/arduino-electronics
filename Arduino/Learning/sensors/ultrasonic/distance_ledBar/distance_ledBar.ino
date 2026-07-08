// add a potentiometer to control de volume of the buzzer 


// --- PINES DEL SENSOR Y ZUMBADOR ---
const int trigPin = 7;
const int echoPin = 6;
const int buzzerPin = 4;

// --- ARREGLO DE LEDs ---
// Pines: [LED 100cm, LED 80cm, LED 60cm, LED 40cm, LED 20cm]
const int ledPines[] = {8, 9, 10, 11, 12};
const int numLeds = 5;

// --- VARIABLES DE TIEMPO Y DISTANCIA ---
long duracion;
int distancia;

void setup() {
  Serial.begin(9600);
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  
  // Configuramos todos los pines del arreglo como salidas
  for (int i = 0; i < numLeds; i++) {
    pinMode(ledPines[i], OUTPUT);
  }
}

void loop() {
  // 1. DISPARAR EL SENSOR HC-SR04
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // 2. LEER EL ECO Y CALCULAR
  duracion = pulseIn(echoPin, HIGH);
  int distanciaLeida = duracion / 58;

  Serial.println(distanciaLeida);

  // Filtro de ruido (ignoramos valores físicamente imposibles)
  if (distanciaLeida > 0 && distanciaLeida <= 400) {
    distancia = distanciaLeida;
  }

  // 3. LÓGICA DE BARRA DE DISTANCIA Y THEREMIN
  int ledsEncendidos = 0;
  int frecuencia = 0;

  // Evaluamos de más cerca a más lejos para asignar la cantidad de LEDs y la nota musical
  if (distancia > 0 && distancia <= 20) {
    ledsEncendidos = 5;
    frecuencia = 1047; // Nota Alta (C6)
    
  } else if (distancia > 20 && distancia <= 40) {
    ledsEncendidos = 4;
    frecuencia = 880;  // Nota Media Alta (A5)
    
  } else if (distancia > 40 && distancia <= 60) {
    ledsEncendidos = 3;
    frecuencia = 784;  // Nota Media (G5)
    
  } else if (distancia > 60 && distancia <= 80) {
    ledsEncendidos = 2;
    frecuencia = 659;  // Nota Media Baja (E5)
    
  } else if (distancia > 80 && distancia <= 100) {
    ledsEncendidos = 1;
    frecuencia = 523;  // Nota Baja (C5)
    
  } else {
    // Más de 100 cm: Todo apagado
    ledsEncendidos = 0;
    frecuencia = 0;    
  }

  // 4. EJECUCIÓN (LUCES Y SONIDO)
  // Bucle mágico para encender exactamente la cantidad de LEDs requerida
  for (int i = 0; i < numLeds; i++) {
    if (i < ledsEncendidos) {
      digitalWrite(ledPines[i], HIGH);
    } else {
      digitalWrite(ledPines[i], LOW);
    }
  }

  // Control del Zumbador
  if (frecuencia > 0) {
    tone(buzzerPin, frecuencia);
    delay(30);
    tone(buzzerPin, frecuencia);
  } else {
    noTone(buzzerPin);
  }

  // Pausa de estabilidad para el sensor
  delay(50);
}