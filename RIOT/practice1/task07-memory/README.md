# Task 07/08 — Memory addresses (1 point)

**Assignment:** Show where variables live in memory (`%p`), for globals, locals, `static`, `const`, thread, and timer callback.

| Item | Value |
|------|--------|
| Board | `nucleo-l152re` |
| Points | 1 |

## What the code does

| File | Role |
|------|------|
| `main.c` | Prints addresses from different contexts |
| `Makefile` | `xtimer`, optional `periph_gpio_irq` for BTN0 demo |

### Variables printed

| Symbol | Storage (typical) |
|--------|-------------------|
| `g_auto` | RAM `.data` |
| `g_static` | RAM `.bss` |
| `g_const` | Flash `.rodata` |
| Local `auto` in `main` | Stack |
| Local `static` in function | RAM `.bss` (fixed address, reused) |
| Same in `worker` thread | That thread’s stack |
| Same in `xtimer_cb` | ISR / timer stack |

### Flow

1. `main()` prints globals and locals.
2. Creates `worker` thread → prints again (stack addresses differ from `main`).
3. `xtimer` one-shot fires `isr_timer_cb` → prints locals from timer context.
4. Optional: press `BTN0` for `gpio_irq` sample.

## Build and flash

```bash
cd RIOT/practice1/task07-memory
make BOARD=nucleo-l152re clean all flash term
```

## Step-by-step testing

1. Connect Nucleo USB (ST-Link + virtual COM).
2. `make clean all flash term` (115200 baud).
3. Copy UART output — compare addresses:
   - `global const` often `0x08xxxxxx` (flash)
   - `global auto/static` often `0x200xxxxx` (RAM)
   - `local auto` in `main` vs `thread` — different stack regions
4. Optional: press blue button for extra `gpio_irq` lines.
5. Program prints `Done.` and stops updating (no infinite loop after calibration timer).

## What to say at demo

- **Stack:** local variables — addresses change per thread / call frame.
- **`.bss` / `.data`:** globals — fixed RAM addresses.
- **`const`:** often in flash, not RAM.
- **Functions** `main`, `worker` — code in flash (`0x08...`).

## Troubleshooting

| Problem | Fix |
|---------|-----|
| No serial | `ls /dev/ttyACM*`, `make term PORT=...` |
| All addresses look the same | Re-flash; read labels `[main]`, `[thread]`, `[xtimer_cb]` |
