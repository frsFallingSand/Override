#include "main.h"
#include "function.h"
#include "liblvgl/llemu.h"
#include "liblvgl/llemu.hpp"
#include "pros/llemu.hpp"
#include "pros/rtos.h"
#include "pros/rtos.hpp"
#include "robot-config.h"
#include <cmath>
#include <string>

volatile bool distance2motor_flag = false;
volatile bool guest_swtich_flag = false;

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
        int prox = optical.get_proximity();
        double sat = optical.get_saturation();
        double bri = optical.get_brightness();
        double hue = optical.get_hue();

        if (prox == PROS_ERR || !std::isfinite(hue) || !std::isfinite(sat) ||
            !std::isfinite(bri))
            pros::c::lcd_print(2, "ERROR");
        else {
            pros::lcd::print(2, "R:%.2f G:%.2f B:%.2f", c.red, c.green, c.blue);
            pros::lcd::print(3, "sat:%.2f bri:%.2f prox:%d hue:%.2f", sat, bri,
                             prox, hue);
        }

        if (guest_swtich_flag) {
            auto g = optical.get_gesture();
            pros::lcd::print(5, "%.d", g);
        }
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
    tip_action(pressed, "guest_swtich", 4);

    if (pressed)
        optical.enable_gesture();
    else
        optical.disable_gesture();

    guest_swtich_flag = pressed;
}

void initialize() {
    pros::lcd::initialize();

    pros::lcd::register_btn0_cb(on_left_button);
    pros::lcd::register_btn1_cb(on_center_button);

    optical.set_led_pwm(100);
    optical.set_integration_time(15);

    // optical.enable_gesture();
}

void disabled() {}

void competition_initialize() {}

void autonomous() {}

void opcontrol() {}
