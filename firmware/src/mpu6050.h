#pragma once
#include <Arduino.h>

#define MPU_ADDR            0x68        // the sensor's address on the I@C wires 
#define REG_WHO_AM_I        0x75        // locker: who are you
#define REG_PWR_MGMT        0x6B        // locker on off 
#define REG_ACCEL_XOUT_H    0x3B        //.friust motion data locker 
#define REG_CONFIG          0x1A        //filter settiing
#define REG_GYRO_CONFIG     0x1B        //gryo range
#define REG_ACCEL_CONFIG    0x1C        //accel range 
#define ACCEL_SCALE         16384.0f    // ticks per g
#define GYRO_SCALE          131.0f      //ticks per degree per second

struct MpuData {
    int16_t ax, ay, az;
    int16_t gx, gy, gz;
    int16_t temp;
};

struct MpuReading{
    float ax, ay, az; //acceleration in g
    float gx, gy, gz; // roation in degrees per second 
};

uint8_t mpu_read_register(uint8_t reg);
void mpu_write_register(uint8_t reg, uint8_t value);
void mpu_read_burst(uint8_t reg, uint8_t buffer[], uint8_t count);
MpuData mpu_read_all();
bool mpu_init();
MpuReading mpu_read_scaled(); //reading after its been scaled with ticks to get actual meaniggul numbers 
