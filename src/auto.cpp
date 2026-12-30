#include "auto.h"

void front() {
    static pros::Task *clawTask = nullptr;
    clawTask = new pros::Task([] { ClawTaskWithDis(85, 600); });

    pros::Task posedisplay([] { DisPlayPose(); });

    /*
    下压Toggle拨杆，放预装到联盟goal
    */
    ToggleCylinder.set_value(0);
    pros::delay(150);
    Lift.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
    robotChassis.setBrakeMode(pros::E_MOTOR_BRAKE_BRAKE);
    Lift.move_absolute(470, 600);
    robotChassis.moveToPoint(
        0, -5, 800, {.forwards = false, .minSpeed = 40, .earlyExitRange = 3});
    robotChassis.moveToPoint(-10, -10, 800, {.forwards = false});
    robotChassis.waitUntilDone();
    Lift.move_absolute(0, 600);
    pros::delay(150);
    Claw_open();
    pros::delay(200);
    /*
    从联盟goal退后进入围边拿pin&cup
    */
    robotChassis.moveToPoint(-3, -13, 800,
                             {.minSpeed = 40, .earlyExitRange = 5});
    robotChassis.turnToHeading(130, 800, {.earlyExitRange = 5});
    robotChassis.moveToPoint(
        -12, -2, 800, {.forwards = false, .maxSpeed = 50, .earlyExitRange = 3});
    robotChassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
    robotChassis.swingToHeading(180, lemlib::DriveSide::LEFT, 800,
                                {.minSpeed = 60, .earlyExitRange = 4});
    robotChassis.waitUntilDone();
    robotChassis.arcade(-40, 0);
    Claw_close();
    pros::delay(50);
    robotChassis.arcade(0, 0);
    Lift.move_absolute(900, 600);
    robotChassis.setBrakeMode(pros::E_MOTOR_BRAKE_BRAKE);

    /*
    从围边退出，放pin&cup到联盟goal
    */
    robotChassis.turnToHeading(240, 800, {.minSpeed = 35, .earlyExitRange = 5});
    robotChassis.swingToHeading(323, lemlib::DriveSide::RIGHT, 800);
    robotChassis.moveToPoint(-22, -8, 800, {.forwards = false});
    robotChassis.waitUntil(5);
    Lift.move_absolute(0, 300);
    robotChassis.waitUntil(8);
    Claw_open();
    pros::delay(200);

    /*
指向对角线外侧pin&cup组合，开自动夹取
*/
    robotChassis.moveToPoint(-24, -5, 800,
                             {.minSpeed = 40, .earlyExitRange = 3});
    robotChassis.turnToHeading(35, 800);
    // 夹取不到跳调整速度，±5
    robotChassis.moveToPoint(-40, -15, 800,
                             {.forwards = false, .maxSpeed = 40});
    ClawTaskCk = 1;
    robotChassis.waitUntilDone();
    pros::delay(200);
    robotChassis.turnToHeading(-90, 800);
    Lift.move_absolute(1500, 600);
    robotChassis.moveToPoint(-24, -16.5, 800,
                             {.forwards = false, .maxSpeed = 40});
    robotChassis.waitUntilDone();
    Lift.move_absolute(1000, 300);
    pros::delay(100);
    Claw_open();
    pros::delay(200);
    /*
    从联盟goal退出，指向对角线pin&cup内场组合，此处速度很低了，夹取不到大概率是坐标问题
    */
    robotChassis.moveToPoint(-34, -16, 800, {.maxSpeed = 40});
    Lift.move_absolute(0, 600);
    robotChassis.turnToHeading(319, 800);
    robotChassis.moveToPoint(
        -22, -33, 800,
        {.forwards = false, .minSpeed = 30, .earlyExitRange = 8});
    ClawTaskCk = 1;
    robotChassis.moveToPoint(-16, -41, 800,
                             {.forwards = false, .maxSpeed = 25});
    robotChassis.waitUntilDone();
    pros::delay(50);
}

void front_3_2() {
    front();
    ToggleCylinder.set_value(1);
    /*
    指向中立goal，放pin&cup组合
    */
    robotChassis.turnToHeading(240, 800, {.earlyExitRange = 4});
    robotChassis.moveToPoint(
        8, -22, 800, {.forwards = false, .minSpeed = 60, .earlyExitRange = 4});
    Lift.move_absolute(1100, 600);
    robotChassis.moveToPoint(25, -16, 800, {.forwards = false, .maxSpeed = 60});
    robotChassis.waitUntilDone();
    robotChassis.arcade(-40, 0);
    pros::delay(200);
    robotChassis.arcade(0, 0);
    Lift.move_absolute(800, 200);
    pros::delay(100);
    Claw_open();
    pros::delay(200);
    Lift.move_absolute(0, 600);
    robotChassis.moveToPoint(10, -15, 800);
    robotChassis.waitUntilDone();
}

void front_4_1() {
    front();
    ToggleCylinder.set_value(1);
    /*
    指向联盟goal，放pin&cup组合
    */
    robotChassis.turnToHeading(180, 800);
    Lift.move_absolute(2000, 600);
    robotChassis.moveToPoint(-17, -23, 1500,
                             {.forwards = false, .maxSpeed = 40});
    robotChassis.waitUntilDone();
    Lift.move_absolute(1400, 300);
    pros::delay(200);
    Claw_open();
    pros::delay(200);
    robotChassis.moveToPoint(-17, -35, 800);
    pros::delay(100);
    Lift.move_absolute(0, 600);
    robotChassis.waitUntilDone();
}

void Side() {
    pros::Task posedisplay([] { DisPlayPose(); });

    /*
    下压Toggle拨杆，放预装到联盟goal
    */
    ToggleCylinder.set_value(0);
    pros::delay(150);
    Lift.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
    robotChassis.setBrakeMode(pros::E_MOTOR_BRAKE_BRAKE);
    Lift.move_absolute(470, 600);
    robotChassis.moveToPoint(
        0, -5, 800, {.forwards = false, .minSpeed = 40, .earlyExitRange = 3});
    robotChassis.moveToPoint(10, -10, 800, {.forwards = false});
    robotChassis.waitUntilDone();
    Lift.move_absolute(0, 600);
    pros::delay(150);
    Claw_open();
    pros::delay(200);
    /*
    从联盟goal退后进入围边拿pin&cup
    */
    robotChassis.moveToPoint(3, -13, 800,
                             {.minSpeed = 40, .earlyExitRange = 5});
    robotChassis.turnToHeading(-135, 800, {.earlyExitRange = 5});
    robotChassis.moveToPoint(
        12, -2, 1000, {.forwards = false, .maxSpeed = 40, .earlyExitRange = 3});
    robotChassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
    robotChassis.swingToHeading(180, lemlib::DriveSide::RIGHT, 800,
                                {.minSpeed = 60, .earlyExitRange = 4});
    robotChassis.waitUntilDone();
    robotChassis.arcade(-40, 0);
    pros::delay(100);
    Claw_close();
    pros::delay(100);
    robotChassis.arcade(0, 0);
    Lift.move_absolute(900, 600);
    robotChassis.setBrakeMode(pros::E_MOTOR_BRAKE_BRAKE);

    /*
    从围边退出，放pin&cup到联盟goal
    */
    robotChassis.turnToHeading(-120, 800,
                               {.minSpeed = 35, .earlyExitRange = 5});
    robotChassis.swingToHeading(323, lemlib::DriveSide::RIGHT, 800);
    robotChassis.moveToPoint(13, -10, 800, {.forwards = false, .maxSpeed = 40});
    robotChassis.waitUntil(5);
    Lift.move_absolute(0, 200);
    robotChassis.waitUntil(8);
    Claw_open();
    pros::delay(200);

    robotChassis.moveToPoint(-18, -14, 1500, {.maxSpeed = 70});
    robotChassis.turnToHeading(-224, 800);
    robotChassis.waitUntilDone();
    robotChassis.moveToPoint(-27.5, -2, 1500,
                             {.forwards = false, .maxSpeed = 30});
    robotChassis.waitUntilDone();
    robotChassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
    robotChassis.swingToHeading(180, lemlib::DriveSide::LEFT, 800,
                                {.minSpeed = 80, .earlyExitRange = 4});
    robotChassis.waitUntilDone();
    robotChassis.arcade(-40, 0);
    pros::delay(100);
    Claw_close();
    pros::delay(100);
    robotChassis.arcade(0, 0);
    Lift.move_absolute(900, 600);
    robotChassis.setBrakeMode(pros::E_MOTOR_BRAKE_BRAKE);
}

void Side_2_2() {
    Side();
    ToggleCylinder.set_value(1);
    robotChassis.turnToHeading(90, 800, {.minSpeed = 35, .earlyExitRange = 5});
    robotChassis.moveToPoint(-7, -14, 1000, {.maxSpeed = 70});
    robotChassis.waitUntilDone();
    Lift.move_absolute(1100, 600);
    robotChassis.moveToPoint(-26, -15, 1000,
                             {.forwards = false, .maxSpeed = 50});
    robotChassis.waitUntilDone();
    Lift.move_absolute(900, 400);
    pros::delay(100);
    Claw_open();
    pros::delay(200);

    robotChassis.moveToPoint(-10, -15, 1000, {.maxSpeed = 50});
    Lift.move_absolute(0, 600);
    Lift.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
}

void Side_3_1() {
    Side();
    ToggleCylinder.set_value(1);
    robotChassis.turnToHeading(-90, 800, {.minSpeed = 35, .earlyExitRange = 5});
    robotChassis.moveToPoint(-8, -18, 1500,
                             {.forwards = false, .maxSpeed = 70});
    robotChassis.turnToHeading(-90, 800, {.minSpeed = 35, .earlyExitRange = 5});
    robotChassis.moveToPoint(8, -15, 1500, {.forwards = false, .maxSpeed = 60});
    Lift.move_absolute(1600, 600);
    robotChassis.waitUntilDone();
    Lift.move_absolute(1100, 300);
    pros::delay(100);
    Claw_open();
    pros::delay(200);
    Lift.move_absolute(0, 600);
    robotChassis.moveToPoint(0, -12, 800);
}
