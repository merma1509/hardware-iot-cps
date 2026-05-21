# Task 12 — Rotation / flip counter (3 points)

**Assignment:** Count how many times the accelerometer vector “flips” (hemisphere changes) — e.g. device rotated 180°.

| Item | Value |
|------|--------|
| Board | `unwd-range-l1-r3` |
| Points | 3 |
| Sensor | LSM6DS3 (`0x6A`) |

## What the code does

| File | Role |
|------|------|
| `main.c` | Reference vector at rest; count sign changes of dot product |
| `Makefile` | `lsm6ds3`, `unwd-jlink.mk` |

### Algorithm

1. At start, read accel at rest → **reference** `ref = (rx, ry, rz)`.
2. Each 100 ms: `dot = ref·a` (dot product).
3. If `dot` changes sign vs previous sample → **flip** → increment `flip_count`.
4. **Debounce** 250 ms between counted flips (avoid bounce).
5. UART prints count; LED short pulse on each flip.

### Interpretation

- Rotating board so gravity vector points opposite way → one flip.
- Slow 360° spin may count multiple flips if axis crosses zero repeatedly.

## Build and flash

```bash
cd RIOT/practice1/task12-rotation-count
make clean all flash-jlink term
```

## Step-by-step testing

1. Flash, serial open — `Reference vector: ...`
2. Leave board flat → `flip_count=0`
3. **Flip board 180°** (one axis) → count +1, LED blip
4. Flip back → count +2
5. Rotate slowly — explain when multiple counts happen

## Demo checklist

- [ ] Explain dot product sign = hemisphere change
- [ ] Show monotonic `flip_count` on UART
- [ ] Debounce prevents double-count on one motion

## Troubleshooting

| Problem | Fix |
|---------|-----|
| Counts while still | Vibration — hold still longer at start |
| No counts on flip | Flip faster / clearer 180°; check accel init |
| Too many counts | Increase debounce in `main.c` |
