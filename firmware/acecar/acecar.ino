// Control IR del ACEBOTT QD001: ARRIBA/ABAJO avanzan/retroceden, IZQ/DER van de lado,
// teclas 1/3 giran sobre su eje, OK para.
// Motores por UART2 a la placa de motores (9600 8N1, RX=16 TX=17): paquete {motor,dir,vel 40..100,'\r','\n'}.
#include <IRremote.hpp>

const uint8_t PIN_IR = 4;
const uint8_t SPEED = 70;
const uint32_t HOLD_MS = 300;   // parada automatica si no llegan tramas

enum Cmd { STOP, FWD, BACK, LEFT, RIGHT, ROT_CCW, ROT_CW };
const int8_t TABLE[][4] = {
  /* STOP  */ { 0,  0,  0,  0},
  /* FWD   */ {+1, +1, +1, +1},
  /* BACK  */ {-1, -1, -1, -1},
  /* LEFT  */ {-1, +1, +1, -1},   // lateral (mecanum)
  /* RIGHT */ {+1, -1, -1, +1},
  /* ROT_CCW */ {-1, -1, +1, +1}, // giro sobre su eje
  /* ROT_CW  */ {+1, +1, -1, -1},
};

void motorSet(uint8_t m, int dirSign) {
  uint8_t dir, val = dirSign == 0 ? 0 : SPEED;
  if (m <= 2) dir = dirSign > 0 ? 1 : 2;
  else        dir = dirSign > 0 ? 2 : 1;   // motores 3 y 4 van en espejo
  const uint8_t p[5] = {m, dir, val, '\r', '\n'};
  Serial2.write(p, 5);
}

void drive(Cmd c) {
  for (uint8_t m = 1; m <= 4; m++) motorSet(m, TABLE[c][m - 1]);
}

uint32_t lastRx = 0;
Cmd current = STOP;

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, 16, 17);
  IrReceiver.begin(PIN_IR, DISABLE_LED_FEEDBACK);
  drive(STOP);
  Serial.println("acecar listo");
}

void loop() {
  if (IrReceiver.decode()) {
    uint16_t cmd = IrReceiver.decodedIRData.command;
    Cmd next = current;
    switch (cmd) {
      case 0x46: next = FWD;   break;
      case 0x15: next = BACK;  break;
      case 0x44: next = LEFT;  break;
      case 0x43: next = RIGHT; break;
      case 0x0C: next = ROT_CCW; break;   // tecla 1
      case 0x5E: next = ROT_CW;  break;   // tecla 3
      case 0x40: next = STOP;  break;
      default: Serial.printf("cmd desconocido 0x%X\n", cmd);
    }
    if (next != current) { current = next; drive(current); Serial.printf("cmd 0x%X -> %d\n", cmd, (int)current); }
    lastRx = millis();
    IrReceiver.resume();
  }
  if (current != STOP && millis() - lastRx > HOLD_MS) { current = STOP; drive(STOP); Serial.println("stop auto"); }
}
