# Practice 1 Validation Matrix

Use this checklist to build and validate each RIOT practice application without changing upstream RIOT OS code.

## General workflow

Run commands from the task directory unless noted otherwise.

```bash
make clean all
make flash term
```

For `unwd-range-l1-r3`, the lab apps include `../unwd-jlink.mk` so `make flash` should use J-Link. If needed, use `make flash-jlink` explicitly.

## Task matrix

| Task | Default board | Main modules/peripherals | Build command | Expected runtime behavior | Hardware assumptions |
| --- | --- | --- | --- | --- | --- |
| `task01-lamp` | `nucleo-l152re` | GPIO, GPIO IRQ, `xtimer`, atomics | `make MODE=3 clean all` | UART prints selected mode; button toggles LED blink; long press cycles blink speed in mode 3. | Nucleo BTN0/LED0, or Unwired connect button when built for `unwd-range-l1-r3`. |
| `task07-memory` | `nucleo-l152re` | GPIO IRQ, `xtimer`, threads | `make clean all` | Prints addresses for globals, locals, functions, thread stack, and timer callback context. | Nucleo recommended; optional BTN0 IRQ sample. |
| `task08-prio-inversion` | `nucleo-l152re` | RIOT threads, mutexes, optional priority inheritance | `make ENABLE_INHERITANCE=1 clean all` | Prints thread run order; `lhm` indicates priority inheritance path, `lmh` demonstrates inversion. | No external hardware required beyond serial output. |
| `task09-bme-dht` | `unwd-range-l1-r3` | I2C, BME280, DHT11, `xtimer` | `make clean all` | Periodically prints BME280 and DHT11 temperature/humidity comparison plus BME pressure. | BME280 on I2C1 `0x76`; DHT11 data on `UNWD_GPIO_4`. This is an alternate/duplicate of task 14 unless required separately. |
| `task10-weather-lcd` | `unwd-range-l1-r3` | HD44780 LCD, GPIO, I2C, BME280 or DHT11 | `make SENSOR=bme clean all` or `make SENSOR=dht clean all` | Displays weather values on 16x2 LCD and echoes lines on UART. | LCD pins match `hd44780_params.h`; BME280 on I2C1 `0x76` or DHT11 on `UNWD_GPIO_4`. |
| `task11-shock-accel` | `unwd-range-l1-r3` | LSM6DS3, GPIO, I2C, `xtimer` | `make THRESHOLD=2500 clean all` | Calibrates at rest, turns LED on when acceleration delta exceeds threshold. | LSM6DS3/UMDK-ACC on I2C1 `0x6A`; keep board still during calibration. |
| `task12-rotation-count` | `unwd-range-l1-r3` | LSM6DS3, GPIO, I2C, `xtimer` | `make MIN_MAG=400 clean all` | Calibrates reference vector, increments flip count when orientation crosses opposite hemisphere. | LSM6DS3/UMDK-ACC on I2C1 `0x6A`; flip board roughly 180 degrees. |
| `task14-bme-dht` | `unwd-range-l1-r3` | I2C, BME280, DHT11, `xtimer` | `make clean all` | Periodically prints BME280 and DHT11 comparison values. | BME280 on I2C1 `0x76`; DHT11 data on `UNWD_GPIO_4`. |
| `task18-shell-sensors` | `unwd-range-l1-r3` | Shell, I2C, BME280, DHT11, OPT3001 | `make clean all` | Starts shell with `bme`, `dht`, `lum`, `i2c`, and `shelp` commands. | BME280 `0x76`, OPT3001 `0x44` on I2C1; DHT11 on `UNWD_GPIO_4`. |
| `task19-i2c-scan` | `unwd-range-l1-r3` | I2C, UART stdio | `make clean all` | Prints all responding 7-bit I2C addresses on I2C1. | UMDK modules connected to I2C1; expected devices may include `0x44`, `0x6a`, `0x76`. |

## Representative build checks

Recommended smoke builds after source changes:

```bash
cd task01-lamp && make MODE=3 clean all
cd ../task14-bme-dht && make clean all
cd ../task19-i2c-scan && make clean all
```

These validate both Nucleo-style GPIO code and Unwired sensor/I2C code paths. Build success does not prove hardware wiring, sensor address, or flashing correctness.

## Common failure points

- Native Windows `make` may fail for RIOT; use Linux or WSL when possible.
- WSL cannot access USB devices until they are attached with `usbipd` from Windows.
- Unwired boards should flash through SEGGER J-Link, not OpenOCD.
- DHT11 timing is sensitive; avoid reading it faster than about once per second.
- LCD failures are often wiring or voltage related; verify `hd44780_params.h` against the actual bench wiring.
