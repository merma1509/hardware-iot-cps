/*
 * Practice 1, task 1: Lamp with switch (polling / IRQ+debounce / blink+long press)
 *
 * Assignment constraints:
 *   - GPIO + xtimer only (no thread_create — single main loop per mode)
 *   - LED blinks at configurable rate when enabled; button controls it
 *
 * Build (choose one mode per flash):
 *   make MODE=1 BOARD=nucleo-l152re flash term   # polling
 *   make MODE=2 BOARD=nucleo-l152re flash term   # IRQ + debounce
 *   make MODE=3 BOARD=nucleo-l152re flash term   # short/long press (default)
 *   make MODE=3 BOARD=unwd-range-l1-r3 flash term
 *
 * MODE is set via Makefile: CFLAGS += -DLAMP_MODE=$(MODE)
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include "board.h"
#include "periph/gpio.h"
#include "xtimer.h"
#include "atomic_utils.h"

#ifndef LAMP_MODE
#define LAMP_MODE 3
#endif

/* --- timing --- */
#define DEBOUNCE_US         (40000U)    /* ignore contact bounce after edge (~40 ms) */
#define LONG_PRESS_US       (800000U)   /* hold longer than this => cycle blink speed */
#define POLL_SLEEP_US       (5000U)     /* main-loop sleep in mode 1 (polling cadence) */

#define MODE_POLL           1
#define MODE_IRQ            2
#define MODE_BLINK          3

#define BLINK_FREQ_COUNT    3

/* --- pins (from board.h; works on Nucleo and Unwired) --- */
static gpio_t btn_pin;
static int btn_pressed_level;   /* GPIO level meaning "button pressed" */

/*
 * btn_event: set in timer/ISR context, cleared in main (mode 2).
 * atomic_* avoids torn reads if IRQ fires while main reads the byte.
 */
static volatile uint8_t btn_event;

/* xtimer handles: one-shot debounce after IRQ; periodic blink toggle */
static xtimer_t debounce_timer;
static xtimer_t blink_timer;

static uint8_t blink_on;        /* 1 = LED blinking via blink_timer */
static uint8_t freq_idx;        /* index into blink_half_us[] */
static uint8_t led_state;       /* last driven level (for toggle in blink_cb) */

/*
 * Half-period of square wave on LED (toggle every N us => full period 2*N).
 * Index 0 ~2 Hz, 1 ~5 Hz, 2 ~10 Hz (with default values below).
 */
static const uint32_t blink_half_us[BLINK_FREQ_COUNT] = {
    250000U,   /* 250 ms half-period */
    100000U,
    50000U,
};

static void debounce_cb(void *arg);
static void blink_cb(void *arg);
static void btn_irq(void *arg);

/* Configure LED output and button input for the selected board */
static void init_pins(void)
{
    gpio_init(LED0_PIN, GPIO_OUT);
    gpio_clear(LED0_PIN);

#ifdef UNWD_CONNECT_BTN
    /* Unwired Range: "Connect" button on PB1 */
    btn_pin = UNWD_CONNECT_BTN;
    gpio_init(btn_pin, GPIO_IN_PU);
    btn_pressed_level = UNWD_CONNECT_POL;
#else
    /* Nucleo-L152RE: blue user button, active low with pull-up */
    btn_pin = BTN0_PIN;
    gpio_init(btn_pin, BTN0_MODE);
    btn_pressed_level = 0;
#endif
}

static bool is_pressed(void)
{
    return gpio_read(btn_pin) == btn_pressed_level;
}

static void led_apply(bool on)
{
    if (on) {
        gpio_set(LED0_PIN);
    }
    else {
        gpio_clear(LED0_PIN);
    }
    led_state = on ? 1 : 0;
}

/*
 * Mode 2 — debounce timer callback (runs in interrupt context).
 * After DEBOUNCE_US, if button still down, signal main; re-enable GPIO IRQ.
 */
static void debounce_cb(void *arg)
{
    (void)arg;

    if (is_pressed()) {
        atomic_store_u8(&btn_event, 1);
    }
    gpio_irq_enable(btn_pin);
}

/*
 * Mode 2 — GPIO IRQ: disable further edges until debounce finishes
 * (assignment: debounce by turning interrupts off, then xtimer).
 */
static void btn_irq(void *arg)
{
    (void)arg;

    gpio_irq_disable(btn_pin);
    xtimer_set(&debounce_timer, DEBOUNCE_US);
}

/* Mode 1/3 — chained one-shot: each expiry toggles LED and schedules next */
static void blink_cb(void *arg)
{
    (void)arg;

    if (!blink_on) {
        return;
    }

    led_apply(!led_state);
    xtimer_set(&blink_timer, blink_half_us[freq_idx]);
}

static void start_blink_timer(void)
{
    debounce_timer.callback = debounce_cb;
    blink_timer.callback = blink_cb;
    xtimer_set(&blink_timer, blink_half_us[freq_idx]);
}

static void stop_blink_timer(void)
{
    xtimer_remove(&blink_timer);
    led_apply(false);
}

/* User action: start or stop blinking */
static void toggle_blink(void)
{
    blink_on = !blink_on;
    if (blink_on) {
        start_blink_timer();
        puts("Blink ON");
    }
    else {
        stop_blink_timer();
        puts("Blink OFF");
    }
}

/*
 * MODE 1 — Polling
 * Main loop reads the button; software debounce via xtimer_usleep.
 * No GPIO interrupts.
 */
static void run_polling(void)
{
    puts("Mode 1: polling");

    blink_on = 0;
    bool last = false;

    debounce_timer.callback = debounce_cb;
    blink_timer.callback = blink_cb;

    while (1) {
        bool now = is_pressed();
        /* Rising edge: was released, now pressed */
        if (now && !last) {
            xtimer_usleep(DEBOUNCE_US);
            if (is_pressed()) {
                toggle_blink();
                /* Wait for release so one physical press = one toggle */
                while (is_pressed()) { }
            }
        }
        last = now;
        xtimer_usleep(POLL_SLEEP_US);
    }
}

/*
 * MODE 2 — IRQ + debounce
 * Edge triggers btn_irq -> disable IRQ -> debounce timer -> debounce_cb.
 * Main only reacts to btn_event (atomic), keeps ISR short.
 */
static void run_irq(void)
{
    puts("Mode 2: IRQ + debounce");

    blink_on = 0;
    atomic_store_u8(&btn_event, 0);
    debounce_timer.callback = debounce_cb;
    blink_timer.callback = blink_cb;

#ifdef UNWD_CONNECT_BTN
    gpio_init(btn_pin, GPIO_IN_PU);
#else
    gpio_init(btn_pin, BTN0_MODE);
#endif
    gpio_init_int(btn_pin, GPIO_IN, GPIO_BOTH, btn_irq, NULL);

    while (1) {
        if (atomic_load_u8(&btn_event)) {
            atomic_store_u8(&btn_event, 0);
            toggle_blink();
        }
        xtimer_usleep(1000);
    }
}

/*
 * MODE 3 — Blink + long press (default)
 * Short press: toggle blinking on/off.
 * Long press (>= LONG_PRESS_US): cycle freq_idx (2 / 5 / 10 Hz table).
 * Still polling-only for the button (no IRQ in this mode).
 */
static void run_blink(void)
{
    puts("Mode 3: short=toggle blink, long=cycle frequency");

    blink_on = 0;
    freq_idx = 0;
    debounce_timer.callback = debounce_cb;
    blink_timer.callback = blink_cb;

    bool down = false;
    uint32_t down_start = 0;

    while (1) {
        bool pressed = is_pressed();

        if (pressed && !down) {
            down = true;
            down_start = xtimer_now_usec();
        }
        else if (!pressed && down) {
            uint32_t dur = xtimer_now_usec() - down_start;
            down = false;

            if (dur >= LONG_PRESS_US) {
                freq_idx = (freq_idx + 1) % BLINK_FREQ_COUNT;
                printf("Freq index %u (%lu us half-period)\n",
                       freq_idx, (unsigned long)blink_half_us[freq_idx]);
                if (blink_on) {
                    stop_blink_timer();
                    start_blink_timer();
                }
            }
            else if (dur > DEBOUNCE_US) {
                toggle_blink();
            }
        }

        xtimer_usleep(5000);
    }
}

int main(void)
{
    init_pins();

    printf("Task 01 lamp — MODE=%d (make MODE=1|2|3)\n", LAMP_MODE);

    switch (LAMP_MODE) {
    case MODE_POLL:
        run_polling();
        break;
    case MODE_IRQ:
        run_irq();
        break;
    default:
        run_blink();
        break;
    }

    return 0;
}
