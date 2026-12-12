# Diario: cómo llegamos hasta acá

Registro de lo que se intentó, qué falló y qué descartamos, para no repetirlo. Orden cronológico (diciembre 2026).

## Punto de partida

Objetivo: flashear el firmware de fábrica de un QD001 V2 para usar el mando IR y comprobar que el hardware funciona.

## Qué encontramos

1. **El código oficial no se puede conseguir.** La [página del kit](https://acebottteam.github.io/acebott-docs-master/kit/Explorer%20Series/QD001.html)
   solo enlaza una carpeta de Dropbox ("PDF and Code"), que hoy dice *enlace eliminado*. El GitHub de
   [ACEBOTTteam](https://github.com/ACEBOTTteam) solo tiene extensiones de MakeCode/Scratch, nada del QD001 en Arduino.
2. **El firmware de fábrica estaba en la placa, pero no movía las ruedas.** Un volcado de flash mostró una app
   Arduino-ESP32 2.0.12 (cadena `ESP32-CAR`). No imprimía por serie y su red Wi-Fi no apareció en dos escaneos.
   La causa exacta no se determinó.
3. **Descartamos la alimentación:** pilas puestas, interruptor en ON y mando emitiendo (destello morado en la
   cámara del móvil). Con eso el fallo quedó en el coche, no en el uso.
4. **Los motores no son GPIO.** Por una referencia de la comunidad
   ([GregorHorvatH/esp32-car](https://github.com/GregorHorvatH/esp32-car)) sabíamos que van por UART2 a una placa
   de motores. Una prueba propia (`hwtest_motores_ir`) confirmó que las 4 ruedas giran con ese protocolo.
5. **El receptor IR está en GPIO 4.** Un barrido de flancos en pines candidatos no mostró el mando al principio
   (GPIO 5 y 15 solo hacían ruido de arranque: son pines de strapping del ESP32). Con el pin correcto, GPIO 4
   registró ráfagas de 30–70 flancos, que es lo que da una trama NEC.
6. **Los códigos del mando** se decodificaron con IRremote (`irdecode`) y encajan con el mando mini estándar.
7. **Firmware propio `acecar`:** mapea las teclas a movimientos con parada automática. El movimiento lateral
   (ruedas mecanum) se añadió después de que se notara que faltaba: IZQUIERDA/DERECHA hacen lateral y 1/3 giran.

## Errores y tropiezos que vale la pena recordar

- **Disco lleno** (500 MiB libres): la instalación del core ESP32 falló a la mitad. Dejó 2.4 GB en
  `~/Library/Arduino15/staging`. Antes de instalar toolchains, mirar `df -h`.
- **`brew install arduino-cli` tardó 19 minutos** en una Mac Intel porque compiló desde el código fuente.
- **Plantillas de C++ en rutinas IRAM**: mi primer sketch de barrido falló al enlazar con
  `dangerous relocation: l32r`. Se resolvió con `attachInterruptArg` y una sola ISR.
- **Capturar la serie "tarde" parece un coche mudo**: al abrir el puerto, el ESP32 ya había imprimido su mensaje
  de arranque. Hay que reiniciarlo por RTS al abrir (`scripts/serial-capture.py --reset`).
- **A 460800 baudios, el CH340 corrompe la lectura de flash.** 115200 es lento pero fiable.
- **Enlaces de Dropbox**: `curl` recibe una página HTML (la carpeta compartida exige navegador), no un zip. Y el
  enlace ya estaba eliminado.

## Pendiente

Ver los [issues](https://github.com/estape11/acebott/issues): verificar el resto de periféricos y construir encima.
