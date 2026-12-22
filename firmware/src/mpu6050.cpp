#include "mpu6050.h"
#include <Wire.h>

//used to read from the sesnor 
uint8_t mpu_read_register(uint8_t reg) {

    Wire.beginTransmission(MPU_ADDR); 
    Wire.write(reg);
    Wire.endTransmission(false);
    Wire.requestFrom(MPU_ADDR, 1);
    return Wire.read();
}

//used to write from the sensor 
void mpu_write_register(uint8_t reg, uint8_t value){
    Wire.beginTransmission(MPU_ADDR); //beign talking to sensor 
    Wire.write(reg); //writing to this locker
    Wire.write(value); //give value 
    Wire.endTransmission();
}

//burst that gets all the bits form the lcoker 
void mpu_read_burst(uint8_t reg, uint8_t buffer[], uint8_t count){
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(reg);
    Wire.endTransmission(false);
    Wire.requestFrom(MPU_ADDR, count);

    for (uint8_t i = 0; i<count; i++){
        buffer[i] = Wire.read();
    }
}

//fucntion that combines all the bits together from the burst funciton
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

//initalize the senspor and chek wether or not it is found 
bool mpu_init() {
    uint8_t id = mpu_read_register(REG_WHO_AM_I);
    if (id != 0x68) {
        return false;   // sensor not found, stop here
    }
    mpu_write_register(REG_PWR_MGMT, 0x00); //wake up 
    delay(100); // give it some itme to wake 

    mpu_write_register(REG_ACCEL_CONFIG, 0x00); //accel +/-2g
    mpu_write_register(REG_GYRO_CONFIG, 0x00); //gryo +/-250s
    mpu_write_register(REG_CONFIG, 0x03); //filter to get rid out jitters from motors 

    return true;
}

//get mpu measurments and scale them to get real numebrs using ticks 
MpuReading mpu_read_scaled() {
    MpuData raw = mpu_read_all(); //get raw tick counts 
    
    MpuReading r;
    r.ax = raw.ax / ACCEL_SCALE;
    r.ay = raw.ay / ACCEL_SCALE;
    r.az = raw.az / ACCEL_SCALE;

    r.gx = raw.gx / GYRO_SCALE;
    r.gy = raw.gy / GYRO_SCALE;
    r.gz = raw.gz / GYRO_SCALE;

    return r;
}