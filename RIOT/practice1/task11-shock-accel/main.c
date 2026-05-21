/*
 * Practice 1, task 11 (2 pts): shock / movement sensor with accelerometer.
 *
 * Assignment (RU): датчик удара/перемещения — при ударе или движении зажечь LED.
 *
 * Hardware: UMDK-ACC (LSM6DS3) on I2C1, addr 0x6A — same as examples-miem/acc.
 * LED: board LED0.
 *
 * Algorithm:
 *   1. Calibrate rest position (average of several samples — keep board still).
 *   2. If |x-x0|, |y-y0|, or |z-z0| exceeds THRESHOLD => motion => LED on.
 *   3. LED off when all deltas below threshold again.
 *
 * Build / flash:
 *   make clean all flash term
 *   make THRESHOLD=3000 flash    # tune sensitivity
 */

#include <stdio.h>
#include <stdlib.h>

#include "board.h"
#include "periph/gpio.h"
#include "xtimer.h"
#include "lsm6ds3.h"
#include "lsm6ds3_regs.h"

#ifndef THRESHOLD
#define THRESHOLD 2500
#endif

#define I2C_BUS         I2C_DEV(1)
#define LSM6_ADDR       0x6A
#define CAL_SAMPLES     20
#define SAMPLE_MS       50U
#define CALM_HOLD_MS    500U

static lsm6ds3_t imu;

static int16_t base_x, base_y, base_z;

static int16_t abs16(int16_t v)
{
    if (v < 0) {
        return (int16_t)(-v);
    }
    return v;
}

static void led_set(bool on)
{
    if (on) {
        gpio_set(LED0_PIN);
    }
    else {
        gpio_clear(LED0_PIN);
    }
}

static void init_lsm6_params(lsm6ds3_param_t *p)
{
    /* Same baseline as examples-miem/acc (Unwired LSM6DS3 module) */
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

static int calibrate_baseline(void)
{
    int32_t sx = 0, sy = 0, sz = 0;
    int16_t x, y, z;

    puts("Calibrating — keep board still...");

    for (unsigned i = 0; i < CAL_SAMPLES; i++) {
        if (!read_accel(&x, &y, &z)) {
            return -1;
        }
        sx += x;
        sy += y;
        sz += z;
        xtimer_msleep(SAMPLE_MS);
    }

    base_x = (int16_t)(sx / CAL_SAMPLES);
    base_y = (int16_t)(sy / CAL_SAMPLES);
    base_z = (int16_t)(sz / CAL_SAMPLES);

    printf("Baseline: X=%i Y=%i Z=%i  THRESHOLD=%i\n",
           base_x, base_y, base_z, THRESHOLD);
    return 0;
}

static bool motion_detected(int16_t x, int16_t y, int16_t z)
{
    int dx = abs16(x - base_x);
    int dy = abs16(y - base_y);
    int dz = abs16(z - base_z);

    return (dx > THRESHOLD) || (dy > THRESHOLD) || (dz > THRESHOLD);
}

int main(void)
{
    int16_t x, y, z;
    bool alarm = false;

    puts("Task 11: LSM6DS3 shock / movement -> LED");

    gpio_init(LED0_PIN, GPIO_OUT);
    led_set(false);

    init_lsm6_params(&imu.params);

    if (lsm6ds3_init(&imu) != 0) {
        puts("LSM6DS3 init failed — check UMDK-ACC on I2C1");
        return 1;
    }
    puts("LSM6DS3 OK");

    if (calibrate_baseline() != 0) {
        puts("Calibration read failed");
        return 1;
    }

    puts("Ready — move or tap the board");

    while (1) {
        if (!read_accel(&x, &y, &z)) {
            puts("accel read error");
            xtimer_msleep(200);
            continue;
        }

        if (motion_detected(x, y, z)) {
            if (!alarm) {
                puts("! Motion / shock detected — LED ON");
                alarm = true;
            }
            led_set(true);
        }
        else {
            if (alarm) {
                puts("  Still — LED OFF");
                alarm = false;
            }
            led_set(false);
        }

        xtimer_msleep(CALM_HOLD_MS);
    }

    return 0;
}
