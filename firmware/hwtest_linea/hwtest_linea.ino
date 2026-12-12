// Prueba del seguidor de linea del QD001 V2: tres sensores IR analogicos bajo el chasis.
// Los pines (35 / 36 / 39) vienen de repos de terceros y NO estan verificados en esta unidad.
// Salida serie a 115200: izq/centro/der (0..4095) cada 200 ms. Pasa una cinta negra o la mano por debajo
// de cada sensor y mira cual valor cambia.
const uint8_t PIN_IZQ = 35;
const uint8_t PIN_CEN = 36;
const uint8_t PIN_DER = 39;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  Serial.println("hwtest_linea listo: pasa algo negro / la mano por debajo de cada sensor");
}

void loop() {
  Serial.printf("linea: izq=%4d cen=%4d der=%4d\n", analogRead(PIN_IZQ), analogRead(PIN_CEN), analogRead(PIN_DER));
  delay(200);
}
