# AGENTS.md

Guía operativa para agentes (Claude Code, Codex, Copilot…) y humanos nuevos en este repo. Junta lo no obvio que
cuesta tiempo redescubrir. Convenciones de proceso copiadas, adaptadas, de
[examentico](https://github.com/cirotechnologies/examentico) (PRs con issue, changelog por fragmentos, CI como
red de seguridad, el agente nunca mergea).

Proyecto: firmware propio para el **ACEBOTT QD001 V2** (ESP32, ruedas mecanum, mando IR). Lo que hay hoy: control
IR del coche. Ver [`README.md`](README.md) para el uso y [`docs/HARDWARE.md`](docs/HARDWARE.md) para pines y protocolo.

## Estructura

Cada carpeta de `firmware/` es **un sketch de Arduino**: el `.ino` se llama igual que su carpeta (regla de
`arduino-cli`, si no, no compila). Un sketch nuevo = carpeta nueva con su `.ino`.

## Correr cosas (entorno)

- `arduino-cli` 1.6.0, core **`esp32:esp32@3.3.8`**, librería **`IRremote@4.7.1`** (versiones fijadas en el CI;
  si las subes, súbelas en `scripts/compile-all.sh`, `ci.yml` y `README.md` a la vez).
- Compilar todo: `scripts/compile-all.sh` (lo mismo que corre el CI).
- Subir: `arduino-cli upload -p <puerto> --fqbn esp32:esp32:esp32:UploadSpeed=115200 firmware/<sketch>`.
- Puerto en macOS: `ls /dev/cu.usbserial-*`. Chip USB: **CH340** (vendor `1a86`, product `7523`).
- Ver la salida serie: `scripts/serial-capture.py <puerto> <segundos>`.

## Gotchas de hardware (ya costaron tiempo)

- **A 460800 baudios el CH340 falla** (`Serial data stream stopped: Possible serial noise`). Usar **115200**
  para leer/escribir la flash y para subir (`UploadSpeed=115200`). Una lectura de 4 MB tarda ~5 min.
- **Abrir el puerto serie después del arranque no muestra el mensaje de inicio**: el ESP32 ya imprimió. Para ver
  el arranque hay que reiniciarlo por RTS (`scripts/serial-capture.py` lo hace con `--reset`).
- **Por USB solo se alimenta el ESP32.** Sin pilas 18650 y el interruptor en ON los motores no giran y el receptor
  IR puede no responder. Descartar esto primero ante un "no se mueve".
- Los motores **no** se manejan por GPIO: van por UART2 a una placa de motores (ver `docs/HARDWARE.md`).
- Los motores 3 y 4 están montados en espejo: el sentido se invierte respecto a los motores 1 y 2.
- **Nunca flashear sin copia de seguridad** de la flash original (`scripts/backup-flash.sh`). El `.bin` está en
  `.gitignore` y un check de CI rechaza cualquier `*.bin`.
- Un test de motores **mueve el coche**: ponerlo con las ruedas en el aire o en una mesa con espacio.

## Reglas de trabajo

- **LEER LA PLANTILLA ANTES DE ABRIR UN ISSUE O UN PR.** `.github/pull_request_template.md` y
  `.github/ISSUE_TEMPLATE/`.
  - **PR**: el cuerpo lleva los encabezados EXACTOS del template. "Hallazgos" vacío no cuenta: si no hubo, "nada".
  - **Issue**: `gh issue create --body` **saltea la plantilla**. Reproducir sus campos a mano y poner los labels
    (`--label "type: feature" --label "priority: medium"`).
  - **Título**: `<tipo>(<area>): <resumen imperativo>`, **≤70 caracteres**. Tipos: `feat`, `fix`, `docs`, `chore`,
    `ci`, `refactor`. Áreas: `firmware`, `scripts`, `docs`, `ci`.
- **Un PR = un issue.** El check **"PR linkea un issue"** exige `Closes|Fixes|Resolves|Refs #N` en el cuerpo
  (en inglés; "Cierra #N" NO cuenta). Trabajo parcial → `Refs #N`. El job lee el body del evento: editarlo no
  re-dispara el check, hace falta un evento nuevo (push, o cerrar y reabrir).
- **Changelog por fragmentos**: un PR que toca `firmware/` agrega `changelog.d/<ref>.<tipo>.md` (ver
  `changelog.d/README.md`). Se saltea con `[skip changelog]` en el cuerpo (docs, CI, scripts).
- **Verificación en el coche OBLIGATORIA** para todo cambio de firmware: compilar no basta. Anotar en el PR qué
  tecla/prueba se hizo y qué se vio (p. ej. "ARRIBA: avanza recto y para al soltar; ABAJO: retrocede").
- **El agente abre PRs; NUNCA mergea, aprueba ni taguea sus propios PRs.** Quien aprueba es distinto de quien abre.
- **`main` es intocable** salvo el commit inicial: todo entra por PR con CI verde.
- **Pines y protocolo sin verificar en el coche no se dan por buenos.** Marcarlos como "sin verificar" en
  `docs/HARDWARE.md` hasta probarlos; los de terceros son solo una pista.
- **No copiar código de repos sin licencia** (p. ej. `GregorHorvatH/esp32-car`): se usan como referencia de
  hardware y se escribe código propio.
- **Ops destructivas** (sobrescribir la flash, `rm -rf` de backups) requieren **OK explícito del owner** y copia
  previa verificada.
- **`README.md` y `README_en.md` van juntos**: un cambio en uno se refleja en el otro en el mismo PR.
- **Commits firmados** (`-S`) y mensaje `<tipo>(<area>): <resumen>`.

## Release

Fuente de verdad de la versión: el archivo **`VERSION`**. Proceso: rama `release/vX.Y.Z` → bump `VERSION` +
sección en `CHANGELOG.md` (plegando los fragmentos de `changelog.d/`) → PR → merge → **tag anotado y firmado**
`git tag -s vX.Y.Z` hecho por el owner. No hay binarios publicados todavía: el release es el tag + changelog.

## Dónde mirar

- Hardware, pines, protocolo de motores y códigos del mando: [`docs/HARDWARE.md`](docs/HARDWARE.md).
- Protocolo serie Pi↔ESP32 (contrato con `ugv-pi`): [`docs/PROTOCOLO.md`](docs/PROTOCOLO.md).
- Restaurar el firmware de fábrica: [`docs/RESTAURAR-FIRMWARE.md`](docs/RESTAURAR-FIRMWARE.md).
- Cómo se llegó hasta acá (qué falló, qué descartamos): [`docs/DIARIO.md`](docs/DIARIO.md).
