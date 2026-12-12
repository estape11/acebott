// Prueba de los LEDs azules del QD001 V2. Candidatos: GPIO 2 y GPIO 12 (NO verificados).
// GPIO 12 es un pin de arranque del ESP32 (MTDI): aqui solo se usa como salida despues del arranque.
// Ciclo cada 6 s, anunciado por serie a 115200: 2 encendido 2 s, pausa 1 s, 12 encendido 2 s, pausa 1 s.
const uint8_t PIN_A = 2;
const uint8_t PIN_B = 12;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_A, OUTPUT);
  pinMode(PIN_B, OUTPUT);
  digitalWrite(PIN_A, LOW);
  digitalWrite(PIN_B, LOW);
  Serial.println("hwtest_leds listo: mira los LEDs azules");
}

void loop() {
  Serial.println("led: GPIO 2 encendido");
  digitalWrite(PIN_A, HIGH);
  delay(2000);
  digitalWrite(PIN_A, LOW);
  Serial.println("led: apagados");
  delay(1000);
  Serial.println("led: GPIO 12 encendido");
  digitalWrite(PIN_B, HIGH);
  delay(2000);
  digitalWrite(PIN_B, LOW);
  Serial.println("led: apagados");
  delay(1000);
}
