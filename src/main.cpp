#include "main.h"
#include "function.h"
#include "liblvgl/llemu.h"
#include "liblvgl/llemu.hpp"
#include "pros/llemu.hpp"
#include "pros/rtos.h"
#include "pros/rtos.hpp"
#include "robot-config.h"
#include <atomic>
#include <cmath>
#include <string>

std::atomic<bool> distance2motor_flag{false};
std::atomic<bool> gesture_switch_flag{false};

void distance_control_task() {
    while (true) {
        if (distance2motor_flag.load()) {
            motor.move(calc_d2v());
        } else {
            motor.move(0);
        }
        pros::delay(10);
    }
}

void display_task() {
    bool last_distance_enabled = false;
    bool last_gesture_enabled = false;
    bool gesture_mode = false;

    while (true) {
        // 按钮回调只修改标志位，LCD 和光学传感器模式切换统一在这个任务里做
        bool distance_enabled = distance2motor_flag.load();
        if (distance_enabled != last_distance_enabled) {
            tip_action(distance_enabled, "distance2motor", 1);
            last_distance_enabled = distance_enabled;
        }

        bool gesture_enabled = gesture_switch_flag.load();
        if (gesture_enabled != last_gesture_enabled) {
            if (gesture_enabled) {
                optical.enable_gesture();
            } else {
                optical.disable_gesture();
            }
            gesture_mode = gesture_enabled;
            tip_action(gesture_enabled, "guest_swtich", 4);

            if (gesture_mode) {
                pros::lcd::clear_line(2);
                pros::lcd::clear_line(3);
            } else {
                pros::lcd::clear_line(5);
            }

            last_gesture_enabled = gesture_enabled;
        }

        if (gesture_mode) {
            auto g = optical.get_gesture();
            pros::lcd::print(5, "%d", static_cast<int>(g));
        } else {
            auto c = optical.get_rgb();
            int prox = optical.get_proximity();
            double sat = optical.get_saturation();
            double bri = optical.get_brightness();
            double hue = optical.get_hue();

            if (prox == PROS_ERR || !std::isfinite(hue) ||
                !std::isfinite(sat) || !std::isfinite(bri))
                pros::c::lcd_print(2, "ERROR");
            else {
                pros::lcd::print(2, "R:%.2f G:%.2f B:%.2f", c.red, c.green,
                                 c.blue);
                pros::lcd::print(3, "sat:%.2f bri:%.2f prox:%d hue:%.2f", sat,
                                 bri, prox, hue);
            }
        }

        pros::delay(50);
    }
}

void on_left_button() {
    static bool pressed = false;
    pressed = !pressed;
    distance2motor_flag.store(pressed);
}

void on_center_button() {
    static bool pressed = false;
    pressed = !pressed;
    gesture_switch_flag.store(pressed);
}

void initialize() {
    pros::lcd::initialize();

    pros::lcd::register_btn0_cb(on_left_button);
    pros::lcd::register_btn1_cb(on_center_button);

    optical.set_led_pwm(100);
    optical.set_integration_time(15);

    pros::Task distance_task(distance_control_task);
    pros::Task display_task_obj(display_task);
}

void disabled() {}

void competition_initialize() {}

void autonomous() {}

void opcontrol() {}
