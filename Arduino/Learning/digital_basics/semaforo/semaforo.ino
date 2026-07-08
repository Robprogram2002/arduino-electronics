// --- PINES ---
const int pinRojo = 10;
const int pinAmarillo = 9;
const int pinVerde = 8;
const int btnPeaton = 2;
const int pinBuzzer = 4;

// --- VARIABLES DE TIEMPO (Cronómetros) ---
unsigned long tiempoUltimoCambio = 0;
unsigned long cronometroPeatonal = 0;

// --- DURACIÓN DE CADA FASE (en milisegundos) ---
const unsigned long tiempoVerde = 10000;   // 10 segundos mínimo en verde
const unsigned long tiempoAmarillo = 3000; // 3 segundos de transición
const unsigned long tiempoRojo = 8000;     // 8 segundos de rojo normal
const unsigned long tiempoCruce = 30000;   // 30 segundos de cruce peatonal

// --- VARIABLES DE ESTADO ---
int estadoSemaforo = 0; // 0=Verde, 1=Amarillo, 2=Rojo Normal, 3=Rojo Peatonal
bool peticionCruce = false;
int segundosRestantes = 0;

void setup() {
  pinMode(pinRojo, OUTPUT);
  pinMode(pinAmarillo, OUTPUT);
  pinMode(pinVerde, OUTPUT);
  pinMode(btnPeaton, INPUT_PULLUP);
  pinMode(pinBuzzer, OUTPUT);
  
  Serial.begin(9600);
  
  // Condición Inicial: Semáforo en Verde
  digitalWrite(pinVerde, HIGH);
  tiempoUltimoCambio = millis();
}

void loop() {
  unsigned long tiempoActual = millis();

  // ==========================================
  // 1. ESCUCHAR EL BOTÓN PEATONAL (Siempre activo)
  // ==========================================
  if (digitalRead(btnPeaton) == LOW) {
    delay(50); // Pequeño debounce mecánico
    if (digitalRead(btnPeaton) == LOW) {
      
      // Solo aceptamos la petición si estamos en Verde o Rojo Normal
      if (estadoSemaforo == 0 || estadoSemaforo == 2) {
        if (!peticionCruce) {
          peticionCruce = true;
          Serial.println("¡Cruce peatonal SOLICITADO! Espere su turno.");
        }
      }
      while(digitalRead(btnPeaton) == LOW); // Esperamos a que suelte el botón
    }
  }

  // ==========================================
  // 2. MÁQUINA DE ESTADOS DEL SEMÁFORO
  // ==========================================
  
  // --- ESTADO 0: VERDE ---
  if (estadoSemaforo == 0) {
    // Cambiamos a amarillo si: 
    // A) Ya se cumplió el tiempo verde normal.
    // B) Hay un peatón esperando Y ya pasaron al menos 3 segundos de verde.
    if ((tiempoActual - tiempoUltimoCambio >= tiempoVerde) || 
        (peticionCruce && (tiempoActual - tiempoUltimoCambio >= 3000))) {
      
      digitalWrite(pinVerde, LOW);
      digitalWrite(pinAmarillo, HIGH);
      estadoSemaforo = 1;
      tiempoUltimoCambio = tiempoActual;
    }
  } 
  
  // --- ESTADO 1: AMARILLO ---
  else if (estadoSemaforo == 1) {
    if (tiempoActual - tiempoUltimoCambio >= tiempoAmarillo) {
      digitalWrite(pinAmarillo, LOW);
      digitalWrite(pinRojo, HIGH);
      
      // Decidimos a qué tipo de Rojo pasamos
      if (peticionCruce) {
        estadoSemaforo = 3; // Cruce Peatonal
        segundosRestantes = 30;
        cronometroPeatonal = tiempoActual;
        Serial.println("¡Cruce peatonal INICIADO! Tienes 30 segundos.");
      } else {
        estadoSemaforo = 2; // Rojo Normal de autos
      }
      tiempoUltimoCambio = tiempoActual;
    }
  } 
  
  // --- ESTADO 2: ROJO NORMAL (Autos) ---
  else if (estadoSemaforo == 2) {
    // Si en medio del rojo normal un peatón presiona el botón, 
    // interrumpimos y saltamos directamente al cruce peatonal.
    if (peticionCruce) {
      estadoSemaforo = 3;
      segundosRestantes = 30;
      cronometroPeatonal = tiempoActual;
      Serial.println("¡Cruce peatonal INICIADO! Tienes 30 segundos.");
    }
    // Si no hay peatones, esperamos el tiempo rojo normal y volvemos a verde
    else if (tiempoActual - tiempoUltimoCambio >= tiempoRojo) {
      digitalWrite(pinRojo, LOW);
      digitalWrite(pinVerde, HIGH);
      estadoSemaforo = 0;
      tiempoUltimoCambio = tiempoActual;
    }
  }
  
  // --- ESTADO 3: CRUCE PEATONAL ---
  else if (estadoSemaforo == 3) {
    // Aquí usamos un segundo cronómetro para ejecutar acciones cada 1 segundo (1000 ms)
    if (tiempoActual - cronometroPeatonal >= 1000) {
      cronometroPeatonal = tiempoActual;
      segundosRestantes--;
      
      // Imprimir el tiempo en el monitor serie
      Serial.print("Tiempo restante: ");
      Serial.print(segundosRestantes);
      Serial.println(" s");

      // ==========================================
      // LÓGICA AUDITIVA DINÁMICA
      // ==========================================
      if (segundosRestantes > 5) {
        // Tiempo holgado: Un "beep" grave y espaciado (1000 Hz)
        tone(pinBuzzer, 1000, 100); 
      } 
      else if (segundosRestantes <= 5 && segundosRestantes > 0) {
        // ¡Últimos 5 segundos! Doble "beep" rápido y más agudo (1500 Hz)
        tone(pinBuzzer, 1500, 100);
        delay(120); // Pequeña pausa para separar los tonos
        tone(pinBuzzer, 1500, 100);
      }
      // ==========================================

      // Si se acaba el tiempo, reseteamos el sistema
      if (segundosRestantes <= 0) {
        peticionCruce = false;
        digitalWrite(pinRojo, LOW);
        digitalWrite(pinVerde, HIGH);
        estadoSemaforo = 0;
        tiempoUltimoCambio = tiempoActual;
        Serial.println("Cruce finalizado. Semáforo en Verde.");
      }
    }
  }
}