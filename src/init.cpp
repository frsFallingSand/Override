#include "init.h"

void DisPlayPose() {
    while (1) {
        pros::lcd::print(0, "X: %f", robotChassis.getPose().x);
        pros::lcd::print(1, "Y: %f", robotChassis.getPose().y);
        pros::lcd::print(2, "Theta: %f", robotChassis.getPose().theta);
        pros::delay(50);
    }
}

void initialize() {
    pros::lcd::initialize();
    robotChassis.calibrate();
    while (imu.is_calibrating()) {
        pros::delay(10);
    }
    Claw_close();
}

void disabled() {}

void competition_initialize() {}
