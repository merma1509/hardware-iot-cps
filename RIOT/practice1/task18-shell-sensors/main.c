/*
 * Practice 1, task 18: Shell with custom sensor commands.
 */

#include <stdio.h>
#include <stdlib.h>

#include "shell.h"
#include "xtimer.h"
#include "periph/i2c.h"
#include "bmx280.h"
#include "dht.h"
#include "opt3001.h"
#include "board.h"

#define I2C_BUS         I2C_DEV(1)
#define BME_ADDR        0x76
#define DHT_GPIO_PIN    UNWD_GPIO_4

static bmx280_t bme;
static const bmx280_params_t bme_params = {
    .i2c_dev = I2C_BUS,
    .i2c_addr = BME_ADDR,
    .t_sb = BMX280_SB_0_5,
    .filter = BMX280_FILTER_OFF,
    .run_mode = BMX280_MODE_FORCED,
    .temp_oversample = BMX280_OSRS_X1,
    .press_oversample = BMX280_OSRS_X1,
    .humid_oversample = BMX280_OSRS_X1,
};

static dht_t dht;
static const dht_params_t dht_params = {
    .pin = DHT_GPIO_PIN,
    .in_mode = GPIO_IN_PU,
};

static opt3001_t opt;
static const opt3001_params_t opt_params = {
    .i2c_dev = I2C_BUS,
    .i2c_addr = 0x44,
};

static int bme_ready;
static int dht_ready;
static int lum_ready;

static int cmd_bme(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    if (!bme_ready) {
        puts("BME280 not initialized");
        return 1;
    }
    int t = bmx280_read_temperature(&bme);
    int h = bme280_read_humidity(&bme);
    int p = bmx280_read_pressure(&bme) / 100;
    printf("BME280: T=%d.%02d C  H=%d.%02d %%  P=%d mbar\n",
           t / 100, (t >= 0 ? t : -t) % 100,
           h / 100, (h >= 0 ? h : -h) % 100, p);
    return 0;
}

static int cmd_dht(int argc, char **argv)
{
    int16_t temp, hum;

    (void)argc;
    (void)argv;

    if (!dht_ready) {
        puts("DHT11 not initialized");
        return 1;
    }
    if (dht_read(&dht, &temp, &hum) != DHT_OK) {
        puts("DHT read error");
        return 1;
    }
    printf("DHT11: T=%d.%d C  H=%d.%d %%\n",
           temp / 10, temp % 10, hum / 10, hum % 10);
    return 0;
}

static int cmd_lum(int argc, char **argv)
{
    uint32_t lux;
    int res;

    (void)argc;
    (void)argv;

    if (!lum_ready) {
        puts("OPT3001 not initialized");
        return 1;
    }
    res = opt3001_read_lux(&opt, &lux);
    if (res != OPT3001_OK) {
        puts("OPT3001 read error");
        return 1;
    }
    printf("OPT3001: %lu mlux\n", (unsigned long)lux);
    return 0;
}

static int is_reserved(uint8_t addr)
{
    return (addr < 0x08) || (addr > 0x77);
}

static int cmd_i2c(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    uint8_t dummy;
    unsigned found = 0;

    i2c_acquire(I2C_BUS);
    puts("I2C1 devices:");
    for (uint8_t addr = 0x03; addr <= 0x77; addr++) {
        if (is_reserved(addr)) {
            continue;
        }
        if (i2c_read_byte(I2C_BUS, addr, 0, &dummy, 0) == 0) {
            printf("  0x%02x\n", addr);
            found++;
        }
    }
    i2c_release(I2C_BUS);
    printf("Total: %u\n", found);
    return 0;
}

static int cmd_sensors_help(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    puts("Custom commands: bme, dht, lum, i2c");
    return 0;
}

static const shell_command_t shell_commands[] = {
    { "bme", "Read BME280", cmd_bme },
    { "dht", "Read DHT11", cmd_dht },
    { "lum", "Read OPT3001 lux", cmd_lum },
    { "i2c", "Scan I2C bus 1", cmd_i2c },
    { "shelp", "Sensor command help", cmd_sensors_help },
    { NULL, NULL, NULL }
};

int main(void)
{
    puts("Task 18: shell sensors (help, bme, dht, lum, i2c, shelp)");

    if (bmx280_init(&bme, &bme_params) == BMX280_OK) {
        bme_ready = 1;
        puts("BME280 ready");
    }
    if (dht_init(&dht, &dht_params) == DHT_OK) {
        dht_ready = 1;
        puts("DHT11 ready");
    }
    if (opt3001_init(&opt, &opt_params) == OPT3001_OK) {
        opt3001_set_active(&opt);
        lum_ready = 1;
        puts("OPT3001 ready");
    }

    char line_buf[SHELL_DEFAULT_BUFSIZE];
    shell_run(shell_commands, line_buf, SHELL_DEFAULT_BUFSIZE);

    return 0;
}
