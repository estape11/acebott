#include <IRremote.hpp>
void setup() {
  Serial.begin(115200);
  IrReceiver.begin(4, DISABLE_LED_FEEDBACK);
  Serial.println("irdecode listo: pulsa ARRIBA, ABAJO, IZQUIERDA, DERECHA, OK/STOP");
}
void loop() {
  if (IrReceiver.decode()) {
    if (!(IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT))
      Serial.printf("proto=%d addr=0x%X cmd=0x%X\n", IrReceiver.decodedIRData.protocol,
                    IrReceiver.decodedIRData.address, IrReceiver.decodedIRData.command);
    IrReceiver.resume();
  }
}
