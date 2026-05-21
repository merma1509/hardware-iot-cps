/*
 * Practice 1, task 09: BME280 + DHT11 — compare readings
 *
 * Assignment (RU): подключите одновременно BME280 (T/H/P) и DHT11, сравните показания.
 *
 * Wiring (Unwired Range L1 R3 + UMDK, typical lab setup):
 *   - BME280 (UMDK-THP): I2C1, 7-bit address 0x76 — same as examples-miem/sensors
 *   - DHT11: single data wire on GPIO (default UNWD_GPIO_4 / PA4) + 3.3 V / GND
 *
 * Compare on UART: temperature and humidity from both; pressure only from BME280
 * (DHT11 has no pressure sensor).
 *
 * Build / flash (lab board, J-Link debugger on Unwired):
 *   make BOARD=unwd-range-l1-r3 clean all
 *   make BOARD=unwd-range-l1-r3 PROGRAMMER=jlink flash term
 */

#include <stdio.h>

#include "xtimer.h"
#include "periph/i2c.h"
#include "bmx280.h"
#include "dht.h"
#include "board.h"

#define I2C_BUS         I2C_DEV(1)
#define BME_ADDR        0x76

/*
 * DHT11 one-wire data pin — must match our wiring
 * Override at build time if needed, e.g. CFLAGS += -DDHT_GPIO_PIN=GPIO_PIN\(PORT_B,\ 8\)
 */
#ifndef DHT_GPIO_PIN
#define DHT_GPIO_PIN    UNWD_GPIO_4
#endif

static bmx280_t bme;
static const bmx280_params_t bme_params = {
    .i2c_dev = I2C_BUS,
    .i2c_addr = BME_ADDR,
    .t_sb = BMX280_SB_0_5,
    .filter = BMX280_FILTER_OFF,
    .run_mode = BMX280_MODE_FORCED,   /* one-shot measure per read */
    .temp_oversample = BMX280_OSRS_X1,
    .press_oversample = BMX280_OSRS_X1,
    .humid_oversample = BMX280_OSRS_X1,
};

static dht_t dht;
static const dht_params_t dht_params = {
    .pin = DHT_GPIO_PIN,
    .in_mode = GPIO_IN_PU,            /* DHT protocol: pull-up on data line */
};

int main(void)
{
    int16_t dht_temp, dht_hum;        /* DHT: deci-degrees C, deci-percent RH */

    puts("Task 14: BME280 vs DHT11");

    /* --- init both sensors (must be connected at the same time) --- */
    if (bmx280_init(&bme, &bme_params) != BMX280_OK) {
        puts("BME280 init failed — check I2C wiring and UMDK-THP module");
        return 1;
    }
    puts("BME280 OK");

    if (dht_init(&dht, &dht_params) != DHT_OK) {
        puts("DHT11 init failed — check data pin (default UNWD_GPIO_4 / PA4)");
        return 1;
    }
    puts("DHT11 OK");

    /*
     * Periodic compare loop.
     * BME: temperature/humidity in centi-units (e.g. 2350 => 23.50 °C).
     * DHT: deci-units (e.g. 235 => 23.5 °C); do not read DHT faster than ~1 Hz.
     */
    while (1) {
        int t = bmx280_read_temperature(&bme);
        int h = bme280_read_humidity(&bme);
        int p = bmx280_read_pressure(&bme) / 100;   /* Pa -> mbar for display */

        if (dht_read(&dht, &dht_temp, &dht_hum) == DHT_OK) {
            /* Align units: BME T/H in centi-*, DHT in deci-* => compare in deci-units */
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
            /* Still show BME so you can debug DHT wiring separately */
            printf("BME: T=%d.%02d C  H=%d.%02d %%  P=%d mbar | DHT: read error\n",
                   t / 100, (t >= 0 ? t : -t) % 100,
                   h / 100, (h >= 0 ? h : -h) % 100,
                   p);
        }

        xtimer_msleep(2000);   /* 2 s — safe for DHT11 timing */
    }

    return 0;
}
