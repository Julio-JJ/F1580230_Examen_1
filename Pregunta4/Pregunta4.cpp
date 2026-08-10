// ==========================================================
// PREGUNTA 4 - Control de LED RGB con pulsadores y potenciometro
// Plataforma: ESP32 (Arduino)
// ==========================================================

// ----- Definicion de pines segun las conexiones del enunciado -----
#define SW1   18   // Boton 1 -> GPIO18
#define SW2   17   // Boton 2 -> GPIO17
#define POT   34   // Potenciometro -> GPIO34 (entrada analogica)

#define LED_B 25   // LED RGB - Azul  -> GPIO25
#define LED_G 26   // LED RGB - Verde -> GPIO26
#define LED_R 27   // LED RGB - Rojo  -> GPIO27

// ----- Configuracion inicial -----
void setup() {
  Serial.begin(115200); // inicio monitor serial

  // Los botones se conectan a GND, por eso usamos las
  // resistencias pull-up internas. Suelto = HIGH, Presionado = LOW
  pinMode(SW1, INPUT_PULLUP);
  pinMode(SW2, INPUT_PULLUP);

  // Los pines del LED RGB son salidas digitales
  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);

  // El potenciometro (GPIO34) es entrada; no requiere pinMode

  // Al iniciar, el LED debe estar apagado
  apagarLED();
}

// ----- Funcion para apagar el LED RGB por completo -----
void apagarLED() {
  digitalWrite(LED_R, LOW);
  digitalWrite(LED_G, LOW);
  digitalWrite(LED_B, LOW);
}

// ----- Funcion que hace parpadear un color 3 veces -----
// Recibe el pin del color y el tiempo de retardo en ms
void parpadearColor(int pinColor, int tiempo) {
  for (int i = 0; i < 3; i++) {   // 3 parpadeos consecutivos
    digitalWrite(pinColor, HIGH); // encendemos el color
    delay(tiempo);                // 
    digitalWrite(pinColor, LOW);  // apagamos el color
    delay(tiempo);                // 
  }
}

// ----- Bucle principal -----
void loop() {
  // Leemos el estado de los botones
  int estadoSW1 = digitalRead(SW1);
  int estadoSW2 = digitalRead(SW2);

  // Si se presiona algun boton (recordar: presionado = LOW)
  if (estadoSW1 == LOW || estadoSW2 == LOW) {

    // 1) Leemos el potenciometro (valor entre 0 y 4095)
    int valorPot = analogRead(POT);

    // 2) Convertimos ese valor a un tiempo entre 1000 y 4000 ms con map()
    int tiempo = map(valorPot, 0, 4095, 1000, 4000);

    // 3) Determinamos que boton se presiono y ejecutamos su secuencia
    if (estadoSW1 == LOW) {
      // ----- Mostramos la informacion en el monitor serial -----
      Serial.println("Boton presionado: SW1");
      Serial.print("Valor del potenciometro: ");
      Serial.println(valorPot);
      Serial.print("Tiempo de retardo (ms): ");
      Serial.println(tiempo);

      // Secuencia SW1: Rojo -> Verde -> Azul
      parpadearColor(LED_R, tiempo);
      parpadearColor(LED_G, tiempo);
      parpadearColor(LED_B, tiempo);

    } else if (estadoSW2 == LOW) {
      // ----- Mostramos la informacion en el monitor serial -----
      Serial.println("Boton presionado: SW2");
      Serial.print("Valor del potenciometro: ");
      Serial.println(valorPot);
      Serial.print("Tiempo de retardo (ms): ");
      Serial.println(tiempo);

      // Secuencia SW2: Azul -> Verde -> Rojo
      parpadearColor(LED_B, tiempo);
      parpadearColor(LED_G, tiempo);
      parpadearColor(LED_R, tiempo);
    }

    // 4) Al terminar la secuencia, el LED queda apagado (estado inicial)
    apagarLED();
    Serial.println("Secuencia finalizada. Esperando nueva pulsacion...");
    Serial.println("-------------------------------------------");
  }
}