# Task 09/14 — BME280 vs DHT11 (1 point)

**Assignment:** Connect BME280 and DHT11 together; compare temperature and humidity readings.

| Item | Value |
|------|--------|
| Board | `unwd-range-l1-r3` |
| Points | 1 |

## What the code does

| File | Role |
|------|------|
| `main.c` | Init both sensors; print side-by-side every 2 s |
| `Makefile` | `bme280_i2c`, `dht`, `unwd-jlink.mk` |

### Sensors

| Sensor | Bus | Address / pin |
|--------|-----|----------------|
| BME280 (UMDK-THP) | I2C1 | `0x76` |
| DHT11 | GPIO | `UNWD_GPIO_4` (PA4) |

### Output

```
BME: T=23.50 C  H=45.20 %  P=1013 mbar | DHT: T=24.1 C  H=44.0 %
  delta T ~ +0.5 C, delta H ~ +1.2 % (informative only)
```

- **Pressure** only from BME280 (DHT11 has no pressure).
- **Delta** lines align units (BME centi-, DHT deci-) — not a pass/fail test.

## Build and flash

```bash
cd RIOT/practice1/task09-bme-dht
# or task14-bme-dht (same application name may differ)

make clean all flash-jlink term
```

Ensure `Makefile` ends with:

```makefile
include $(CURDIR)/../unwd-jlink.mk
```

## Step-by-step testing

1. Wire UMDK-THP (I2C) and DHT11 (data on PA4 unless your bench differs).
2. `usbipd attach` in WSL; check `ls /dev/ttyACM*`.
3. `make clean all flash-jlink term`
4. UART: `BME280 OK`, `DHT11 OK`
5. Read lines every 2 s — compare T and H verbally.
6. Tap/warm sensor — values should change slowly (DHT max ~1 Hz).

## Demo checklist

- [ ] Both sensors init OK
- [ ] Explain why BME and DHT differ slightly
- [ ] Show pressure line from BME only

## Troubleshooting

| Problem | Fix |
|---------|-----|
| `BME280 init failed` | I2C wiring, module on bus 1 |
| `DHT11 init failed` | Check `DHT_GPIO_PIN` in `main.c` |
| `openocd` on flash | Use `make flash-jlink`; sync `unwd-jlink.mk` |
| `DHT: read error` | Wiring, 3.3 V, wait 2 s between reads |
