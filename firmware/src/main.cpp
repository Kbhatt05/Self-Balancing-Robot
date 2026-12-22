#include <Arduino.h>
#include <Wire.h>
#include "mpu6050.h"

void setup() {
  Serial.begin(115200);
  Wire.begin(14, 15);

  if (mpu_init()) {
    Serial.println("MPU6050 found");
  } else {
    Serial.println("MPU6050 NOT found - check wiring");
  }

}

void loop() {

}