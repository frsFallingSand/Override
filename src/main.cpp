#include "main.h"
#include "function.h"
#include "liblvgl/llemu.hpp"
#include "pros/rtos.h"
#include "pros/rtos.hpp"
#include "robot-config.h"
#include <string>

volatile bool distance2motor_flag = false;
volatile bool color2motor_flag = false;

pros::Task distance2motor([]() {
    int v = 0;
    while (true) {
        if (distance2motor_flag) {
            v = calc_d2v();
            motor.move(v);
        } else {
            motor.move(0);
        }
        pros::delay(10);
    }
});

pros::Task color2motor([]() {
    int v = 0;
    while (true) {
        auto c = optical.get_rgb();
        pros::lcd::print(2, "R:%d G:%d B:%d", c.red, c.green, c.blue);
        // if (color2motor_flag) {
        //     v = calc_c2v();
        //     motor.move(v);
        // } else {
        //     motor.move(0);
        // }
        pros::delay(10);
    }
});

void on_left_button() {
    static bool pressed = false;
    pressed = !pressed;
    tip_action(pressed, "distance2motor", 1);

    distance2motor_flag = pressed;
}

void on_center_button() {
    static bool pressed = false;
    pressed = !pressed;
    tip_action(pressed, "color2motor", 2);

    color2motor_flag = pressed;
}

void initialize() {
    pros::lcd::initialize();

    pros::lcd::register_btn0_cb(on_left_button);
    pros::lcd::register_btn1_cb(on_center_button);
}

void disabled() {}

void competition_initialize() {}

void autonomous() {}

void opcontrol() {}
