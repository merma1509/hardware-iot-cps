/*
 * Practice 1, task 19: Print 7-bit addresses of I2C devices on bus 1.
 */

#include <stdio.h>
#include <stdint.h>

#include "periph/i2c.h"

#define I2C_BUS     I2C_DEV(1)

static int is_reserved(uint8_t addr)
{
    return (addr < 0x08) || (addr > 0x77);
}

static int probe(i2c_t bus, uint8_t addr)
{
    uint8_t dummy;

    return i2c_read_byte(bus, addr, 0, &dummy, 0);
}

int main(void)
{
    unsigned found = 0;

    puts("Task 19: I2C scan on I2C_DEV(1)");

    if (i2c_init(I2C_BUS) < 0) {
        puts("i2c_init failed");
        return 1;
    }

    i2c_acquire(I2C_BUS);
    puts("Devices (7-bit addr):");

    for (uint8_t addr = 0x03; addr <= 0x77; addr++) {
        if (is_reserved(addr)) {
            continue;
        }
        if (probe(I2C_BUS, addr) == 0) {
            printf("  0x%02x\n", addr);
            found++;
        }
    }

    i2c_release(I2C_BUS);

    if (found == 0) {
        puts("  (none — check UMDK modules and wiring)");
    }
    else {
        printf("Total: %u device(s)\n", found);
    }

    return 0;
}
