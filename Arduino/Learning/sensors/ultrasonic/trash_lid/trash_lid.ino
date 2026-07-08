#include <Servo.h>

// --- PINES DEL HARDWARE ---
const int trigPin = 7;
const int echoPin = 6;
const int ledRojo = 4;
const int ledVerde = 3;
const int servoPin = 9;

// --- OBJETOS ---
Servo barreraServo; // Creamos el objeto para controlar el motor

// --- VARIABLES DE MEDICIÓN ---
long duracion;
int distancia;
const int distanciaActivacion = 10; // Centímetros para que se abra la barrera

// --- MÁQUINA DE ESTADOS Y TIEMPO ---
int estadoBarrera = 0; // 0 = Cerrada, 1 = Abierta
unsigned long tiempoApertura = 0;
const int tiempoEspera = 3000; // 3 segundos de gracia antes de cerrar (en ms)

void setup() {
  Serial.begin(9600);
  
  // Configuración de pines
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledRojo, OUTPUT);
  pinMode(ledVerde, OUTPUT);

  // Inicialización del Servo
  barreraServo.attach(servoPin);
  barreraServo.write(0); // Aseguramos que inicie en posición cerrada (0 grados)

  // Estado visual inicial
  digitalWrite(ledRojo, HIGH);
  digitalWrite(ledVerde, LOW);

}

void loop() {
  // 1. DISPARAR EL SENSOR HC-SR04
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // 2. LEER EL ECO Y FILTRAR
  duracion = pulseIn(echoPin, HIGH);
  int distanciaLeida = duracion / 58;

  // Filtro de ruido: ignoramos lecturas fuera del rango físico (400 cm)
  if (distanciaLeida > 0 && distanciaLeida <= 400) {
    distancia = distanciaLeida;
  }

  Serial.println(distancia); 
  // 3. MÁQUINA DE ESTADOS (El Cerebro de la Barrera)
  
  if (estadoBarrera == 0) {
    // --- ESTADO CERRADO ---
    if (distancia <= distanciaActivacion) {
      // Un objeto entró en la zona de activación
      estadoBarrera = 1;
      tiempoApertura = millis(); // Anotamos el tiempo exacto en que se abrió
      
      barreraServo.write(90); // Levantamos la barrera 90 grados
      digitalWrite(ledRojo, LOW);
      digitalWrite(ledVerde, HIGH); // Luz verde de paso
    }
    
  } else if (estadoBarrera == 1) {
    // --- ESTADO ABIERTO ---
    unsigned long tiempoActual = millis();
    
    if (distancia <= distanciaActivacion) {
      // Si el objeto sigue ahí debajo, reseteamos el cronómetro de seguridad
      tiempoApertura = millis();
    }
    
    // Solo cerramos si el objeto ya se fue Y se acabó el tiempo de gracia
    if (distancia > distanciaActivacion && (tiempoActual - tiempoApertura >= tiempoEspera)) {
      estadoBarrera = 0;
      
      barreraServo.write(0); // Bajamos la barrera
      digitalWrite(ledRojo, HIGH); // Luz roja de alto
      digitalWrite(ledVerde, LOW);
    }
  }

  // Pausa de estabilidad para que los rebotes ultrasónicos se disipen
  delay(50);
}




























