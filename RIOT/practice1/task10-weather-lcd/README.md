# Task 10 — Weather station + LCD (2 points)

**Assignment:** Show BME280 or DHT11 readings on HD44780 16×2 LCD.

| Item | Value |
|------|--------|
| Board | `unwd-range-l1-r3` |
| Points | 2 |

## What the code does

| File | Role |
|------|------|
| `main.c` | Read sensor, format 2 lines, show on LCD + UART |
| `hd44780_params.h` | LCD GPIO pins (RS, EN, D4–D7) |
| `Makefile` | `SENSOR=bme` or `SENSOR=dht`, `hd44780` driver |

### LCD layout (16×2)

| Row | BME280 example | DHT11 example |
|-----|----------------|-----------------|
| 0 | `T:23.5 H:45.2` | `T:24.1 H:44.0` |
| 1 | `P:1013 mbar` | `DHT11 sensor` |

### Sensor selection

```bash
make SENSOR=bme    # default — BME280 on I2C 0x76
make SENSOR=dht    # DHT11 on UNWD_GPIO_4 (PA4)
```

**Important:** use `SENSOR=bme`, not `gme`.

## Wiring

| Component | Connection |
|-----------|------------|
| BME280 | I2C1, `0x76` |
| DHT11 | PA4 (`UNWD_GPIO_4`) if `SENSOR=dht` |
| LCD | See `hd44780_params.h` — RS PA5, EN PB8, D4–D7 on GPIO_7,16,17,26 |
| LCD RW | Tie to **GND** on module |

Many LCD modules need **5 V** — confirm your module works at 3.3 V or use level shifters.

## Build and flash

```bash
cd RIOT/practice1/task10-weather-lcd
make SENSOR=bme clean all flash-jlink term
```

## Step-by-step testing

1. Connect UMDK-THP and LCD per `hd44780_params.h`.
2. `make SENSOR=bme clean all flash-jlink term`
3. LCD: `Meteo station` / `starting...` then live T/H/P.
4. UART mirrors: `LCD: T:... | P:...`
5. Breathe on sensor or warm it — values update every 2 s.

### DHT variant

```bash
make SENSOR=dht clean all flash-jlink term
```

## Demo checklist

- [ ] Values visible on **physical LCD** (not only UART)
- [ ] Explain `hd44780_params.h` pin choices
- [ ] Optional: show `SENSOR=dht` build

## Troubleshooting

| Problem | Fix |
|---------|-----|
| Blank LCD | Contrast pot, 5 V, check EN/RS wiring |
| Compile error `SENSOR` | `make SENSOR=bme` |
| Garbled text | Wrong data pins in `hd44780_params.h` |
