// Prueba de perifericos del QD001 V2: ultrasonido, servo y buzzer. Los pines son de repos de terceros
// y estan SIN VERIFICAR en esta unidad (docs/HARDWARE.md); este sketch sirve para confirmarlos.
//   Ultrasonido: TRIG=13 ECHO=14   Servo: 25   Buzzer pasivo: 33
// Salida serie a 115200: la distancia en cm cada 250 ms y avisos al mover el servo / sonar el buzzer.
// El servo solo barre 45..135 grados para no forzarlo contra el chasis.
const uint8_t PIN_TRIG = 13;
const uint8_t PIN_ECHO = 14;
const uint8_t PIN_SERVO = 25;
const uint8_t PIN_BUZZER = 33;

const uint32_t SERVO_HZ = 50;
const uint8_t SERVO_BITS = 16;

// Pulso de servo en microsegundos -> duty LEDC de 16 bits a 50 Hz (periodo 20000 us).
void servoUs(uint32_t us) {
  ledcWrite(PIN_SERVO, (uint32_t)((uint64_t)us * 65535 / 20000));
}

void servoAngle(int deg) {
  servoUs(500 + (uint32_t)deg * 2000 / 180);   // 0 grados = 500 us, 180 grados = 2500 us
}

// Distancia en cm, o -1 si no hay eco (sin sensor, cable suelto o fuera de rango).
float distanciaCm() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);
  uint32_t us = pulseIn(PIN_ECHO, HIGH, 30000);   // 30 ms ~ 5 m
  return us == 0 ? -1 : us * 0.0343f / 2;
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  ledcAttach(PIN_SERVO, SERVO_HZ, SERVO_BITS);
  servoAngle(90);
  Serial.println("hwtest_perifericos listo: acerca la mano al ultrasonido; el servo y el buzzer se activan solos");
}

void loop() {
  static const int angulos[] = {90, 45, 90, 135};
  static uint32_t tServo = 0, tBeep = 0, tDist = 0;
  static uint8_t i = 0;
  uint32_t now = millis();

  if (now - tDist >= 250) {
    tDist = now;
    float d = distanciaCm();
    if (d < 0) Serial.println("distancia: sin eco");
    else Serial.printf("distancia: %.1f cm\n", d);
  }
  if (now - tServo >= 1500) {
    tServo = now;
    i = (i + 1) % 4;
    Serial.printf("servo: %d grados\n", angulos[i]);
    servoAngle(angulos[i]);
  }
  if (now - tBeep >= 5000) {
    // Tres tonos ascendentes, largos: un solo pitido corto se pierde entre el ruido del coche.
    static const int tonos[] = {800, 1200, 1800};
    Serial.println("buzzer: 3 tonos ascendentes (800/1200/1800 Hz)");
    for (int t : tonos) {
      tone(PIN_BUZZER, t);
      delay(300);
      noTone(PIN_BUZZER);
      delay(100);
    }
    tBeep = millis();
  }
}
