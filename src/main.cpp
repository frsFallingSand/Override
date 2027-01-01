#include "main.h"
#include "liblvgl/llemu.h"
#include "liblvgl/llemu.hpp"
#include "pros/llemu.hpp"
#include "robot-config.h"
#include <cmath>

void display_button_info() {
    if (button.get_new_press())
        pros::lcd::print(1, "rising-edge");
    else
        pros::lcd::print(1, "not rising-edge");
    if (!button.get_value())
        pros::lcd::print(2, "pressed");
    else
        pros::lcd::print(2, "not pressed");
}

void display_optical_info() {
    auto c = optical.get_rgb();
    int prox = optical.get_proximity();
    double sat = optical.get_saturation();
    double bri = optical.get_brightness();
    double hue = optical.get_hue();

    if (!optical.is_installed() || prox == PROS_ERR || !std::isfinite(hue) ||
        !std::isfinite(sat) || !std::isfinite(bri)) {
        pros::c::lcd_print(3, "ERROR");
        pros::c::lcd_print(4, "ERROR");
    } else {
        pros::lcd::print(3, "R:%.2f G:%.2f B:%.2f", c.red, c.green, c.blue);
        pros::lcd::print(4, "sat:%.2f bri:%.2f prox:%d hue:%.2f", sat, bri,
                         prox, hue);
    }
}

void display_distance_info() {
    int d = distance.get_distance();
    int confidence = distance.get_confidence();
    int size = distance.get_object_size();

    if (!distance.is_installed() || d == PROS_ERR)
        pros::lcd::print(5, "ERROR");
    else
        pros::lcd::print(5, "d:%d conf:%d size:%d", d, confidence, size);
}

void initialize() {
    pros::lcd::initialize();

    optical.set_led_pwm(100);
    optical.set_integration_time(15);
}

void disabled() {}

void competition_initialize() {}

void autonomous() {}

void opcontrol() {}
