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
  MpuReading r = mpu_read_scaled();

  Serial.print("ax="); Serial.print(r.ax);
  Serial.print("  ay="); Serial.print(r.ay);
  Serial.print("  az="); Serial.println(r.az);

  delay(200);

}