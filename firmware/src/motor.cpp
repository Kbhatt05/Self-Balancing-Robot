#include "motor.h"
#include <Arduino.h>

static void motor_set_one(int pin_fwd, int pin_rev, int speed) {
    //liimit speed so it stays within -255 and 255 
    speed = constrain(speed, -255, 255);
    speed = speed * MOTOR_MAX_DUTY / 255;
    
    if (speed >=0) {
        ledcWrite(pin_fwd, speed);  //forward
        ledcWrite(pin_rev, 0);
    } else{
        ledcWrite(pin_fwd, 0); //backward
        ledcWrite(pin_rev, -speed); //if entered negtive it moves here bit you cant actually have negtive speed so the negtive sign turns it back to postive 
    }
}

//setting up motor pins 
void motor_init() {
    ledcAttach(MOTOR_L_IN1, MOTOR_PWM_FREQ, MOTOR_PWM_RES);
    ledcAttach(MOTOR_L_IN2, MOTOR_PWM_FREQ, MOTOR_PWM_RES);
    ledcAttach(MOTOR_R_IN3, MOTOR_PWM_FREQ, MOTOR_PWM_RES);
    ledcAttach(MOTOR_R_IN4, MOTOR_PWM_FREQ, MOTOR_PWM_RES);
    motor_stop();   // make sure motors start off
}

//takes input for the right and left motor to set the speed to it 
void motor_set(int left, int right) {
    motor_set_one(MOTOR_L_IN1, MOTOR_L_IN2, left);  //left motor
    motor_set_one(MOTOR_R_IN3, MOTOR_R_IN4, right); //right motoe
}
//stops motor
void motor_stop() {
    motor_set(0, 0);
}