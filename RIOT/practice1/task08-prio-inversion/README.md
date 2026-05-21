# Task 08/09 — Priority inversion (1 point)

**Assignment:** Demonstrate priority inversion and mutex priority inheritance (from `tests/thread_priority_inversion`).

| Item | Value |
|------|--------|
| Board | `nucleo-l152re` |
| Points | 1 |

## What the code does

Three threads:

| Thread | Priority | Role |
|--------|----------|------|
| **low** | lowest | Locks mutex first, runs “work”, starts mid/high |
| **mid** | middle | Busy loop (no mutex) — can preempt low while low holds mutex |
| **high** | highest | Waits for same mutex → inversion if inheritance off |

**Without inheritance:** run order often `lmh` (mid runs before high gets mutex).

**With inheritance:** run order `lhm` → `TEST PASSED`.

### Makefile

```makefile
ENABLE_INHERITANCE=0   # show inversion
ENABLE_INHERITANCE=1   # inheritance on (default)
```

## Build and flash

```bash
cd RIOT/practice1/task08-prio-inversion

make ENABLE_INHERITANCE=0 clean all flash term
# reset board, then:
make ENABLE_INHERITANCE=1 clean all flash term
```

## Step-by-step testing

### A — Without inheritance

1. `make ENABLE_INHERITANCE=0 clean all flash term`
2. Wait ~5–10 s for threads to finish.
3. UART should show `Run order: "lmh"` and `Priority inversion occurred`.

### B — With inheritance

1. `make ENABLE_INHERITANCE=1 clean all flash term`
2. UART should show `Run order: "lhm"` and `TEST PASSED`.

### Oral exam (drawbacks of inheritance)

- Boosts low thread priority — can starve unrelated medium threads.
- Does not fix deadlock.
- More RTOS complexity.

## Demo checklist

- [ ] Show both builds side by side
- [ ] Explain `lmh` vs `lhm` using thread names in log
- [ ] Mention `core_mutex_priority_inheritance` module

## Troubleshooting

| Problem | Fix |
|---------|-----|
| Wrong order / `BUG` | Rebuild with clean; wait for full output |
| Output too fast | `FANCY=1` adds delays (default on) |
