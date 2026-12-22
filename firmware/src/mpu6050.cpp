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

void mpu_read_burst(uint8_t reg, uint8_t buffer[], uint8_t count){
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(reg);
    Wire.endTransmission(false);
    Wire.requestFrom(MPU_ADDR, count);

    for (uint8_t i = 0; i<count; i++){
        buffer[i] = Wire.read();
    }
}

//burst fucntion that gets all the data points from the mpu sensor and combines it into the proper form 
MpuData mpu_read_all() {
    uint8_t data[14];
    mpu_read_burst(REG_ACCEL_XOUT_H, data, 14);

    MpuData d;
    d.ax   = (data[0]  << 8) | data[1];
    d.ay   = (data[2]  << 8) | data[3];
    d.az   = (data[4]  << 8) | data[5];
    d.temp = (data[6]  << 8) | data[7];
    d.gx   = (data[8]  << 8) | data[9];
    d.gy   = (data[10] << 8) | data[11];
    d.gz   = (data[12] << 8) | data[13];

    return d;
}
