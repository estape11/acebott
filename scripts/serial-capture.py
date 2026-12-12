#!/usr/bin/env python3
"""Captura la salida serie del ESP32 durante N segundos.

Uso: scripts/serial-capture.py <puerto> [segundos=30] [--reset]

--reset reinicia la placa por RTS al abrir el puerto. Sin él, un sketch que imprime
solo en setup() parece mudo: su mensaje de arranque salió antes de abrir el puerto.
"""
import os
import select
import sys
import termios
import fcntl
import struct
import time

BAUD = termios.B115200


def main() -> int:
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    reset = "--reset" in sys.argv
    if not args:
        print(__doc__)
        return 2
    port = args[0]
    seconds = float(args[1]) if len(args) > 1 else 30.0

    fd = os.open(port, os.O_RDWR | os.O_NOCTTY | os.O_NONBLOCK)
    attrs = termios.tcgetattr(fd)
    attrs[4] = attrs[5] = BAUD
    termios.tcsetattr(fd, termios.TCSANOW, attrs)

    if reset:
        # DTR bajo y pulso en RTS: reinicia el ESP32 sin entrar en modo descarga.
        fcntl.ioctl(fd, termios.TIOCMBIC, struct.pack("I", termios.TIOCM_DTR))
        fcntl.ioctl(fd, termios.TIOCMBIS, struct.pack("I", termios.TIOCM_RTS))
        time.sleep(0.2)
        fcntl.ioctl(fd, termios.TIOCMBIC, struct.pack("I", termios.TIOCM_RTS))

    end = time.time() + seconds
    while time.time() < end:
        ready, _, _ = select.select([fd], [], [], 0.5)
        if ready:
            sys.stdout.write(os.read(fd, 4096).decode("utf-8", "replace"))
            sys.stdout.flush()
    os.close(fd)
    return 0


if __name__ == "__main__":
    sys.exit(main())
