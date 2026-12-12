# ACEBOTT QD001 V2 — custom firmware with IR control

🇪🇸 [Español](README.md) · 🇬🇧 English

Open firmware for the **ACEBOTT QD001 V2** (an ESP32 smart car with mecanum wheels). You drive it with the IR
remote that comes in the kit, including sideways movement. It exists because the factory firmware on our unit did
not move the wheels and the official code is no longer available (the kit's Dropbox link has been deleted).

> **Status: v0.1.0.** Verified on a real unit: the 4 motors, the IR receiver and the remote. Servo, ultrasonic
> sensor, line follower, buzzer and Wi-Fi control are **not** implemented yet (see [Roadmap](#roadmap)).

## IR remote control

| Key | Movement |
|---|---|
| UP / DOWN | forward / backward |
| LEFT / RIGHT | sideways (strafe, mecanum) |
| 1 / 3 | spin in place (counter-clockwise / clockwise) |
| OK | stop |

The car **stops by itself** about 300 ms after you release the key (idle stop), so if the remote loses signal it
does not keep driving.

## Verified hardware

| Part | Detail |
|---|---|
| MCU | ESP32-D0WD-V3 (rev v3.1), 4 MB flash, USB through a CH340 |
| Motors | Separate motor board, over **UART2** at 9600 8N1 (RX=GPIO16, TX=GPIO17) |
| IR receiver | **GPIO 4**, NEC protocol, address `0x00` |

The details (motor protocol, remote codes, unverified pins) are in [`docs/HARDWARE.md`](docs/HARDWARE.md), which is
written in Spanish.

## Getting started

You need [`arduino-cli`](https://arduino.github.io/arduino-cli/) and the CH340 driver if your OS does not ship it.

```bash
arduino-cli core install esp32:esp32@3.3.8
arduino-cli lib install IRremote@4.7.1

# Build and upload (the port on macOS is /dev/cu.usbserial-XXXX)
arduino-cli compile --fqbn esp32:esp32:esp32 firmware/acecar
arduino-cli upload -p /dev/cu.usbserial-1480 \
  --fqbn esp32:esp32:esp32:UploadSpeed=115200 firmware/acecar
```

- **Use `UploadSpeed=115200`.** At 460800 the CH340 fails with *Serial data stream stopped* when reading or
  writing flash.
- The board enters download mode by itself; you do not need to press BOOT.
- The car needs **the 18650 batteries inserted and the switch ON**: USB only powers the ESP32, not the motors.

## Before flashing: back up the factory firmware

```bash
scripts/backup-flash.sh /dev/cu.usbserial-1480     # saves backup/stock-flash-4MB.bin
scripts/restore-flash.sh /dev/cu.usbserial-1480    # restores it
```

The dump is **not versioned** (it can contain Wi-Fi credentials stored in NVS and it is ACEBOTT's firmware).
See [`docs/RESTAURAR-FIRMWARE.md`](docs/RESTAURAR-FIRMWARE.md) (in Spanish).

## Layout

```
firmware/
  acecar/               main firmware: IR control of the car
  hwtest_motores_ir/    hardware test: spins each wheel and counts IR edges
  irdecode/             prints the code of each remote key over serial
scripts/                flash backup/restore, serial capture, compile all sketches
docs/                   hardware, firmware restore and findings log (Spanish)
changelog.d/            changelog fragments (one per PR)
.github/                CI, PR and issue templates, CODEOWNERS, dependabot
```

## Development

The working conventions (PRs, issues, changelog, CI) are in [`AGENTS.md`](AGENTS.md), in Spanish. Summary:

- One PR = one issue; the body carries `Closes #N` (or `Refs #N` if partial).
- `main` is only changed through a PR with green CI.
- Every PR that changes `firmware/` brings a fragment in `changelog.d/`.
- Every firmware change is **tested on the car** and the PR says how.

```bash
scripts/compile-all.sh     # builds every sketch, same as CI
```

## Roadmap

Tracked in the [issues](https://github.com/estape11/acebott/issues). Pending, in rough order:

1. Verify the ultrasonic, servo, buzzer and line-follower pins on this unit.
2. Obstacle avoidance with the ultrasonic sensor.
3. Line follower.
4. Wi-Fi control (access point + web page).
5. Camera (the kit includes an ESP32-CAM module).

## Credits and licenses

- The pins and the motor board protocol were taken from
  [GregorHorvatH/esp32-car](https://github.com/GregorHorvatH/esp32-car) (**no license** declared: we only use it as
  a hardware reference and **do not copy its code**), and the IR pin was cross-checked against
  [bobbyvacco/acebott](https://github.com/bobbyvacco/acebott). Everything was later verified on the car.
- Official kit documentation: [ACEBOTT QD001](https://acebottteam.github.io/acebott-docs-master/kit/Explorer%20Series/QD001.html).
- This repository is not official and is not affiliated with ACEBOTT.
