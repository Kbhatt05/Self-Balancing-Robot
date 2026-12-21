#include "mpu6050.h"
#include <Wire.h>

uint8_t mpu_read_register(uint8_t reg) {

    Wire.beginTransmission(MPU_ADDR); 
    Wire.write(reg);
    Wire.endTransmission(false);
    Wire.requestFrom(MPU_ADDR, 1);
    return Wire.read();
}

void mpu_write_register(uint8_t reg, uint8_t value){
    Wire.beginTransmission(MPU_ADDR); //beign talking to sensor 
    Wire.write(reg); //writing to this locker
    Wire.write(value); //give value 
    Wire.endTransmission();
}
