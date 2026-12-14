#!/usr/bin/env python3
"""Prueba el protocolo del firmware `ejecutor` (docs/PROTOCOLO.md) desde el portatil.

Uso: scripts/probar-ejecutor.py <puerto> [--motores]

Sin --motores solo prueba comandos, errores, actuadores sin ruedas y telemetria.
Con --motores MUEVE EL COCHE unos centimetros adelante/atras, de lado y girando, y prueba la parada por
inactividad: ponerlo sobre una mesa con espacio o con las ruedas en el aire, con pilas y el interruptor ON.
Sale con 0 si todo pasa y con 1 si algo falla.
"""
import fcntl
import os
import select
import struct
import sys
import termios
import time

PROTO = 1
fallos = []


class Puerto:
    def __init__(self, ruta: str) -> None:
        self.fd = os.open(ruta, os.O_RDWR | os.O_NOCTTY | os.O_NONBLOCK)
        attrs = termios.tcgetattr(self.fd)
        attrs[4] = attrs[5] = termios.B115200
        termios.tcsetattr(self.fd, termios.TCSANOW, attrs)
        self.buf = b""
        self.telemetria: list[str] = []

    def reiniciar(self) -> None:
        # DTR bajo y pulso en RTS: reinicia el ESP32 sin entrar en modo descarga.
        fcntl.ioctl(self.fd, termios.TIOCMBIC, struct.pack("I", termios.TIOCM_DTR))
        fcntl.ioctl(self.fd, termios.TIOCMBIS, struct.pack("I", termios.TIOCM_RTS))
        time.sleep(0.2)
        fcntl.ioctl(self.fd, termios.TIOCMBIC, struct.pack("I", termios.TIOCM_RTS))

    def linea(self, timeout: float) -> str | None:
        """Siguiente linea que no sea telemetria (las `S ...` se guardan aparte), o None al agotar el tiempo."""
        fin = time.time() + timeout
        while True:
            while b"\n" in self.buf:
                texto, self.buf = self.buf.split(b"\n", 1)
                texto = texto.decode("utf-8", "replace").strip()
                if texto.startswith("S "):
                    self.telemetria.append(texto)
                elif texto:
                    return texto
            resto = fin - time.time()
            if resto <= 0:
                return None
            if select.select([self.fd], [], [], min(resto, 0.1))[0]:
                self.buf += os.read(self.fd, 4096)

    def enviar(self, texto: str) -> None:
        os.write(self.fd, (texto + "\n").encode())

    def cmd(self, texto: str, esperado: str, timeout: float = 1.0) -> str | None:
        self.enviar(texto)
        resp = self.linea(timeout)
        comprobar(f"{texto!r} -> {esperado!r}", resp is not None and resp.startswith(esperado), f"recibido {resp!r}")
        return resp


def comprobar(nombre: str, ok: bool, detalle: str = "") -> None:
    print(f"  [{'OK' if ok else 'FALLA'}] {nombre}" + ("" if ok else f"  ({detalle})"))
    if not ok:
        fallos.append(nombre)


def mantener(p: Puerto, comando: str, segundos: float) -> None:
    """Reenvia el comando cada 100 ms (mas rapido que el watchdog de 300 ms)."""
    fin = time.time() + segundos
    while time.time() < fin:
        p.enviar(comando)
        p.linea(0.1)


def main() -> int:
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    if not args:
        print(__doc__)
        return 2
    p = Puerto(args[0])
    p.reiniciar()

    print("Arranque")
    inicio = None
    for _ in range(30):
        inicio = p.linea(0.5)
        if inicio and inicio.startswith("READY"):
            break
    comprobar("banner READY con la version del protocolo", inicio == f"READY ejecutor proto={PROTO}", f"recibido {inicio!r}")

    print("Comandos basicos y errores")
    p.cmd("PING", "PONG")
    p.cmd("VER", f"VER {PROTO}")
    p.cmd("FOO", "ERR bad_cmd")
    p.cmd("DRIVE 200 0 0", "ERR bad_arg")
    p.cmd("SERVO 999", "ERR bad_arg")
    p.cmd("LED 2 0", "ERR bad_arg")
    p.cmd("BUZZ 1000 0", "ERR bad_arg")
    p.cmd("x" * 100, "ERR bad_cmd")

    print("Telemetria")
    p.telemetria.clear()
    p.linea(1.0)
    comprobar("al menos 8 lineas S en 1 s", len(p.telemetria) >= 8, f"{len(p.telemetria)} lineas")
    campos = p.telemetria[-1].split() if p.telemetria else []
    comprobar("formato S <dist_mm> <izq> <cen> <der>", len(campos) == 5 and all(c.lstrip("-").isdigit() for c in campos[1:]),
              f"ultima {p.telemetria[-1] if p.telemetria else None!r}")

    print("Actuadores (mira y escucha el coche)")
    for grados in (45, 135, 90):
        p.cmd(f"SERVO {grados}", "OK")
        time.sleep(0.6)
    for izq, der in ((1, 0), (0, 1), (1, 1), (0, 0)):
        p.cmd(f"LED {izq} {der}", "OK")
        time.sleep(0.4)
    p.cmd("BUZZ 1200 300", "OK")
    time.sleep(0.5)

    if "--motores" in sys.argv:
        print("Motores (el coche se mueve)")
        for nombre, ida, vuelta in (("adelante/atras", "DRIVE 50 0 0", "DRIVE -50 0 0"),
                                    ("lateral derecha/izquierda", "DRIVE 0 50 0", "DRIVE 0 -50 0"),
                                    ("giro horario/antihorario", "DRIVE 0 0 50", "DRIVE 0 0 -50")):
            print(f"  {nombre}")
            p.cmd(ida, "OK")
            mantener(p, ida, 0.5)
            p.cmd(vuelta, "OK")
            mantener(p, vuelta, 0.5)
            p.cmd("STOP", "OK")
            time.sleep(0.3)

        print("Parada por inactividad")
        p.cmd("DRIVE 50 0 0", "OK")
        t0 = time.time()
        evento = p.linea(1.5)
        dt = (time.time() - t0) * 1000
        comprobar("EVT wd al no recibir comandos", evento == "EVT wd", f"recibido {evento!r}")
        comprobar("la parada llega entre 250 y 600 ms", 250 <= dt <= 600, f"{dt:.0f} ms")
        p.cmd("STOP", "OK")
    else:
        print("Motores omitidos (usa --motores)")

    p.cmd("ARM", "OK")
    p.cmd("STOP", "OK")
    print()
    if fallos:
        print(f"FALLARON {len(fallos)}: " + "; ".join(fallos))
        return 1
    print("TODO OK")
    return 0


if __name__ == "__main__":
    sys.exit(main())
