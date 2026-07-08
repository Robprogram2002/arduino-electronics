// --- PINES DEL SENSOR ---
const int trigPin = 6;
const int echoPin = 7;

// --- PINES DE SALIDA ---
const int ledVerde = 8;
const int ledAmarillo = 9;
const int ledRojo = 10;
const int buzzerPin = 4;

// --- VARIABLES DE TIEMPO Y DISTANCIA ---
long duracion;
int distancia;

// --- VARIABLES PARA LA MÁQUINA DE ESTADOS (millis) ---
unsigned long tiempoAnterior = 0;
int intervaloBeep = 1000;
bool estadoAlarma = false; // Controla si la luz y el sonido están ON u OFF
int ledActivo = -1; // Guarda qué LED debe parpadear (-1 significa ninguno)


void setup() {
  Serial.begin(9600);
  
  // Configuración de pines
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  pinMode(ledVerde, OUTPUT);
  pinMode(ledAmarillo, OUTPUT);
  pinMode(ledRojo, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
}

void loop() {
  // 1. DISPARAR EL SENSOR
  // Aseguramos que el pulso esté limpio poniéndolo en LOW 2 microsegundos
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  // Enviamos un pulso de 10 microsegundos
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // 2. LEER EL ECO Y CALCULAR
  // pulseIn lee cuánto tiempo el pin Echo estuvo en HIGH
  duracion = pulseIn(echoPin, HIGH);
  
  // Aplicamos la fórmula matemática para obtener centímetros
  distancia = duracion / 58;

  // depuración
  Serial.print("Distancia: ");
  Serial.print(distancia);
  Serial.println(" cm");

// 3. LÓGICA DE TOMA DE DECISIONES (Qué LED y qué velocidad)
  if (distancia > 0 && distancia <= 20) {
    // Zona de Peligro
    ledActivo = ledRojo;
    intervaloBeep = 100;
    
  } else if (distancia > 20 && distancia <= 30) {
    // Zona de Precaución
    ledActivo = ledAmarillo;
    intervaloBeep = 400;
    
  } else if (distancia > 30 && distancia <= 50) {
    // Zona Segura
    ledActivo = ledVerde;
    intervaloBeep = 1000;
    
  } else {
    // Fuera de rango
    ledActivo = -1; 
    intervaloBeep = 0; 
  }

  // 4. MÁQUINA DE ESTADOS UNIFICADA (Luces y Sonido)
  if (intervaloBeep > 0) {
    unsigned long tiempoActual = millis();
    
    // Si ya pasó el tiempo del intervalo, cambiamos el estado
    if (tiempoActual - tiempoAnterior >= intervaloBeep) {
      tiempoAnterior = tiempoActual;
      estadoAlarma = !estadoAlarma; // Invertimos el estado (de true a false o viceversa)
      
      if (estadoAlarma == true) {
        // FASE ENCENDIDA: Suena el pitido y encendemos el LED correspondiente
        tone(buzzerPin, 1500);
        
        // Apagamos todos por seguridad y encendemos solo el que toca
        digitalWrite(ledVerde, LOW);
        digitalWrite(ledAmarillo, LOW);
        digitalWrite(ledRojo, LOW);
        digitalWrite(ledActivo, HIGH);
        
      } else {
        // FASE APAGADA: Silencio y luces apagadas (crea el efecto de parpadeo)
        noTone(buzzerPin);
        digitalWrite(ledVerde, LOW);
        digitalWrite(ledAmarillo, LOW);
        digitalWrite(ledRojo, LOW);
      }
    }
  } else {
    // Si el objetivo está lejos, forzamos todo a apagarse
    noTone(buzzerPin);
    digitalWrite(ledVerde, LOW);
    digitalWrite(ledAmarillo, LOW);
    digitalWrite(ledRojo, LOW);
    estadoAlarma = false;
  }
  
  // Una pequeña pausa para estabilidad del sensor ultrasónico (no afecta al buzzer)
  delay(50);
}