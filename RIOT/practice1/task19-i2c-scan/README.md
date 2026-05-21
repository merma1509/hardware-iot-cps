# Task 19 — I2C bus scan (2 points)

**Assignment:** Scan I2C addresses and print which devices respond.

| Item | Value |
|------|--------|
| Board | `unwd-range-l1-r3` |
| Points | 2 |

## What the code does

| File | Role |
|------|------|
| `main.c` | Loop addresses `0x03`–`0x77` on `I2C_DEV(1)` |
| `Makefile` | `periph_i2c`, `unwd-jlink.mk` |

### Algorithm

For each 7-bit address:

1. `i2c_acquire(bus)`
2. `i2c_read_byte(bus, addr, reg, &dummy)` or write probe
3. If ACK → print `Found device at 0xXX`
4. `i2c_release(bus)`

Expected addresses (with typical UMDK stack):

| Address | Device |
|---------|--------|
| `0x76` | BME280 |
| `0x6A` | LSM6DS3 |
| `0x39` | TSL2561 (if present) |

Your scan list depends on which modules are plugged in.

## Build and flash

```bash
cd RIOT/practice1/task19-i2c-scan
make clean all flash-jlink term
```

## Step-by-step testing

1. Connect one or more I2C UMDK modules.
2. Flash, open serial.
3. Wait for scan to finish (few seconds).
4. Note printed addresses — match datasheet / `board.h` / examples.
5. Unplug a module, re-flash or reset, scan again — address should disappear.

## Demo checklist

- [ ] Show full address range header in UART
- [ ] Explain 7-bit vs 8-bit write address (`0x76` vs `0xEC`)
- [ ] Compare scan with task 09/11 sensor addresses

## Troubleshooting

| Problem | Fix |
|---------|-----|
| No devices found | I2C SDA/SCL, pull-ups, module power |
| Wrong bus | Code uses `I2C_DEV(1)` — check `periph_conf.h` |
| Hang on scan | Short on I2C bus |
