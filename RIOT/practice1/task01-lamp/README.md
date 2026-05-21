# Task 01 — Lamp with switch

**Assignment:** GPIO + timer only (no extra threads). Button controls LED blinking; three demo modes.


| Item   | Value                                 |
| ------ | ------------------------------------- |
| Board  | `nucleo-l152re` or `unwd-range-l1-r3` |
| Points | 1                                     |


## What the code does


| File       | Role                                                         |
| ---------- | ------------------------------------------------------------ |
| `main.c`   | One `main()` loop; modes selected at compile time via `MODE` |
| `Makefile` | `MODE=1                                                      |


### Mode 1 — Polling (`MODE=1`)

- `main()` reads the button in a loop (`gpio_read`).
- On press (with `xtimer_usleep` debounce), toggles **blink on/off**.
- `xtimer` periodically toggles the LED while blinking.

### Mode 2 — IRQ + debounce (`MODE=2`)

- Button edge → `btn_irq()` → **disable GPIO IRQ** → start debounce timer.
- After 40 ms, `debounce_cb()` checks button still pressed, sets `btn_event` (atomic), **re-enables IRQ**.
- `main()` sees `btn_event` and toggles blink (ISR stays short).

### Mode 3 — Blink + long press (`MODE=3`, default)

- **Short press:** toggle blinking on/off.
- **Long press** (~800 ms): cycle frequency (2 / 5 / 10 Hz half-period).

### Pins

- **Nucleo:** `BTN0_PIN`, `LED0_PIN` from `board.h`
- **Unwired:** `UNWD_CONNECT_BTN` (PB1), `LED0_PIN` (PB0)

## Build and flash

```bash
cd RIOT/practice1/task01-lamp

# Nucleo (home)
make BOARD=nucleo-l152re MODE=1 clean all flash term
make BOARD=nucleo-l152re MODE=2 clean all flash term
make BOARD=nucleo-l152re MODE=3 clean all flash term

# Unwired (lab) — same modes
make BOARD=unwd-range-l1-r3 MODE=3 clean all flash-jlink term
```

## Step-by-step testing

### Mode 1

1. Build with `MODE=1`, flash, open serial (`make term`).
2. Press user button once → UART: `Blink ON`, LED blinks.
3. Press again → `Blink OFF`, LED steady off.

### Mode 2

1. Build with `MODE=2`, flash, serial.
2. Press button → `Blink ON` / `Blink OFF` (same as mode 1, but uses IRQ path).
3. Explain: IRQ disabled during debounce; `atomic_utils` on `btn_event`.

### Mode 3

1. Build with `MODE=3`, flash, serial.
2. Short press → toggle blink.
3. Hold button ~1 s, release → UART prints new frequency index; if blinking, rate changes.

## Demo checklist (instructor)

- Show all three builds (`MODE=1`, `2`, `3`) or explain compile-time switch
- Mode 2: explain debounce without extra threads
- LED blinks at different rates in mode 3

## Troubleshooting


| Problem                 | Fix                                              |
| ----------------------- | ------------------------------------------------ |
| LED always on/off       | Wrong board / wrong `MODE` rebuild               |
| Double trigger on press | Increase `DEBOUNCE_US` in `main.c`               |
| WSL flash fails         | Nucleo: ST-Link + `usbipd`; see `../FLASHING.md` |


