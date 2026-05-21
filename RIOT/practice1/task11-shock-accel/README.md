# Task 11 — Shock / movement LED (2 points)

**Assignment:** Use accelerometer to detect movement or shock and turn on an LED.

| Item | Value |
|------|--------|
| Board | `unwd-range-l1-r3` |
| Points | 2 |
| Sensor | LSM6DS3 on I2C (`0x6A`) — UMDK-ACC |

## What the code does

| File | Role |
|------|------|
| `main.c` | Read accel, compare to baseline, drive LED |
| `Makefile` | `lsm6ds3`, `unwd-jlink.mk` |

### Algorithm

1. **Calibrate** ~1 s at rest → store baseline `bx, by, bz`.
2. Every 50 ms read `ax, ay, az`.
3. If any axis delta `|a - b| > THRESHOLD` → **motion** → LED on.
4. Else LED off.

Default `THRESHOLD=2500` (raw LSM6DS3 units). Tune:

```bash
make THRESHOLD=1500 clean all flash-jlink term
```

**Typo:** use `THRESHOLD`, not `THRESHOL`.

## Build and flash

```bash
cd RIOT/practice1/task11-shock-accel
make clean all flash-jlink term
```

## Step-by-step testing

1. Mount UMDK-ACC on Unwired I2C bus.
2. Flash and open serial — wait for `Calibration done`.
3. **Rest:** LED off, UART `idle`.
4. **Tap or shake** board → LED on, UART `MOTION detected`.
5. Hold still → LED off again.
6. If too sensitive: `make THRESHOLD=4000 ...`

## Demo checklist

- [ ] Show calibration at start
- [ ] Tap table / lift board — LED reacts
- [ ] Explain threshold vs noise

## Troubleshooting

| Problem | Fix |
|---------|-----|
| LED always on | Raise `THRESHOLD`; recalibrate on stable surface |
| LED never on | Lower `THRESHOLD`; check I2C / `0x6A` |
| `LSM6DS3 init failed` | UMDK-ACC wiring, bus 1 |
