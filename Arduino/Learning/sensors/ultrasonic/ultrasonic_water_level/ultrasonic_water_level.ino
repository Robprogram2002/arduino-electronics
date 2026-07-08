// --- PINES DEL SENSOR ---
const int trigPin = 3;
const int echoPin = 2;

// --- ARREGLO DE LEDs (Barra de Nivel) ---
// Pines: [LED 20%, LED 40%, LED 60%, LED 80%, LED 100%]
const int ledPines[] = {8, 9, 10, 11, 12};
const int numLeds = 5;

// --- VARIABLES DEL TANQUE (Ajusta estos valores) ---
// Supongamos que el tanque mide 100 cm desde el sensor hasta el fondo
const int alturaTanque = 100; 

// --- VARIABLES DE MEDICIÓN ---
long duracion;
int distancia;
int nivelAgua;
int porcentaje;

void setup() {
  Serial.begin(9600);
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  // Configuramos todos los pines del arreglo de LEDs como salidas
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

  // 2. LEER EL ECO Y FILTRAR RUIDO
  duracion = pulseIn(echoPin, HIGH);
  int distanciaLeida = duracion / 58;

  // Filtro de ruido: ignoramos lecturas fuera del rango físico (400 cm)
  if (distanciaLeida > 0 && distanciaLeida <= 400) {
    distancia = distanciaLeida;
  }

  Serial.println(distancia);

  // 3. MATEMÁTICAS DEL TANQUE
  nivelAgua = alturaTanque - distancia;
  
  // Seguridad: Evitamos números negativos si el tanque está vacío
  if (nivelAgua < 0) {
    nivelAgua = 0;
  }
  
  // Calculamos el porcentaje
  porcentaje = (nivelAgua * 100) / alturaTanque;
  
  // Seguridad: Evitamos que pase del 100% si el agua toca el sensor
  if (porcentaje > 100) {
    porcentaje = 100;
  }

  // 4. IMPRIMIR DATOS EN CONSOLA (Serial Monitor)
  Serial.print("Distancia al agua: ");
  Serial.print(distancia);
  Serial.print(" cm | Nivel real: ");
  Serial.print(nivelAgua);
  Serial.print(" cm | Lleno al: ");
  Serial.print(porcentaje);
  Serial.println("%");

  // 5. LÓGICA VISUAL (Barra de LEDs)
  int ledsEncendidos = 0;

  if (porcentaje >= 90) {
    ledsEncendidos = 5;
  } else if (porcentaje >= 80) {
    ledsEncendidos = 4;
  } else if (porcentaje >= 60) {
    ledsEncendidos = 3;
  } else if (porcentaje >= 40) {
    ledsEncendidos = 2;
  } else if (porcentaje >= 20) {
    ledsEncendidos = 1;
  } else {
    ledsEncendidos = 0; // Menos del 20%, todo apagado
  }

  // Ejecución de las luces con el bucle for
  for (int i = 0; i < numLeds; i++) {
    if (i < ledsEncendidos) {
      digitalWrite(ledPines[i], HIGH);
    } else {
      digitalWrite(ledPines[i], LOW);
    }
  }

  // Pausa de estabilidad para que los rebotes ultrasónicos del agua se disipen
  delay(200); 
}