/*
 * Practice 1, task 7: Where variables live (print addresses with %p)
 *
 * Goal: see how storage class and context (main / thread / ISR) affect addresses
 *
 * Typical STM32L1 layout (compare our UART output in the terminal):
 *   - Code (functions)     -> flash, low addresses (e.g. 0x0800xxxx)
 *   - const / rodata       -> flash (.rodata), often near code
 *   - g_auto, g_static     -> RAM .data / .bss (0x2000xxxx)
 *   - local auto in main   -> main stack (0x2000xxxx, moves per call frame)
 *   - local auto in thread -> that thread's stack (different range from main)
 *   - local static         -> RAM .bss (same address every call)
 *
 * Build / run:
 *   make BOARD=nucleo-l152re
 *   make flash term    # needs ST-Link + /dev/ttyACM* (see practice1/README)
 */

#include <stdio.h>
#include <stdint.h>

#include "board.h"
#include "periph/gpio.h"
#include "xtimer.h"
#include "thread.h"

/*
 * Global variables — lifetime = whole program
 * g_auto      -> .data (initialized)
 * g_static    -> .bss  (zero-init, file scope)
 * g_const     -> .rodata in flash (often address below RAM on Cortex-M)
 */
int g_auto = 0x1111;
static int g_static = 0x2222;
static const int g_const = 0x3333;

/* Flag: xtimer callback runs once, then main continues */
static volatile int isr_print_done;

static xtimer_t isr_timer;

/*
 * Locals inside a function:
 *   l_auto   — on the stack of whoever called print_locals (main / thread / ISR)
 *   l_static — one slot in .bss for this function, address reused each call
 *   l_sconst — often in flash like g_const
 */
static void print_locals(const char *where)
{
    int l_auto = 0xaaaa;
    static int l_static = 0xbbbb;
    static const int l_sconst = 0xcccc;

    printf("[%s] local auto       %p\n", where, (void *)&l_auto);
    printf("[%s] local static     %p\n", where, (void *)&l_static);
    printf("[%s] local static const %p\n", where, (void *)&l_sconst);
}

static void print_globals(const char *where)
{
    printf("[%s] global auto      %p\n", where, (void *)&g_auto);
    printf("[%s] global static    %p\n", where, (void *)&g_static);
    printf("[%s] global const     %p\n", where, (void *)&g_const);
}

/*
 * xtimer callback — runs in interrupt / timer context.
 * Stack pointer here is usually the ISR stack, not main's stack.
 */
static void isr_timer_cb(void *arg)
{
    (void)arg;

    if (!isr_print_done) {
        print_locals("xtimer_cb");
        isr_print_done = 1;
    }
}

#ifdef MODULE_PERIPH_GPIO_IRQ
/*
 * Optional: press Nucleo user button (BTN0) to print from GPIO IRQ handler
 */
static void gpio_cb(void *arg)
{
    (void)arg;
    print_locals("gpio_irq");
}
#endif

/*
 * Second thread — gets its own stack (array below in main)
 * "thread" locals should be at different addresses than "main" locals
 */
static void *worker(void *arg)
{
    (void)arg;

    print_locals("thread");
    print_globals("thread");
    return NULL;
}

int main(void)
{
    /* Stack buffer for worker thread — separate from main stack */
    static char stack[THREAD_STACKSIZE_DEFAULT];

    puts("Task 07: memory addresses");
    puts("Compare: flash (.rodata const), RAM (.data/.bss), stacks (locals)");

    /* --- main thread context --- */
    print_globals("main");
    print_locals("main");
    printf("[main] main()           %p\n", (void *)main);
    printf("[main] worker()         %p\n", (void *)worker);
    printf("[main] worker stack     %p\n", (void *)stack);

    thread_create(stack, sizeof(stack),
                  THREAD_PRIORITY_MAIN - 1,
                  THREAD_CREATE_STACKTEST,
                  worker, NULL, "worker");

    /* Let worker run and print before we trigger the timer */
    xtimer_msleep(50);

    /* --- timer (ISR-like) context --- */
    isr_timer.callback = isr_timer_cb;
    xtimer_set(&isr_timer, 100000);
    while (!isr_print_done) {
        xtimer_usleep(10000);
    }

#ifdef MODULE_PERIPH_GPIO_IRQ
#ifdef BTN0_PIN
    gpio_init_int(BTN0_PIN, BTN0_MODE, GPIO_FALLING, gpio_cb, NULL);
    puts("Press BTN0 for gpio_irq address sample");
#endif
#endif

    puts("Done.");
    return 0;
}
