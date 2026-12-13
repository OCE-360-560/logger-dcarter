/*
 * imu.h
 * The IMU setup for the BNO080 sensor.
 *
 * Author: David Carter
 * License: MIT (see LICENSE)
 */
#ifndef I2C_H
#define I2C_H
#include <stdbool.h>
#include <stdint.h>
#include "hardware/i2c.h"   // i2c_inst_t, for imu_init()

void I2C_Init(void);

#endif
