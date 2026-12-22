#include <Arduino.h>
#include <Wire.h>
#include "mpu6050.h"

void setup() {
  Serial.begin(115200);
  Wire.begin(14, 15);

  uint8_t id= mpu_read_register(REG_WHO_AM_I);
  Serial.print("WHO_AM_I = 0x");
  Serial.println(id, HEX);
  mpu_write_register(REG_PWR_MGMT, 0x00);

  delay(100);

}

void loop() {

}