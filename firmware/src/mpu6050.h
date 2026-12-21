#pragma once
#include <Arduino.h>

#define MPU_ADDR      0x68    // the sensor's address on the I@C wires 
#define REG_WHO_AM_I  0x75    // locker: who are you
#define REG_PWR_MGMT  0x6B    // locker on off 

uint8_t mpu_read_register(uint8_t reg);

void mpu_write_register(uint8_t reg, uint8_t value);

