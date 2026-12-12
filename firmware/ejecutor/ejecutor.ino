// Ejecutor del ACEBOTT QD001 V2: la Raspberry Pi decide y este firmware solo ejecuta.
// Habla con la Pi por USB serie (115200, lineas ASCII); el protocolo esta en docs/PROTOCOLO.md.
// Motores por UART2 a la placa de motores (9600 8N1, RX=16 TX=17): paquete {motor,dir,vel 0|40..100,'\r','\n'}.
// Unico comportamiento propio: parada si no llega ningun comando valido en WD_MS, y parada de emergencia con la
// tecla OK del mando IR (queda enclavada hasta recibir ARM).
#include <IRremote.hpp>

#define PROTO_VERSION 1

const uint8_t PIN_IR = 4;
const uint8_t PIN_TRIG = 13;
const uint8_t PIN_ECHO = 14;
const uint8_t PIN_SERVO = 25;
const uint8_t PIN_BUZZER = 33;
const uint8_t PIN_LED_IZQ = 2;
const uint8_t PIN_LED_DER = 12;
const uint8_t PIN_LINEA[3] = {35, 36, 39};   // izquierdo, centro, derecho

const uint32_t WD_MS = 300;        // sin comandos validos durante este tiempo: parada
const uint32_t TELEMETRIA_MS = 100;
const uint8_t IR_ESTOP = 0x40;     // tecla OK del mando

// Contribucion de cada eje a cada motor (M1..M4): adelante, lateral derecha, giro horario.
const int8_t EJE_VX[4] = {+1, +1, +1, +1};
const int8_t EJE_VY[4] = {+1, -1, -1, +1};
const int8_t EJE_W[4]  = {+1, +1, -1, -1};

int8_t motorActual[4] = {0, 0, 0, 0};   // -100..100 ya enviado a la placa de motores
bool estop = false;
bool enMovimiento = false;
uint32_t ultimoComando = 0;
uint32_t buzzFin = 0;
uint32_t ultimaTelemetria = 0;

// Pulso de servo en microsegundos -> duty LEDC de 16 bits a 50 Hz (periodo 20000 us).
void servoAngulo(int grados) {
  uint32_t us = 500 + (uint32_t)grados * 2000 / 180;   // 0 grados = 500 us, 180 grados = 2500 us
  ledcWrite(PIN_SERVO, (uint32_t)((uint64_t)us * 65535 / 20000));
}

void motorEnviar(uint8_t m, int valor) {   // m = 1..4, valor = -100..100
  uint8_t dir, vel = 0;
  if (valor != 0) {
    int a = abs(valor);
    vel = 40 + (a - 1) * 60 / 99;          // la placa solo mueve de 40 a 100
  }
  if (m <= 2) dir = valor >= 0 ? 1 : 2;
  else        dir = valor >= 0 ? 2 : 1;    // motores 3 y 4 van en espejo
  const uint8_t p[5] = {m, dir, vel, '\r', '\n'};
  Serial2.write(p, 5);
}

void conducir(int vx, int vy, int w) {
  int mezcla[4];
  int maximo = 100;
  for (int i = 0; i < 4; i++) {
    mezcla[i] = vx * EJE_VX[i] + vy * EJE_VY[i] + w * EJE_W[i];
    maximo = max(maximo, abs(mezcla[i]));
  }
  enMovimiento = false;
  for (int i = 0; i < 4; i++) {
    int v = mezcla[i] * 100 / maximo;      // si la suma pasa de 100, se reescala todo por igual
    if (v != 0) enMovimiento = true;
    if (v != motorActual[i]) { motorActual[i] = v; motorEnviar(i + 1, v); }
  }
}

float distanciaCm() {   // -1 si no hay eco (sin sensor, cable suelto o fuera de rango)
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);
  uint32_t us = pulseIn(PIN_ECHO, HIGH, 30000);   // 30 ms ~ 5 m
  return us == 0 ? -1 : us * 0.0343f / 2;
}

void telemetria() {
  float d = distanciaCm();
  Serial.printf("S %d %d %d %d\n", d < 0 ? -1 : (int)(d * 10), analogRead(PIN_LINEA[0]),
                analogRead(PIN_LINEA[1]), analogRead(PIN_LINEA[2]));
}

void detenerTodo(const char* evento) {
  conducir(0, 0, 0);
  if (evento) Serial.printf("EVT %s\n", evento);
}

void procesarLinea(char* linea) {
  int a, b, c;
  if (strcmp(linea, "PING") == 0) { ultimoComando = millis(); Serial.println("PONG"); return; }
  if (strcmp(linea, "VER") == 0) { ultimoComando = millis(); Serial.printf("VER %d\n", PROTO_VERSION); return; }
  if (strcmp(linea, "STOP") == 0) { ultimoComando = millis(); conducir(0, 0, 0); Serial.println("OK"); return; }
  if (strcmp(linea, "ARM") == 0)  { ultimoComando = millis(); estop = false; Serial.println("OK"); return; }
  if (sscanf(linea, "DRIVE %d %d %d", &a, &b, &c) == 3) {
    if (abs(a) > 100 || abs(b) > 100 || abs(c) > 100) { Serial.println("ERR bad_arg"); return; }
    ultimoComando = millis();
    if (estop) { Serial.println("ERR estop"); return; }
    conducir(a, b, c);
    Serial.println("OK");
    return;
  }
  if (sscanf(linea, "SERVO %d", &a) == 1) {
    if (a < 0 || a > 180) { Serial.println("ERR bad_arg"); return; }
    ultimoComando = millis();
    servoAngulo(a);
    Serial.println("OK");
    return;
  }
  if (sscanf(linea, "BUZZ %d %d", &a, &b) == 2) {
    if (a < 0 || a > 5000 || b < 1 || b > 5000) { Serial.println("ERR bad_arg"); return; }
    ultimoComando = millis();
    if (a == 0) { noTone(PIN_BUZZER); buzzFin = 0; }
    else { tone(PIN_BUZZER, a); buzzFin = millis() + b; }
    Serial.println("OK");
    return;
  }
  if (sscanf(linea, "LED %d %d", &a, &b) == 2) {
    if ((a != 0 && a != 1) || (b != 0 && b != 1)) { Serial.println("ERR bad_arg"); return; }
    ultimoComando = millis();
    digitalWrite(PIN_LED_IZQ, a);
    digitalWrite(PIN_LED_DER, b);
    Serial.println("OK");
    return;
  }
  Serial.println("ERR bad_cmd");
}

void leerSerie() {
  static char buf[64];
  static uint8_t n = 0;
  static bool desbordado = false;
  while (Serial.available()) {
    char ch = Serial.read();
    if (ch == '\r') continue;
    if (ch == '\n') {
      buf[n] = 0;
      if (desbordado) Serial.println("ERR bad_cmd");
      else if (n > 0) procesarLinea(buf);
      n = 0;
      desbordado = false;
    } else if (n < sizeof(buf) - 1) {
      buf[n++] = ch;
    } else {
      desbordado = true;
    }
  }
}

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, 16, 17);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_LED_IZQ, OUTPUT);
  pinMode(PIN_LED_DER, OUTPUT);
  analogReadResolution(12);
  ledcAttach(PIN_SERVO, 50, 16);
  servoAngulo(90);
  IrReceiver.begin(PIN_IR, DISABLE_LED_FEEDBACK);
  for (uint8_t m = 1; m <= 4; m++) motorEnviar(m, 0);   // estado conocido tras un reinicio
  ultimoComando = millis();
  Serial.printf("READY ejecutor proto=%d\n", PROTO_VERSION);
}

void loop() {
  leerSerie();

  if (IrReceiver.decode()) {
    if (IrReceiver.decodedIRData.command == IR_ESTOP && !estop) {
      estop = true;
      detenerTodo("estop");
    }
    IrReceiver.resume();
  }

  uint32_t ahora = millis();
  if (enMovimiento && ahora - ultimoComando > WD_MS) detenerTodo("wd");
  if (buzzFin && (int32_t)(ahora - buzzFin) >= 0) { noTone(PIN_BUZZER); buzzFin = 0; }
  if (ahora - ultimaTelemetria >= TELEMETRIA_MS) {
    ultimaTelemetria = ahora;
    telemetria();
  }
}
