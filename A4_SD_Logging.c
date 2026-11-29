/*
 * A4_SD_Logging.c
 * Environmental logger: reads light
 * and temperature once per sample
 * period, prints each reading with the
 * corresponding time and voltage, and
 * appends it to multi_source_cali_ref.csv.
 *
 * Author: David Carter
 * Date: November 22nd, 2026
 * License: MIT (see LICENSE)
 */

#include <stdio.h>
#include "pico/stdlib.h"
#include <stdio.h>
#include "sd_logger.h" // SD card logging
#include "servo.h"
#include "motor.h"
#include "ina219.h"

#define SAMPLE_PERIOD_MS 2000
#define SAMPLE_RATE_MS 100
#define LOG_HEADER "time_s, volts, amps, watts,  pitch_servo, motor_roll, pitch_deg, roll_deg, servo_pulse, motor_rpm\r\n"
#define PATH "Motor_data2.csv" // file name on the SD card

//  Assignmnt 6
#define I2C_BUS i2c1
#define I2C_SDA_PIN 2
#define I2C_SCL_PIN 3

// 100 kHz, not 400: the BNO080 stretches the clock, and slower is safer
#define I2C_HZ (100 * 1000)
#define SCAN_TIMEOUT_US 10000

int main()
{
    stdio_init_all();

    sd_logger_init(); // initialize the SD card and SPI pins

    init_i2c_bus();    // initialize the I2C bus for the IMU and INA219
    imu_init(I2C_BUS); // initialize the IMU and start the rotation vector report

    sleep_ms(SAMPLE_PERIOD_MS);

    if (!sd_logger_open(PATH, LOG_HEADER))
    {
        printf("# SD open failed\r\n");
        halt();
    }

    if (!imu_init(I2C_BUS))
    {
        halt();
    }
    imu_pose_t pose = {0}; // main owns the pose

    // Servo testing code
    Servo my_servo = {.signal_pin = 16,
                      .period_us = 20000,
                      .min_pulse_us = 500,
                      .max_pulse_us = 2500,
                      .pulse_us = 0};
    servo_init(&my_servo);

    while (true)
    {
        // Servo testing code (normal for 0-180), and stretch goal of based upon pitch angle
        servo_set_angle(&my_servo, 0.0f);
            printf("Angle: %.3f, PWN pulse (us): %d \r\n", 0.0f, my_servo.pulse_us);
            sleep_ms(SAMPLE_PERIOD_MS);

            servo_set_angle(&my_servo, 90.0f);
            printf("Angle: %.3f, PWN pulse (us): %d \r\n", 90.0f, my_servo.pulse_us);
            sleep_ms(SAMPLE_PERIOD_MS);

            servo_set_angle(&my_servo, 180.0f);
            printf("Angle: %.3f, PWN pulse (us): %d \r\n", 180.0f, my_servo.pulse_us);
            sleep_ms(SAMPLE_PERIOD_MS);
           
    }
}
