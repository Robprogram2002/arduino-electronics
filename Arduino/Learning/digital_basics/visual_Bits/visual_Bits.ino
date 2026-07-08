// --- Pines de los Botones ---
const int btnSuma = 10;
const int btnResta = 11;

// --- Pines de los LEDs (Del bit menos significativo al más significativo) ---
// bit 0 (valor 1), bit 1 (valor 2), bit 2 (valor 4), bit 3 (valor 8)
const int ledPines[] = {5, 4, 3, 2}; 

// --- Variables del Contador ---
int contador = 0; 

// --- Variables Antirrebote (Debounce) ---
bool estadoAnteriorSuma = HIGH;
bool currentSumState = HIGH;
bool estadoAnteriorResta = HIGH;
bool currentRestState = HIGH;

unsigned long ultimoTiempoReboteSuma = 0;
unsigned long ultimoTiempoReboteResta = 0;
const unsigned long tiempoRebote = 50;

void setup() {
  // Configuramos botones con resistencia interna Pull-Up
  pinMode(btnSuma, INPUT);
  pinMode(btnResta, INPUT);

  // Configuramos los 4 pines de los LEDs como salida 
  for (int i = 0; i < 4; i++) {
    pinMode(ledPines[i], OUTPUT);
  }
  
  Serial.begin(9600);
  actualizarLEDs(); // Mostramos el estado inicial (0000)
}

void loop() {
  // ==========================================
  // 1. LECTURA DEL BOTÓN DE SUMA
  // ==========================================
  bool lecturaSuma = digitalRead(btnSuma);
  
  if (lecturaSuma != estadoAnteriorSuma) {
    ultimoTiempoReboteSuma = millis();
  }
  
  if ((millis() - ultimoTiempoReboteSuma) > tiempoRebote) {
    if (lecturaSuma != currentSumState) {
      currentSumState = lecturaSuma;
      if (currentSumState == LOW) contador++;
      // Si pasamos de 15 (1111 en binario), damos la vuelta a 0 (0000)
      if (contador > 15) contador = 0; 
      
      Serial.print("Contador: ");
      Serial.println(contador);
      actualizarLEDs();
    }
  }
  estadoAnteriorSuma = lecturaSuma;

  // ==========================================
  // 2. LECTURA DEL BOTÓN DE RESTA
  // ==========================================
  bool lecturaResta = digitalRead(btnResta);
  
  if (lecturaResta != estadoAnteriorResta) {
    ultimoTiempoReboteResta = millis();
  }
  
  if ((millis() - ultimoTiempoReboteResta) > tiempoRebote) {
    if (lecturaResta != currentRestState) {
      currentRestState = lecturaResta;
      if (currentRestState == LOW) contador--;
      // Si bajamos de 0, damos la vuelta a 15 (1111)
      if (contador < 0) contador = 15;
      
      Serial.print("Contador: ");
      Serial.println(contador);
      actualizarLEDs();
    }
  }
  estadoAnteriorResta = lecturaResta;
}

// ==========================================
// 3. FUNCIÓN PARA TRADUCIR EL NÚMERO A LOS LEDs
// ==========================================
void actualizarLEDs() {
  // Recorremos los 4 LEDs (bits 0 a 3 correspondientes a nuestras posiciones)
  for (int i = 0; i < 4; i++) {
    // bitRead extrae el valor (0 o 1) de la posición 'i' en la variable 'contador'
    int estadoBit = bitRead(contador, i); 
    
    // Escribimos ese estado directamente en el LED correspondiente
    digitalWrite(ledPines[i], estadoBit); 
  }
}









