# Changelog

Formato [Keep a Changelog](https://keepachangelog.com/es-ES/1.1.0/). Cada PR agrega su entrada como fragmento en
[`changelog.d/`](changelog.d/README.md); se pliegan aquí al cortar cada release.

## [Unreleased]

## [0.1.0] - 2026-12-12

### Added

- **Firmware `acecar`**: el mando IR mueve el coche — adelante/atrás (ARRIBA/ABAJO), lateral mecanum
  (IZQUIERDA/DERECHA), giro sobre su eje (teclas 1/3) y parada (OK), con parada automática a los 300 ms sin señal.
  Verificado en un QD001 V2 real.
- **Sketches de diagnóstico**: `hwtest_motores_ir` (gira cada rueda y cuenta flancos IR en GPIO 4) e `irdecode`
  (imprime el código de cada tecla del mando).
- **Scripts**: `backup-flash.sh`, `restore-flash.sh`, `serial-capture.py` y `compile-all.sh`.
- **Documentación**: README, AGENTS.md/CLAUDE.md, `docs/HARDWARE.md`, `docs/RESTAURAR-FIRMWARE.md` y `docs/DIARIO.md`.
- **Proceso**: CI de compilación, checks de PR (issue linkeado, fragmento de changelog, sin binarios), plantillas
  de PR e issues, CODEOWNERS y dependabot para GitHub Actions.
