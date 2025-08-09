// AUTOR CHRISTIAN EDILZAR EMMANUEL VELASQUEZ PALACIOS 090 - 22 - 7443
//---------------------- CONFIGURACIÓN DE PINES ----------------------
const uint8_t b1Pin   = 2;   // Botón 1: alterna valor de b1
const uint8_t b2Pin   = 3;   // Botón 2: alterna valor de b2
const uint8_t opPin   = 4;   // Botón 3: cambia operación (AND <-> OR)
const uint8_t POT_PIN = A0;  // Entrada analógica para potenciómetro

// ---------------------- CONSTANTES DE TIEMPO Y FILTRO ----------------------
const unsigned long DEBOUNCE_MS = 35;       // Tiempo de anti-rebote para botones
const int POT_CHANGE_THRESHOLD = 4;         // Mínima variación para considerar que el potenciómetro cambió

// ---------------------- VARIABLES PARA ANTI-REBOTE ----------------------
int lastRaw1 = HIGH, lastRaw2 = HIGH, lastRawOp = HIGH; // Estado anterior leído de cada botón
unsigned long lastDeb1 = 0, lastDeb2 = 0, lastDebOp = 0; // Tiempo de última transición estable

// ---------------------- VARIABLES LÓGICAS ----------------------
bool b1 = 0;    // Estado lógico del botón 1 (0 o 1)
bool b2 = 0;    // Estado lógico del botón 2 (0 o 1)
bool b3 = 0;    // Resultado de la operación lógica seleccionada
bool op = 0;    // Operación: 0 = AND, 1 = OR

// ---------------------- VARIABLES DEL POTENCIÓMETRO ----------------------
int lastPotValue = -1; // Última lectura registrada (-1 = forzar impresión inicial)

// ======================================================================
// SETUP: Configuración inicial
// ======================================================================
void setup() {
  Serial.begin(9600);

  pinMode(b1Pin, INPUT_PULLUP); // Pull-up interno: sin presionar = HIGH
  pinMode(b2Pin, INPUT_PULLUP);
  pinMode(opPin, INPUT_PULLUP);
  pinMode(POT_PIN, INPUT);

  Serial.println("=== BOTONES + POT SOLO CUANDO CAMBIA ===");
  Serial.println("D2=b1 | D3=b2 | D4=op (AND<->OR) | A0=pot");

  actualizarResultadoYMostrar(); // Mostrar estado inicial
}

// ======================================================================
// LOOP: Lazo principal
// ======================================================================
void loop() {
  manejarToggle(b1Pin, lastRaw1, lastDeb1, b1); // Lectura de botón 1
  manejarToggle(b2Pin, lastRaw2, lastDeb2, b2); // Lectura de botón 2
  manejarOperacion();                           // Lectura de botón 3 (operación)

  leerYMostrarPotSiCambia();                    // Muestra pot solo si cambia

  delay(5); // Pequeña pausa para estabilidad
}

// ======================================================================
// FUNCIÓN: Lectura de botón tipo toggle con anti-rebote
// Cambia el estado lógico (0/1) cada vez que se detecta pulsación estable
// ======================================================================
void manejarToggle(uint8_t pin, int &lastRaw, unsigned long &lastDeb, bool &var) {
  int reading = digitalRead(pin);

  // Detecta cambio de estado físico
  if (reading != lastRaw) lastDeb = millis();

  // Estados estables independientes para cada botón
  static int stable1 = HIGH, stable2 = HIGH;
  int &stable = (pin == b1Pin) ? stable1 : stable2;

  // Si el estado se mantiene estable más que DEBOUNCE_MS, lo acepta
  if ((millis() - lastDeb) > DEBOUNCE_MS) {
    if (reading != stable) {
      stable = reading;
      if (stable == LOW) {   // LOW = botón presionado
        var = !var;          // Alterna valor lógico
        actualizarResultadoYMostrar();
      }
    }
  }

  lastRaw = reading;
}

// ======================================================================
// FUNCIÓN: Lectura del botón de operación (cambia entre AND y OR)
// ======================================================================
void manejarOperacion() {
  int reading = digitalRead(opPin);
  if (reading != lastRawOp) lastDebOp = millis();

  static int stableOp = HIGH;

  if ((millis() - lastDebOp) > DEBOUNCE_MS) {
    if (reading != stableOp) {
      stableOp = reading;
      if (stableOp == LOW) { // Botón presionado
        op = !op;            // Cambia tipo de operación
        actualizarResultadoYMostrar();
      }
    }
  }

  lastRawOp = reading;
}

// ======================================================================
// FUNCIÓN: Calcula b3 según operación y muestra resultados en Serial
// ======================================================================
void actualizarResultadoYMostrar() {
  bool res_and = (b1 && b2);
  bool res_or  = (b1 || b2);

  b3 = op ? res_or : res_and; // Resultado según operación seleccionada

  Serial.print("op="); Serial.println(op ? "OR" : "AND");
  Serial.print("AND: "); Serial.println(res_and);
  Serial.print(" OR: "); Serial.println(res_or);

  // Muestra la tripleta de valores lógicos
  Serial.print("b1 b2 b3: ");
  Serial.print(b1); Serial.print(' ');
  Serial.print(b2); Serial.print(' ');
  Serial.println(b3);

  Serial.println("-------------------");
}

// ======================================================================
// FUNCIÓN: Lee potenciómetro y lo muestra solo si cambia su valor
// Muestra en decimal y en binario (nativo de Arduino)
// ======================================================================
void leerYMostrarPotSiCambia() {
  int potValue = analogRead(POT_PIN); // Valor de 0 a 1023

  if (lastPotValue < 0 || abs(potValue - lastPotValue) >= POT_CHANGE_THRESHOLD) {
    lastPotValue = potValue;

    Serial.print("POT Decimal: ");
    Serial.print(potValue);

    Serial.print(" | POT Binario: ");
    Serial.println(potValue, BIN); // Conversión automática a binario

    Serial.println("-------------------");
  }
}

// ======================================================================
// FUNCIÓN OPCIONAL: Imprime número en binario de 10 bits (relleno con ceros)
// ======================================================================
void imprimirBinario10(uint16_t val) {
  for (int i = 9; i >= 0; i--) {
    Serial.print((val >> i) & 0x01);
  }
}
