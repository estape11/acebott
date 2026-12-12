# changelog.d/ — Changelog por fragmentos

Cada PR agrega **su propia entrada en un archivo nuevo acá**, en vez de editar `## [Unreleased]` de
[`CHANGELOG.md`](../CHANGELOG.md). Dos PRs nunca tocan el mismo archivo, así que no hay conflictos de changelog.
Los fragmentos se pliegan en `CHANGELOG.md` al cortar cada release (a mano por ahora).

## Cómo agregar tu entrada

Crea `changelog.d/<ref>.<tipo>.md`:

- **`<ref>`** — número de PR o de issue (ej. `12`), o un slug corto y único (ej. `ultrasonido`).
- **`<tipo>`** — categoría de [Keep a Changelog](https://keepachangelog.com/es-ES/1.1.0/) en minúscula:
  `added`, `changed`, `deprecated`, `removed`, `fixed`, `security`.

El contenido es el bullet en markdown, con su `- ` y la referencia `(#NN)` al final.

## Ejemplo

`changelog.d/12.added.md`:

```markdown
- **Evitar obstáculos (#12)**: el coche frena a menos de 20 cm de un obstáculo usando el ultrasonido (GPIO 13/14).
  Probado en el coche avanzando hacia una pared.
```

## Cuándo no hace falta

PRs que no tocan `firmware/` (docs, scripts, CI) no exigen fragmento. Si el PR toca `firmware/` y de verdad no
amerita entrada, pon `[skip changelog]` en el cuerpo del PR.
