/*
 * Practice 1 — метеостанция с LCD (2 points).
 *
 * Assignment: вывести показания BME280 или DHT11 на ЖК-дисплей (HD44780 16x2).
 *
 * Build (note: SENSOR=bme, not "gme"):
 *   make SENSOR=bme PROGRAMMER=jlink clean all flash term
 *   make SENSOR=dht PROGRAMMER=jlink clean all flash term
 */

#include <stdio.h>
#include <string.h>

#include "xtimer.h"
#include "hd44780.h"
#include "hd44780_params.h"
#include "board.h"

#if SENSOR_bme
#include "periph/i2c.h"
#include "bmx280.h"
#elif SENSOR_dht
#include "dht.h"
#ifndef DHT_GPIO_PIN
#define DHT_GPIO_PIN    UNWD_GPIO_4
#endif
#else
#error "Set SENSOR=bme or SENSOR=dht in Makefile"
#endif

#define I2C_BUS         I2C_DEV(1)
#define BME_ADDR        0x76
#define UPDATE_MS       2000U
#define LCD_COLS        16

static hd44780_t lcd;

#if SENSOR_bme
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
#else
static dht_t dht_dev;
static const dht_params_t dht_params = {
    .pin = DHT_GPIO_PIN,
    .in_mode = GPIO_IN_PU,
};
#endif

static int init_lcd(void)
{
    if (hd44780_init(&lcd, &hd44780_params[0]) != 0) {
        puts("LCD init failed — check hd44780_params.h wiring");
        return -1;
    }
    hd44780_clear(&lcd);
    hd44780_home(&lcd);
    hd44780_print(&lcd, "Meteo station");
    hd44780_set_cursor(&lcd, 0, 1);
    hd44780_print(&lcd, "starting...");
    return 0;
}

/* Copy at most 16 chars + NUL for HD44780 row */
static void lcd_row(char *dst, const char *src)
{
    strncpy(dst, src, LCD_COLS);
    dst[LCD_COLS] = '\0';
}

#if SENSOR_bme
static int read_bme(char *line0, size_t l0, char *line1, size_t l1)
{
    int t = bmx280_read_temperature(&bme);
    int h = bme280_read_humidity(&bme);
    int p = bmx280_read_pressure(&bme) / 100;

    snprintf(line0, l0, "T:%d.%d H:%d.%d",
             t / 100, ((t >= 0 ? t : -t) % 100) / 10,
             h / 100, ((h >= 0 ? h : -h) % 100) / 10);
    snprintf(line1, l1, "P:%d mbar", p);
    return 0;
}

static int init_sensor(void)
{
    if (bmx280_init(&bme, &bme_params) != BMX280_OK) {
        puts("BME280 init failed");
        return -1;
    }
    return 0;
}
#else
static int read_dht(char *line0, size_t l0, char *line1, size_t l1)
{
    int16_t temp, hum;

    if (dht_read(&dht_dev, &temp, &hum) != DHT_OK) {
        snprintf(line0, l0, "DHT read error");
        line1[0] = '\0';
        return -1;
    }
    snprintf(line0, l0, "T:%d.%d H:%d.%d",
             temp / 10, temp % 10, hum / 10, hum % 10);
    snprintf(line1, l1, "DHT11 sensor");
    return 0;
}

static int init_sensor(void)
{
    if (dht_init(&dht_dev, &dht_params) != DHT_OK) {
        puts("DHT11 init failed");
        return -1;
    }
    return 0;
}
#endif

static void show_on_lcd(const char *line0, const char *line1)
{
    char row0[LCD_COLS + 1];
    char row1[LCD_COLS + 1];

    lcd_row(row0, line0);
    lcd_row(row1, line1);

    hd44780_set_cursor(&lcd, 0, 0);
    hd44780_print(&lcd, row0);
    hd44780_set_cursor(&lcd, 0, 1);
    hd44780_print(&lcd, row1);
}

int main(void)
{
    char line0[LCD_COLS + 1];
    char line1[LCD_COLS + 1];

    puts("Task 10: weather station + LCD");
#if SENSOR_bme
    puts("Sensor: BME280");
#else
    puts("Sensor: DHT11");
#endif

    if (init_lcd() != 0 || init_sensor() != 0) {
        return 1;
    }

    while (1) {
#if SENSOR_bme
        read_bme(line0, sizeof(line0), line1, sizeof(line1));
#else
        read_dht(line0, sizeof(line0), line1, sizeof(line1));
#endif
        show_on_lcd(line0, line1);
        printf("LCD: %s | %s\n", line0, line1);
        xtimer_msleep(UPDATE_MS);
    }

    return 0;
}
