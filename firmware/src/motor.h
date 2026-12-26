#pragma once

//L298N pins
#define MOTOR_L_IN1   12
#define MOTOR_L_IN2   13
#define MOTOR_R_IN3   2
#define MOTOR_R_IN4   4

#define MOTOR_PWM_FREQ   1000   // how many on/off cycles per second
#define MOTOR_PWM_RES    8      // 8-bit, so duty goes from 0 to 255
#define MOTOR_MAX_DUTY   190    // speed cap (~75%) to protect the motors at 9.6 V

void motor_init();
void motor_set(int left, int right); // -255 full revers to 255 full forward
void motor_stop();