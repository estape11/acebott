<!--
Recordatorios rapidos (ver AGENTS.md):
- Un PR = un issue. Linkear con `Closes #N` abajo.
- El keyword va EN INGLES: `Closes` / `Fixes` / `Resolves`. "Cierra #N" NO cierra el issue.
  Si el PR es trabajo parcial y no cierra el issue, usa `Refs #N`.
  El job `PR linkea un issue` de CI falla el PR si esto esta mal.
- Si tocas `firmware/`: agrega `changelog.d/<ref>.<tipo>.md` (o `[skip changelog]` si no aplica).
- Compilar no basta: el firmware se prueba en el coche. Describe que hiciste y que viste.
- main es intocable. Quien aprueba es distinto de quien abre.
- CI debe estar verde.
-->

## Resumen

<!-- 1-3 lineas: que cambia y por que -->

Closes #<numero-de-issue>

## Cambios principales

<!-- Bullets de lo que toca el PR -->
-

## Pruebas realizadas y resultados

<!--
Compilacion + prueba EN EL COCHE. Comandos exactos y lo que se vio, no parafraseos.

Ejemplo:

### Compilacion
```bash
scripts/compile-all.sh
```
Output: `Sketch uses 308403 bytes (23%) of program storage space.`

### En el coche (QD001 V2, pilas puestas, interruptor ON)
- ARRIBA mantenida: avanza recto y para ~0.3 s despues de soltar.
- IZQUIERDA: se desplaza de lado a la izquierda sin girar.
- Serie (`scripts/serial-capture.py <puerto> 20 --reset`): `acecar listo`.
-->

## Como verificar localmente

```bash
gh pr checkout <numero>
scripts/compile-all.sh
arduino-cli upload -p <puerto> --fqbn esp32:esp32:esp32:UploadSpeed=115200 firmware/<sketch>
# Pasos manuales en el coche...
```

## Hallazgos durante el desarrollo

<!--
Anota aqui cualquier cosa util para FUTURO que descubriste pero NO arreglaste en este PR.
Si amerita issue propio, crealo y linkealo. Si no hay nada, escribir explicitamente "nada" (vacio no cuenta).

Tipos:
- [bug latente]  Inconsistencia o bug visto al pasar (fuera de scope)
- [decision]     Que se considero y descarto (con motivo)
- [workaround]   Por que se eligio X sobre Y
- [hardware]     Algo del coche/placa que no era obvio (pines, alimentacion, comportamiento)
-->

## Checklist

- [ ] Linkeado a un issue con el keyword **en ingles** (`Closes #N`, o `Refs #N` si es parcial)
- [ ] Rama nombrada segun convencion (`<accion>/<resumen>`, ej. `feat/ultrasonido`)
- [ ] Commit firmado (`-S`) y titulo dentro de los 70 caracteres
- [ ] `scripts/compile-all.sh` compila todos los sketches
- [ ] Probado en el coche (descrito arriba)
- [ ] Si usa un pin nuevo: verificado en el coche y anotado en `docs/HARDWARE.md` (sin verificar no se da por bueno)
- [ ] Fragmento en `changelog.d/` (o `[skip changelog]` si no aplica)
- [ ] Documentacion actualizada (README / AGENTS / docs si aplica)
- [ ] Seccion "Hallazgos" completada (puede ser "nada" si genuinamente no hubo)

## Notas para el reviewer

<!-- Decisiones tomadas, dudas explicitas, trade-offs, follow-ups planeados. -->
