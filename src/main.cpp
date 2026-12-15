#include "main.h"
#include "funtion.h"
#include "pros/abstract_motor.hpp"
#include "pros/misc.h"
#include "pros/motors.h"
#include "robot-config.h"

void autonomous() {}

void opcontrol() {
    // 开一个空的ClawTask线程指针
    static pros::Task *clawTask = nullptr;
    // 开一个空的PickUpTask线程指针
    static pros::Task *pickUpTask = nullptr;
    // ClawTask线程指针指向clawTask，
    clawTask = new pros::Task([] { ClawTaskWithDis(80); });
    pickUpTask = new pros::Task([] { PickUpTask(); });

    Lift.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
    robotChassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
    // intake状态
    bool IntakeState = 0;
    while (1) {
        int leftY = Master.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        int rightX = Master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);

        ////电梯过高限速
        // if(std::abs(Lift.get_position())>200){
        //     robotChassis.arcade(leftY*0.6, rightX*0.8*0.6);
        // }else if(std::abs(Lift.get_position())>400){
        //     robotChassis.arcade(leftY*0.15, rightX*0.8*0.15);
        // }else{
        //     robotChassis.arcade(leftY, rightX*0.8);
        // }
        robotChassis.arcade(leftY, rightX * 0.8);

        // 电梯，Liftbusy是记录电梯电机是否在忙碌状态
        if (Master.get_digital(pros::E_CONTROLLER_DIGITAL_R1) && !Liftbusy) {
            Lift.move_velocity(600);
            Lift.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
        } else if (Master.get_digital(pros::E_CONTROLLER_DIGITAL_R2) &&
                   !Liftbusy) {
            Lift.move_velocity(-600);
            Lift.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
        } else if (!Liftbusy) {
            Lift.brake();
        }

        // 爪子单点开关
        if (Master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L1)) {
            if (ClawState == 0) {
                Claw_close();
            } else if (ClawState == 1) {
                Claw_open();
            }
        }

        // Toggle气缸，长按伸出
        if (Master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L2)) {
            ToggleCylinder.set_value(0);
        }
        if (Master.get_digital_new_release(pros::E_CONTROLLER_DIGITAL_L2)) {
            ToggleCylinder.set_value(1);
        }

        // 头发消分
        if (Master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_A)) {
            Eliminate.set_value(1);
        }

        /*
        intake
        按一下DOWN 吸入
        在按一下 DOWN 停止
        按B 吐出
        */
        if (Master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_DOWN) &&
            !Master.get_digital(pros::E_CONTROLLER_DIGITAL_B)) {
            if (!IntakeState) {
                intake.move_velocity(200);
                IntakeState = 1;
            } else if (IntakeState) {
                intake.brake();
                IntakeState = 0;
            }
        }

        if (Master.get_digital(pros::E_CONTROLLER_DIGITAL_B) &&
            !Master.get_digital(pros::E_CONTROLLER_DIGITAL_DOWN)) {
            intake.move_velocity(-200);
            IntakeState = 0;
        }
        if (Master.get_digital_new_release(pros::E_CONTROLLER_DIGITAL_B) &&
            !Master.get_digital(pros::E_CONTROLLER_DIGITAL_DOWN)) {
            intake.brake();
        }

        // 侧面Toggle电机

        if (Master.get_digital(pros::E_CONTROLLER_DIGITAL_Y)) {
            Toggle.move_velocity(200);
        } else {
            Toggle.brake();
        }

        // 拿intake中的pin&cup
        if (Master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_RIGHT) &&
            !Liftbusy) {
            PickCk = 1;
        }
        if (Master.get_digital_new_release(pros::E_CONTROLLER_DIGITAL_RIGHT) &&
            !Liftbusy) {
            PickCk = 0;
        }

        pros::delay(5);
    }
}
