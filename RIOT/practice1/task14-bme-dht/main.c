/*
 * Practice 1, task 14: BME280 + DHT11 — compare readings
 * (same as task09-bme-dht; flash via unwd-jlink.mk)
 */

#include <stdio.h>

#include "xtimer.h"
#include "periph/i2c.h"
#include "bmx280.h"
#include "dht.h"
#include "board.h"

#define I2C_BUS         I2C_DEV(1)
#define BME_ADDR        0x76

#ifndef DHT_GPIO_PIN
#define DHT_GPIO_PIN    UNWD_GPIO_4
#endif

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

int main(void)
{
    int16_t dht_temp, dht_hum;

    puts("Task 14: BME280 vs DHT11");

    if (bmx280_init(&bme, &bme_params) != BMX280_OK) {
        puts("BME280 init failed");
        return 1;
    }
    puts("BME280 OK");

    if (dht_init(&dht, &dht_params) != DHT_OK) {
        puts("DHT11 init failed");
        return 1;
    }
    puts("DHT11 OK");

    while (1) {
        int t = bmx280_read_temperature(&bme);
        int h = bme280_read_humidity(&bme);
        int p = bmx280_read_pressure(&bme) / 100;

        if (dht_read(&dht, &dht_temp, &dht_hum) == DHT_OK) {
            int dt = (t / 10) - dht_temp;
            int dh = (h / 10) - dht_hum;
            int adt = (dt < 0) ? -dt : dt;
            int adh = (dh < 0) ? -dh : dh;

            printf("BME: T=%d.%02d C  H=%d.%02d %%  P=%d mbar | "
                   "DHT: T=%d.%d C  H=%d.%d %%\n",
                   t / 100, (t >= 0 ? t : -t) % 100,
                   h / 100, (h >= 0 ? h : -h) % 100,
                   p,
                   dht_temp / 10, dht_temp % 10,
                   dht_hum / 10, dht_hum % 10);
            printf("  delta T ~ %c%d.%d C, delta H ~ %c%d.%d %% (informative only)\n",
                   (dt < 0) ? '-' : '+', adt / 10, adt % 10,
                   (dh < 0) ? '-' : '+', adh / 10, adh % 10);
        }
        else {
            printf("BME: T=%d.%02d C  H=%d.%02d %%  P=%d mbar | DHT: read error\n",
                   t / 100, (t >= 0 ? t : -t) % 100,
                   h / 100, (h >= 0 ? h : -h) % 100,
                   p);
        }

        xtimer_msleep(2000);
    }

    return 0;
}
