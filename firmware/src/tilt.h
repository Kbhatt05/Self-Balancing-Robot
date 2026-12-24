#pragma once
#include "mpu6050.h"
#define TILT_ALPHA 0.98f // how much to trust the gury aka 98%

float tilt_from_accel(MpuReading r);
void tilt_init(MpuReading r);
float titl_update(MpuReading r);
