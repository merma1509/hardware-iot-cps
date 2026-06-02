/*
 * Practice 1, task 8: Priority inversion (from tests/thread_priority_inversion).
 * Build with ENABLE_INHERITANCE=0 or 1.
 */

#include <string.h>

#include "board.h"
#include "fmt.h"
#include "irq.h"
#include "mutex.h"
#include "thread.h"
#include "macros/units.h"

#ifndef FANCY
#define FANCY 1
#endif

#ifndef ENABLE_INHERITANCE
#define ENABLE_INHERITANCE 1
#endif

#ifndef CLOCK_CORECLOCK
#define CLOCK_CORECLOCK GHZ(1)
#endif

static mutex_t mtx_res = MUTEX_INIT;
static mutex_t mtx_start_low = MUTEX_INIT_LOCKED;
static mutex_t mtx_start_mid = MUTEX_INIT_LOCKED;
static mutex_t mtx_start_high = MUTEX_INIT_LOCKED;

static char stack_high[THREAD_STACKSIZE_SMALL];
static char stack_mid[THREAD_STACKSIZE_SMALL];
static char stack_low[THREAD_STACKSIZE_SMALL];

static char run_order[16] = "";
static size_t run_order_pos = 0;

static void busy_delay(void)
{
    for (volatile uint32_t i = 0; i < CLOCK_CORECLOCK / 20; i++) { }
}

static void record_thread_started(const char *priority)
{
    print_str(priority);
    print_str(" priority thread (pid = ");
    print_u32_dec(thread_getpid());
    print_str(", prio = ");
    print_u32_dec(thread_get_active()->priority);
    print_str(") has started\n");
}

static void record_thread_working(const char *priority)
{
    print_str(priority);
    print_str(" priority thread started to work on its task\n");

    unsigned irq_state = irq_disable();
    run_order[run_order_pos++] = priority[0];
    irq_restore(irq_state);
}

static void record_thread_done(const char *priority)
{
    print_str(priority);
    print_str(" priority thread is done\n");
}

static void *low_handler(void *arg)
{
    (void)arg;
    mutex_lock(&mtx_start_low);
    record_thread_started("low");

    mutex_lock(&mtx_res);
    record_thread_working("low");

    mutex_unlock(&mtx_start_high);
    mutex_unlock(&mtx_start_mid);

    record_thread_done("low");
    mutex_unlock(&mtx_res);

    return NULL;
}

static void *mid_handler(void *arg)
{
    (void)arg;
    mutex_lock(&mtx_start_mid);
    record_thread_started("mid");

    record_thread_working("mid");
    if (FANCY) {
        busy_delay();
        print_str("    ... mid task running (no mutex) ...\n");
        busy_delay();
    }

    record_thread_done("mid");
    return NULL;
}

static void *high_handler(void *arg)
{
    (void)arg;
    mutex_lock(&mtx_start_high);
    record_thread_started("high");

    mutex_lock(&mtx_res);
    record_thread_working("high");
    record_thread_done("high");
    mutex_unlock(&mtx_res);

    return NULL;
}

int main(void)
{
    print_str("Task 08: priority inversion test\n");
    print_str("ENABLE_INHERITANCE=");
#if ENABLE_INHERITANCE
    print_str("1\n");
#else
    print_str("0\n");
#endif

    thread_create(stack_low, sizeof(stack_low),
                  THREAD_PRIORITY_MAIN - 1, THREAD_CREATE_STACKTEST,
                  low_handler, NULL, "low");

    thread_create(stack_mid, sizeof(stack_mid),
                  THREAD_PRIORITY_MAIN - 2, THREAD_CREATE_STACKTEST,
                  mid_handler, NULL, "mid");

    thread_create(stack_high, sizeof(stack_high),
                  THREAD_PRIORITY_MAIN - 3, THREAD_CREATE_STACKTEST,
                  high_handler, NULL, "high");

    mutex_unlock(&mtx_start_low);

    print_str("Run order: \"");
    print_str(run_order);
    print_str("\"\n");

    if (strcmp("lhm", run_order) == 0) {
        print_str("TEST PASSED (expected order with inheritance)\n");
        return 0;
    }
    if (strcmp("lmh", run_order) == 0) {
        print_str("=> Priority inversion occurred (typical without inheritance)\n");
        return 0;
    }

    print_str("Unexpected order — check build flags\n");
    return 1;
}
