# Política de seguridad

Proyecto de aficionados para un coche educativo: no hay datos de usuarios ni servicios expuestos. Aun así:

## Reporte de vulnerabilidades

**No abras un issue público** para algo que afecte la seguridad de quien use este firmware (por ejemplo, control
remoto no autenticado cuando exista control por Wi-Fi). Usa **GitHub Security Advisories**: pestaña *Security* del
repo → *Report a vulnerability*.

## Qué cuidar

- **No subas volcados de flash** (`*.bin`): pueden traer credenciales Wi-Fi guardadas en la partición NVS y son
  firmware propietario. El CI rechaza cualquier `*.bin`.
- **No pongas contraseñas ni SSID reales en el código.** Cuando llegue el control por Wi-Fi, las credenciales irán en
  un archivo ignorado por git (p. ej. `secrets.h`, con un `secrets.example.h` de plantilla).
- Los comandos del mando IR no están autenticados (cualquier mando NEC compatible mueve el coche): es una limitación
  del medio, no un bug.
