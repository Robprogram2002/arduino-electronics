#include <Servo.h>

// --- PINES DEL HARDWARE ---
const int trigPin = 3;
const int echoPin = 2;
const int servoPin = 6;

// --- OBJETOS ---
Servo radarServo;

void setup() {
  Serial.begin(9600);
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  radarServo.attach(servoPin);
}

void loop() {
  // Barrido de ida: de 0 a 180 grados
  for (int angulo = 0; angulo <= 180; angulo++) {
    radarServo.write(angulo);
    delay(30); // Pequeña pausa para que el servo alcance la posición
    
    int distancia = medirDistancia();
    
    // Enviamos el "paquete" de datos estructurado: Angulo,Distancia.
    Serial.print(angulo);
    Serial.print(",");
    Serial.print(distancia);
    Serial.println("."); 
  }

  // Barrido de regreso: de 180 a 0 grados
  for (int angulo = 180; angulo >= 0; angulo--) {
    radarServo.write(angulo);
    delay(30);
    
    int distancia = medirDistancia();
    
    Serial.print(angulo);
    Serial.print(",");
    Serial.print(distancia);
    Serial.println(".");
  }
}

// --- FUNCIÓN PARA LEER EL SENSOR ---
int medirDistancia() {
  // Disparamos el pulso limpio
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Leemos el tiempo del eco
  long duracion = pulseIn(echoPin, HIGH);
  
  // Calculamos la distancia en cm
  int distanciaCalculada = duracion / 58;
  
  // Filtro de ruido básico para evitar picos irreales
  if (distanciaCalculada > 400 || distanciaCalculada <= 0) {
    distanciaCalculada = 400; // Si está fuera de rango, forzamos el límite
  }
  
  return distanciaCalculada;
}