# Practice 1

Individual RIOT applications for MIEM IoT/CPS practice (pack 1, no radio).
**Total: 10 points** — tasks 1, 8, 9, 14, 18, 19.


| Folder                                          | Task                               | Default board      | Docs                                      |
| ----------------------------------------------- | ---------------------------------- | ------------------ | ----------------------------------------- |
| [task01-lamp](task01-lamp/)                     | Lamp + switch (poll / IRQ / blink) | `nucleo-l152re`    | [README](task01-lamp/README.md)           |
| [task07-memory](task07-memory/)                 | Memory address layout              | `nucleo-l152re`    | [README](task07-memory/README.md)         |
| [task08-prio-inversion](task08-prio-inversion/) | Priority inversion + inheritance   | `nucleo-l152re`    | [README](task08-prio-inversion/README.md) |
| [task09-bme-dht](task09-bme-dht/)               | BME280 vs DHT11 (alt. folder)      | `unwd-range-l1-r3` | [README](task09-bme-dht/README.md)        |
| [task14-bme-dht](task14-bme-dht/)               | BME280 vs DHT11                    | `unwd-range-l1-r3` | [README](task14-bme-dht/README.md)        |
| [task10-weather-lcd](task10-weather-lcd/)       | Weather station on HD44780 LCD     | `unwd-range-l1-r3` | [README](task10-weather-lcd/README.md)    |
| [task11-shock-accel](task11-shock-accel/)       | Shock/movement (LSM6DS3 → LED)     | `unwd-range-l1-r3` | [README](task11-shock-accel/README.md)    |
| [task12-rotation-count](task12-rotation-count/) | Accel vector flip counter          | `unwd-range-l1-r3` | [README](task12-rotation-count/README.md) |
| [task18-shell-sensors](task18-shell-sensors/)   | Shell + sensor commands            | `unwd-range-l1-r3` | [README](task18-shell-sensors/README.md)  |
| [task19-i2c-scan](task19-i2c-scan/)             | I2C bus scan                       | `unwd-range-l1-r3` | [README](task19-i2c-scan/README.md)       |


Each task folder has a **README.md** with code explanation and step-by-step build/flash/test instructions. Demo each task on hardware with this repo on MIEM GitLab.

## Prerequisites

- RIOT toolchain (arm-none-eabi-gcc, OpenOCD)
- USB serial (115200 baud on Unwired)
- **Build on Linux or WSL** — native Windows `make` often fails (RIOT needs Unix `pwd` and paths)

## WSL2: USB not visible (`open failed`, no `/dev/ttyACM`*)

WSL does **not** see USB devices until you attach them from Windows.

1. **On Windows (PowerShell as Administrator)** — install [usbipd-win](https://github.com/dorssel/usbipd-win), then:
  ```powershell
   usbipd list
   usbipd bind --busid <BUSID>    # once per device
   usbipd attach --busid <BUSID> --wsl
  ```
   Pick the ST-Link / STM32 entry (often “STMicroelectronics STLink”).
2. **In WSL** — confirm the board appears:
  ```bash
   lsusb | grep -i stm
   ls /dev/ttyACM* /dev/ttyUSB* 2>/dev/null
  ```
3. **OpenOCD permissions** (if `open failed` persists but `lsusb` works):
  ```bash
   sudo apt install openocd
   sudo usermod -aG plugdev $USER   # re-login WSL
   # or one-off: sudo make flash
  ```
4. **Serial terminal** — use the port that exists, e.g. `make term PORT=/dev/ttyACM0`.
  Install `pyudev` for `make list-ttys` via apt (not pip):
5. **Alternative** — build in WSL (`make all`), flash from **STM32CubeProgrammer** on Windows, serial with **PuTTY** / **Tera Term** on the COM port shown in Device Manager (e.g. `COM3`).

## Build and flash

From any task directory:

```bash
# Home (Nucleo)
make BOARD=nucleo-l152re clean all
make BOARD=nucleo-l152re flash term

# Lab (Unwired Range L1 R3 + UMDK on I2C1) — use J-Link, not OpenOCD
make BOARD=unwd-range-l1-r3 clean all
make BOARD=unwd-range-l1-r3 flash term
# (task14/18/19 Makefiles set PROGRAMMER=jlink; or pass explicitly:)
# make PROGRAMMER=jlink flash
```

Unwired boards still load OpenOCD from `boards/common/unwd` — lab apps include `[unwd-jlink.mk](unwd-jlink.mk)` after `Makefile.include` so `make flash` uses **J-Link** (`jlink.sh`), not `openocd.sh`.

```bash
make clean all
make flash-jlink             # preferred — forces J-Link (see FLASHING.md)
make term PORT=/dev/ttyACM0
```

If you still see `openocd.sh flash`, sync `practice1/unwd-jlink.mk` and ensure the second line exists in the app `Makefile`:

```makefile
include $(CURDIR)/../unwd-jlink.mk
```

Install [SEGGER J-Link](https://www.segger.com/downloads/jlink/) (`JLinkExe` in PATH). Attach USB with `usbipd attach` in WSL. Typo: `**SENSOR=bme**`, not `gme`.

## Task 01 — demo modes

At boot, press **1**, **2**, or **3** within 3 seconds (or default mode 3):

1. **Polling** — button debounced in main loop; toggles LED blink on/off.
2. **IRQ** — GPIO interrupt + `xtimer` debounce (IRQ disabled during debounce).
3. **Blink** — short press toggles blink; long press (~800 ms) cycles 2 / 5 / 10 Hz.

Also builds on `unwd-range-l1-r3` (`UNWD_CONNECT_BTN` = PB1).

## Task 12 — rotation / flip counter (3 pts)

Count how many times the gravity vector flips (~180°) using LSM6DS3:

```bash
cd practice1/task12-rotation-count
make clean all flash term
```

Calibrate at rest, then rotate or flip the board; each hemisphere change increments `Flip #N`. Short LED blink per flip.

## Task 11 — shock / movement (2 pts)

LSM6DS3 on UMDK-ACC (I2C1, `0x6A`). LED on when acceleration delta exceeds `THRESHOLD`:

```bash
cd practice1/task11-shock-accel
make clean all flash term
make THRESHOLD=3000 flash    # less sensitive (higher value)
```

Keep the board still during startup calibration.

## Task 10 — weather station + LCD (2 pts)

HD44780 16×2 (4-bit GPIO). Default sensor **BME280**; optional **DHT11**:

```bash
cd practice1/task10-weather-lcd
make SENSOR=bme PROGRAMMER=jlink flash term
# or: make SENSOR=dht PROGRAMMER=jlink flash term
```

- **BME280**: I2C1 `0x76` (UMDK-THP)
- **DHT11**: `UNWD_GPIO_4` (PA4) when `SENSOR=dht`
- **LCD pins**: edit [task10-weather-lcd/hd44780_params.h](task10-weather-lcd/hd44780_params.h) (default RS/EN/D4–D7 on `UNWD_GPIO_5`…`26`). RW on module → GND. Many modules need **5 V** — check your LCD datasheet.

## Task 14 / 18 — wiring (lab)

- **BME280** (UMDK-THP): I2C1, address `0x76` (same as [examples-miem/sensors](../examples-miem/sensors/)).
- **DHT11**: one-wire data on `**UNWD_GPIO_4` (PA4)** — change in `main.c` if your bench uses another pin.
- **OPT3001** (task 18 only): I2C1, address `0x44`.

## Task 08 — priority inheritance A/B

See [task08-prio-inversion/README.md](task08-prio-inversion/README.md).

```bash
cd practice1/task08-prio-inversion
# Without inheritance (expect "lmh" / inversion message)
make ENABLE_INHERITANCE=0 clean all term

# With inheritance (expect "lhm" / TEST PASSED)
make ENABLE_INHERITANCE=1 clean all term
```

## Task 18 — shell commands

After `make flash term`: `help`, `bme`, `dht`, `lum`, `i2c`.

## GitLab submission checklist

- Fork / copy of RIOT with `practice1/` pushed to [https://git.miem.hse.ru](https://git.miem.hse.ru)
- Task 1: show modes 1–3 on Nucleo or Unwired
- Task 7 (memory): explain flash vs RAM vs stack from printed addresses
- Task 8 (prio): run with `ENABLE_INHERITANCE=0` then `1`; explain inheritance drawbacks
- Task 14: side-by-side BME280 and DHT11 readings
- Task 18: run custom shell commands
- Task 19: list I2C devices (BME `0x76`, OPT `0x44`, …)

## Drawbacks of mutex priority inheritance (task 9 oral)

- Boosts low-priority lock holder — can starve unrelated medium-priority threads.
- Does not prevent deadlock (circular wait).
- Chained locks can propagate boosts; overhead and complexity in RTOS.

