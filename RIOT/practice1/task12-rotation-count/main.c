/*
 * Practice 1, task 12 (3 pts): rotation counter — LSM6DS3 acceleration vector flips.
 *
 * Assignment (RU): считать, сколько раз вектор направления (гравитации на покое)
 * "перевернулся" — т.е. ориентация изменилась примерно на 180°.
 *
 * Method: опорный вектор при калибровке (плата неподвижна). Скалярное произведение
 * op·a > 0 — одна полуплоскость, op·a < 0 — противоположная. Переход +/− => +1 к счётчику.
 *
 * Hardware: UMDK-ACC LSM6DS3, I2C1 0x6A (examples-miem/acc).
 *
 * Build:
 *   make clean all flash term
 *   make MIN_MAG=500 flash
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include "board.h"
#include "periph/gpio.h"
#include "xtimer.h"
#include "lsm6ds3.h"
#include "lsm6ds3_regs.h"

#ifndef MIN_MAG
#define MIN_MAG 400
#endif

#define I2C_BUS         I2C_DEV(1)
#define LSM6_ADDR       0x6A
#define CAL_SAMPLES     25
#define SAMPLE_MS       40U
#define LOOP_MS         80U
#define DEBOUNCE_MS     250U

static lsm6ds3_t imu;

static int16_t ref_x, ref_y, ref_z;

/* +1 = same hemisphere as ref, -1 = opposite, 0 = not set yet */
static int8_t hemi = 0;

static uint32_t flip_count = 0;
static uint32_t last_flip_ms = 0;

static int32_t dot3(int16_t x1, int16_t y1, int16_t z1,
                    int16_t x2, int16_t y2, int16_t z2)
{
    return (int32_t)x1 * x2 + (int32_t)y1 * y2 + (int32_t)z1 * z2;
}

static uint32_t mag_sq(int16_t x, int16_t y, int16_t z)
{
    return (uint32_t)((int32_t)x * x + (int32_t)y * y + (int32_t)z * z);
}

static void led_pulse(void)
{
    gpio_set(LED0_PIN);
    xtimer_msleep(80);
    gpio_clear(LED0_PIN);
}

static void init_lsm6_params(lsm6ds3_param_t *p)
{
    p->i2c_addr = LSM6_ADDR;
    p->i2c = I2C_BUS;

    p->gyro_enabled = true;
    p->gyro_range = LSM6DS3_ACC_GYRO_FS_G_500dps;
    p->gyro_sample_rate = LSM6DS3_ACC_GYRO_ODR_XL_1660Hz;
    p->gyro_bandwidth = LSM6DS3_ACC_GYRO_BW_XL_400Hz;
    p->gyro_fifo_enabled = true;
    p->gyro_fifo_decimation = true;

    p->accel_enabled = true;
    p->accel_odr_off = true;
    p->accel_range = LSM6DS3_ACC_GYRO_FS_XL_16g;
    p->accel_sample_rate = LSM6DS3_ACC_GYRO_ODR_XL_1660Hz;
    p->accel_bandwidth = LSM6DS3_ACC_GYRO_BW_XL_400Hz;
    p->accel_fifo_enabled = true;
    p->accel_fifo_decimation = true;

    p->temp_enabled = false;
    p->comm_mode = 1;
    p->fifo_threshold = 3000;
    p->fifo_sample_rate = LSM6DS3_ACC_GYRO_ODR_FIFO_1600Hz;
    p->fifo_mode_word = 0;
}

static bool read_accel(int16_t *x, int16_t *y, int16_t *z)
{
    lsm6ds3_data_t d;

    lsm6ds3_poweron(&imu);
    if (!lsm6ds3_read_acc(&imu, &d)) {
        lsm6ds3_poweroff(&imu);
        return false;
    }
    lsm6ds3_poweroff(&imu);

    *x = (int16_t)d.acc_x;
    *y = (int16_t)d.acc_y;
    *z = (int16_t)d.acc_z;
    return true;
}

static int calibrate_reference(void)
{
    int32_t sx = 0, sy = 0, sz = 0;
    int16_t x, y, z;

    puts("Calibration: hold board still (reference vector)...");

    for (unsigned i = 0; i < CAL_SAMPLES; i++) {
        if (!read_accel(&x, &y, &z)) {
            return -1;
        }
        sx += x;
        sy += y;
        sz += z;
        xtimer_msleep(SAMPLE_MS);
    }

    ref_x = (int16_t)(sx / CAL_SAMPLES);
    ref_y = (int16_t)(sy / CAL_SAMPLES);
    ref_z = (int16_t)(sz / CAL_SAMPLES);

    printf("Reference vector: X=%i Y=%i Z=%i\n", ref_x, ref_y, ref_z);
    hemi = 1;
    return 0;
}

static void update_flip_count(int16_t x, int16_t y, int16_t z)
{
    int32_t dot;
    uint32_t m2;
    uint32_t now = xtimer_now_usec() / 1000U;
    int8_t new_hemi;

    m2 = mag_sq(x, y, z);
    if (m2 < (uint32_t)MIN_MAG * MIN_MAG) {
        return;
    }

    dot = dot3(ref_x, ref_y, ref_z, x, y, z);

    if (dot > 0) {
        new_hemi = 1;
    }
    else if (dot < 0) {
        new_hemi = -1;
    }
    else {
        return;
    }

    if (hemi != 0 && new_hemi != hemi) {
        if ((now - last_flip_ms) >= DEBOUNCE_MS) {
            flip_count++;
            last_flip_ms = now;
            printf("Flip #%lu  (dot=%ld)  X=%i Y=%i Z=%i\n",
                   (unsigned long)flip_count, (long)dot, x, y, z);
            led_pulse();
        }
    }

    hemi = new_hemi;
}

int main(void)
{
    int16_t x, y, z;

    puts("Task 12: acceleration vector flip counter");

    gpio_init(LED0_PIN, GPIO_OUT);
    gpio_clear(LED0_PIN);

    init_lsm6_params(&imu.params);

    if (lsm6ds3_init(&imu) != 0) {
        puts("LSM6DS3 init failed");
        return 1;
    }
    puts("LSM6DS3 OK");

    if (calibrate_reference() != 0) {
        return 1;
    }

    puts("Rotate / flip the board (~180°). UART shows flip count.");
    printf("flips=0\n");

    while (1) {
        if (read_accel(&x, &y, &z)) {
            update_flip_count(x, y, z);
        }
        xtimer_msleep(LOOP_MS);
    }

    return 0;
}
