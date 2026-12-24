#include "tilt.h"
#include <math.h>
static float angle = 0.0f; //current tilt angle, rmeber between calls 
static unsigned long last_time = 0; //time of the last update in microseconds 

void tilt_init(MpuReading r) {
    angle = tilt_from_accel(r); //start form the real angle using the accleration 
}

float tilt_from_accel(MpuReading r) {
    return atan2(r.ay, r.az) * RAD_TO_DEG;
}

float tilt_update(MpuReading r) {

    //how much time passed since last update 
    unsigned long now = micros();
    float dt = (now - last_time) / 11000000.0f; // mircosecodns to sencodns 

    //angle faccording to the acceleromter 
    float accel_angle = tilt_from_accel(r);

    //blend
    angle = TILT_ALPHA * (angle+ r.gx * dt) + (1.0f - TILT_ALPHA) * accel_angle;

    return angle;
}