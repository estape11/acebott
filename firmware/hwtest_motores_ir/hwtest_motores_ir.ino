// Prueba: motores por UART2 (placa de motores) + conteo de flancos IR en GPIO4.
// Pines/protocolo tomados de la comunidad (sin verificar): RX=16 TX=17 9600 8N1, paquete {motor,dir,vel,'\r','\n'}
const int PIN_IR = 4;
volatile uint32_t irEdges = 0;
void IRAM_ATTR onIr() { irEdges++; }

void motor(uint8_t m, uint8_t dir, uint8_t val) {
  const uint8_t p[5] = {m, dir, val, '\r', '\n'};
  Serial2.write(p, 5);
}
void stopAll() { for (uint8_t m = 1; m <= 4; m++) motor(m, 1, 0); }

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, 16, 17);
  pinMode(PIN_IR, INPUT);
  attachInterrupt(PIN_IR, onIr, CHANGE);
  stopAll();
  Serial.println("hwtest_motores_ir: en 10 s probare cada rueda 0.6 s. Levanta el coche.");
  for (int i = 10; i > 0; i--) { Serial.printf("%d...\n", i); delay(1000); }
  for (uint8_t m = 1; m <= 4; m++) {
    Serial.printf("motor %d adelante\n", m);
    motor(m, (m <= 2) ? 1 : 2, 60);
    delay(600);
    motor(m, 1, 0);
    delay(400);
  }
  stopAll();
  Serial.println("motores listos. Ahora pulsa el mando IR.");
}
void loop() {
  static uint32_t last = 0;
  uint32_t c = irEdges;
  if (c - last > 4) { Serial.printf("IR GPIO4: %lu flancos\n", (unsigned long)(c - last)); last = c; }
  delay(100);
}
