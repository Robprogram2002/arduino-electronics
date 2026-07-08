// Pines de los botones (Entradas)
const int btnAdelante = 2;
const int btnAtras = 3;

// Pines de control del Puente H (Salidas)
const int controlAdelante = 8; // Activa la Diagonal 1
const int controlAtras = 9;    // Activa la Diagonal 2

void setup() {
  // Configuramos botones con resistencia interna
  pinMode(btnAdelante, INPUT_PULLUP);
  pinMode(btnAtras, INPUT_PULLUP);

  // Configuramos los pines del Puente H
  pinMode(controlAdelante, OUTPUT);
  pinMode(controlAtras, OUTPUT);
  
  // Por seguridad, iniciamos con ambos apagados
  digitalWrite(controlAdelante, LOW);
  digitalWrite(controlAtras, LOW);
}

void loop() {
  // Leemos el estado de los botones (LOW significa presionado por el PULLUP)
  bool estadoBtnA = (digitalRead(btnAdelante) == LOW);
  bool estadoBtnB = (digitalRead(btnAtras) == LOW);

  // Lógica condicional de dirección
  if (estadoBtnA && !estadoBtnB) {
    // Solo el Botón A está presionado: Girar Adelante
    digitalWrite(controlAtras, LOW);      // APAGAR SIEMPRE EL OPUESTO PRIMERO
    digitalWrite(controlAdelante, HIGH);  // Encender diagonal de adelante
    
  } else if (estadoBtnB && !estadoBtnA) {
    // Solo el Botón B está presionado: Girar Atrás
    digitalWrite(controlAdelante, LOW);   // APAGAR SIEMPRE EL OPUESTO PRIMERO
    digitalWrite(controlAtras, HIGH);     // Encender diagonal de atrás
    
  } else {
    // Si no se presiona ninguno, o si se presionan AMBOS por error: Frenar
    digitalWrite(controlAdelante, LOW);
    digitalWrite(controlAtras, LOW);
  }
}