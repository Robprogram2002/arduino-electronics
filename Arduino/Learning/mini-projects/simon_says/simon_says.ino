#include <EEPROM.h> // Incluimos la librería nativa para la memoria permanente

// --- PINES DE LOS LEDS --- (Amarillo, Verde, Rojo, Azul)
const int ledPines[] = {2, 5, 3, 4}; 

// --- PINES DE LOS BOTONES --- (Deben coincidir en orden con los LEDs)
const int btnPines[] = {6, 9, 7, 8}; 

// --- PIN DEL BOTÓN START ---
const int btnStart = A0;

// --- VARIABLES DEL JUEGO ---
int secuencia[100];         // Arreglo para guardar hasta 100 colores de la secuencia
int nivelActual = 0;        // Nivel actual (cantidad de LEDs a mostrar)
int pasoJugador = 0;        // En qué parte de la secuencia va el jugador
int estadoJuego = 0;        // 0=Espera, 1=Muestra, 2=Jugando, 3=GameOver

int direccionAnimacion = 1; // Controla si la luz va hacia la derecha (1) o izquierda (-1)

// --- VARIABLES DE TIEMPO (Límite para responder) ---
unsigned long tiempoUltimaAccion = 0;
const unsigned long tiempoLimite = 3000; // 3 segundos para presionar un botón

const unsigned long tiempoEncendido = 400;
const unsigned long tiempoPausaLEDs = 250;
const unsigned long tiempoPausaLevel = 1000;

int highScore = 0;            // Variable para guardar el récord en el juego
const int scoreAddress = 0;   // El "casillero" de la EEPROM a utilizar

void setup() {
  Serial.begin(9600);
  
  // Configuramos los pines usando bucles 'for'
  for (int i = 0; i < 4; i++) {
    pinMode(ledPines[i], OUTPUT);
    pinMode(btnPines[i], INPUT);
  }
  pinMode(btnStart,INPUT);
  
  // Inicializamos la semilla aleatoria leyendo el ruido de un pin analógico desconectado
  randomSeed(analogRead(A0)); 

  // Leemos el casillero 0 de la memoria
  highScore = EEPROM.read(scoreAddress);

  // Control de seguridad: Si la placa es completamente nueva, 
  // los casilleros de EEPROM suelen leer 255. Si es así, lo forzamos a 0.
  if (highScore == 255) {
    highScore = 0;
  }

  Serial.print("Récord actual: Nivel ");
  Serial.println(highScore);
}

void loop() {
  // ==========================================
  // ESTADO 0: ESPERANDO PARA EMPEZAR
  // ==========================================
  if (estadoJuego == 0) {

    // 1. Ejecutar la animación visual sin bloquear el código
    if (millis() - tiempoUltimaAccion > 250) { // 150ms es la velocidad de la luz
      tiempoUltimaAccion = millis(); // Reiniciamos el cronómetro de la animación
      
      // Apagamos todos los LEDs primero
      for(int i = 0; i < 4; i++) {
        digitalWrite(ledPines[i], LOW);
      }
      
      // Encendemos solo el LED de la posición actual
      digitalWrite(ledPines[pasoJugador], HIGH);
      
      // Avanzamos o retrocedemos el LED encendido
      pasoJugador = pasoJugador + direccionAnimacion;
      
      // Efecto rebote: Si llegamos a los extremos (0 o 3), invertimos la dirección
      if (pasoJugador >= 3 || pasoJugador <= 0) {
        direccionAnimacion = -direccionAnimacion; 
      }
    }

    // 2. Escuchar el botón Start 
    // Como la animación de arriba no usa delay(), el Arduino pasa por aquí
    // miles de veces por segundo, garantizando una respuesta instantánea.

    // Si se presiona el botón Start (LOW por el Pull-Up)
    if (digitalRead(btnStart) == LOW) {
      delay(50); // Pequeño debounce
      while(digitalRead(btnStart) == LOW); // Esperamos a que suelte el botón
      
      nivelActual = 1;      // Empezamos en el nivel 1
      estadoJuego = 1;      // Pasamos a mostrar la secuencia
      pasoJugador = 0; // Reiniciamos esta variable porque la usamos en la animación

      // Apagamos cualquier LED encendido
      for(int i=0; i<4; i++) digitalWrite(ledPines[i], LOW);
      delay(500); 
    }
  }

  // ==========================================
  // ESTADO 1: MOSTRANDO LA SECUENCIA
  // ==========================================
  else if (estadoJuego == 1) {
    // Añadimos un nuevo color aleatorio (0, 1, 2, o 3) a la posición actual
    secuencia[nivelActual - 1] = random(0, 4);
    
    // Mostramos la secuencia completa guardada hasta el momento
    for (int i = 0; i < nivelActual; i++) {
      int colorActivo = secuencia[i];
      digitalWrite(ledPines[colorActivo], HIGH);
      delay(tiempoEncendido); // Tiempo que el LED permanece encendido
      digitalWrite(ledPines[colorActivo], LOW);
      delay(tiempoPausaLEDs); // Pausa entre cada luz de la secuencia
    }
    
    // Preparamos las variables para el turno del jugador
    pasoJugador = 0;
    tiempoUltimaAccion = millis(); // Reiniciamos el cronómetro de límite de tiempo
    estadoJuego = 2;               // Le pasamos el turno al jugador
  }

  // ==========================================
  // ESTADO 2: TURNO DEL JUGADOR
  // ==========================================
  else if (estadoJuego == 2) {
    bool botonPresionado = false;
    int botonSeleccionado = -1;

    // Escaneamos los 4 botones rápidamente
    for (int i = 0; i < 4; i++) {
      if (digitalRead(btnPines[i]) == LOW) {
        botonPresionado = true;
        botonSeleccionado = i;
        
        // Encendemos el LED correspondiente como feedback visual
        digitalWrite(ledPines[i], HIGH);
        
        // Antirrebote básico: Congelamos el código hasta que el jugador SUELTE el botón
        while(digitalRead(btnPines[i]) == LOW) { delay(10); } 
        digitalWrite(ledPines[i], LOW);
        
        break; // Salimos del escaneo si ya detectamos uno
      }
    }

    // Si detectamos que el jugador hizo un movimiento
    if (botonPresionado) {
      // Verificamos si presionó el botón correcto
      if (botonSeleccionado == secuencia[pasoJugador]) {
        pasoJugador++; // Acertó, avanza al siguiente paso de la secuencia actual
        tiempoUltimaAccion = millis(); // Le damos más tiempo para el siguiente botón
        
        // Si ya completó toda la secuencia actual, ¡ganó el nivel!
        if (pasoJugador == nivelActual) {
          nivelActual++; // Aumentamos la dificultad
          estadoJuego = 1; // Volvemos a mostrar la nueva secuencia
          delay(tiempoPausaLevel); // Pausa de celebración antes de la siguiente ronda
        }
      } 
      // Si se equivocó de botón
      else {
        estadoJuego = 3; 
      }
    }
    
    // Verificamos el intervalo de tiempo: Si el Arduino mira su reloj interno (millis()) y anota la hora, 
    // y calcula que la diferencia de tiempo es mayor al límite 
    else if (millis() - tiempoUltimaAccion > tiempoLimite) {
      estadoJuego = 3; // Se acabó el tiempo
    }
  }


  // ==========================================
  // ESTADO 3: GAME OVER
  // ==========================================
  
  else if (estadoJuego == 3) {

    // --- DE HIGH SCORE  ---

    // El puntaje final del jugador es el nivel anterior al que falló
    int puntajeFinal = nivelActual - 1;

    // Evaluamos si el puntaje final supera al récord guardado
    if (puntajeFinal > highScore) {
      highScore = puntajeFinal; 
      EEPROM.update(scoreAddress, highScore); // ¡GUARDADO PERMANENTE!
      
      Serial.print("¡NUEVO RÉCORD FINAL! Nivel ");
      Serial.println(highScore);
    } else {
      Serial.print("Buen intento. Tu puntaje fue: ");
      Serial.println(puntajeFinal);
    }
    // --------------------------------------------

    // Animación de error: Parpadean todos 3 veces
    for (int blinks = 0; blinks < 3; blinks++) {
      for(int i=0; i<4; i++) digitalWrite(ledPines[i], HIGH);
      delay(200);
      for(int i=0; i<4; i++) digitalWrite(ledPines[i], LOW);
      delay(200);
    }
    
    // Reiniciamos todo para empezar de nuevo
    estadoJuego = 0;
    pasoJugador = 0;
  }

}
