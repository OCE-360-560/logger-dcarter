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
#include "sd_logger.h" // SD card logging
#include "servo.h"
#include "motor.h"
#include "ina219.h"

#define SAMPLE_PERIOD_MS 3000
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
    // servo_init(&my_servo);

    // Motor testing code
    Motor my_motor = {
        .signal_pin = 26,
        .direction_pin1 = 27,
        .direction_pin2 = 28,
        .period_us = 1000,

        // Lab 9
        .encoder_pin = 22,
        .encoder_ppr = 48/4 *4.4, // motor depends on 211.2/4.0 or 116.16 or 135
    };

    motor_init(&my_motor);

    // setting motor duty cycle (normal and stretch exercise)
    motor_set_duty_cycle(&my_motor, 0.0f); // Set initial motor speed to 0%
    // motor_set_duty_cycle(&my_motor, duty_motor); // Set initial motor speed to 0%

    while (true)
    {
        // Servo testing code (normal for 0-180), and stretch goal of based upon pitch angle
        //servo_set_angle(&my_servo, 0.0f);
       // printf("Angle: %.3f, PWN pulse (us): %d \r\n", 0.0f, my_servo.pulse_us);
       // sleep_ms(SAMPLE_PERIOD_MS);

       // servo_set_angle(&my_servo, 90.0f);
        //printf("Angle: %.3f, PWN pulse (us): %d \r\n", 90.0f, my_servo.pulse_us);
       // sleep_ms(SAMPLE_PERIOD_MS);

       // servo_set_angle(&my_servo, 180.0f);
       // printf("Angle: %.3f, PWN pulse (us): %d \r\n", 180.0f, my_servo.pulse_us);
        //sleep_ms(SAMPLE_PERIOD_MS);

        
        // Brushless motor code (normal and stretch goal)
        motor_set_duty_cycle(&my_motor, 0.25f); // Set motor speed to 50%
        motor_update(&my_motor);                     // Update encoder count and calculate RPM
        printf("encoder_ppr: %.3f, rpm: %0.3f \r\n", my_motor.encoder_ppr, my_motor.rpm);
        sleep_ms(SAMPLE_PERIOD_MS); // Wait for 3 second

        motor_set_duty_cycle(&my_motor, 0.5f);  // Set motor speed to 0%
        motor_update(&my_motor);                     // Update encoder count and calculate RPM
        printf("encoder_ppr: %.3f, rpm: %0.3f \r\n", my_motor.encoder_ppr, my_motor.rpm);
        sleep_ms(SAMPLE_PERIOD_MS);            // Wait for 3 second

        motor_set_duty_cycle(&my_motor, 0.75f); // Set motor speed to -50%
        motor_update(&my_motor);                     // Update encoder count and calculate RPM
        printf("encoder_ppr: %.3f, rpm: %0.3f \r\n", my_motor.encoder_ppr, my_motor.rpm);
        sleep_ms(SAMPLE_PERIOD_MS);              // Run motor for 3 seconds

        motor_set_duty_cycle(&my_motor, 1.0f); // Set motor speed to 0%
        motor_update(&my_motor);                     // Update encoder count and calculate RPM
        printf("encoder_ppr: %.3f, rpm: %0.3f \r\n", my_motor.encoder_ppr, my_motor.rpm);
        sleep_ms(SAMPLE_PERIOD_MS);            // Wait for 3 second 

        motor_set_duty_cycle(&my_motor, 0.0f); // Set motor speed to 0%
        motor_update(&my_motor);                     // Update encoder count and calculate RPM
        printf("encoder_ppr: %.3f, rpm: %0.3f \r\n", my_motor.encoder_ppr, my_motor.rpm);
        sleep_ms(SAMPLE_PERIOD_MS);            // Wait for 3 second 

        // motor_update(&my_motor);                     // Update encoder count and calculate RPM
        // sleep_ms(500);
        // Stretch goal
        /* motor_set_duty_cycle(&my_motor, duty_motor); // Set motor speed based upon pitch angle (stretch)
        motor_update(&my_motor);                     // Update encoder count and calculate RPM
        sleep_ms(100);
        */
    }
}
