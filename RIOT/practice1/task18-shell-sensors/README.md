# Task 18 — Shell + sensor commands (2 points)

**Assignment:** RIOT shell with at least three custom commands reading onboard sensors.

| Item | Value |
|------|--------|
| Board | `unwd-range-l1-r3` |
| Points | 2 |

## What the code does

| File | Role |
|------|------|
| `main.c` | Init sensors; `shell_run()` loop |
| `Makefile` | `shell`, `shell_commands`, `bme280_i2c`, `dht`, `opt3001` |

### Shell commands (in `main.c`)

| Command | Action |
|---------|--------|
| `bme` | Read BME280 T/H/P |
| `dht` | Read DHT11 T/H |
| `lum` | Read OPT3001 lux (`0x44` on I2C1) |
| `i2c` | Mini I2C scan on bus 1 |
| `shelp` | Lists custom sensor commands |
| `help` | RIOT built-in command list |

## Build and flash

```bash
cd RIOT/practice1/task18-shell-sensors
make clean all flash-jlink term
```

## Step-by-step testing

1. Flash board, `make term` (115200).
2. Wait for `> ` prompt or `shell: ...`
3. Type `help` — list commands.
4. Type `bme` — one line with temperature, humidity, pressure.
5. Type `dht` — temperature and humidity.
6. Type third command (e.g. `lum`) if module present.
7. Invalid command → error message (shows shell works).

## Demo checklist

- [ ] Three **custom** commands demonstrated live
- [ ] Sensors match wired UMDK modules
- [ ] Explain `shell_commands` registration in code

## Troubleshooting

| Problem | Fix |
|---------|-----|
| No prompt | Reset board; check UART; `PROGRAMMER=jlink` flash |
| `unknown command` | Typo; run `help` |
| Sensor init fail at boot | Fix I2C/GPIO before demo; command may still print error |
