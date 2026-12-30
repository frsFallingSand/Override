#include "skill.h"
#include "auto.h"
#include "funtion.h"
#include "lemlib/chassis/chassis.hpp"
#include "pros/motors.h"

static bool getLevelDistance(float &distance) {
    for (int i = 0; i < 5; i++) {
        float d = LevelDis.get_distance();
        if (d > 0 && d <= 2000) {
            distance = d;
            return true;
        }
        pros::delay(20);
    }
    return false;
}

void Auto_Skill() {
    static pros::Task *clawTask = nullptr;
    clawTask = new pros::Task([] { ClawTaskWithDis(90, 200); });

    pros::Task posedisplay([] { DisPlayPose(); });

    Claw_close();
    pros::delay(2000);

    /*
    下压Toggle拨杆，放预装到联盟goal
    */
    ToggleCylinder.set_value(0);
    pros::delay(150);
    Lift.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
    robotChassis.setBrakeMode(pros::E_MOTOR_BRAKE_BRAKE);
    Lift.move_absolute(550, 600);
    robotChassis.moveToPoint(
        0, -5, 800, {.forwards = false, .minSpeed = 40, .earlyExitRange = 3});
    robotChassis.moveToPoint(-10, -10, 800, {.forwards = false});
    robotChassis.waitUntilDone();
    Lift.move_absolute(0, 300);
    pros::delay(300);
    Claw_open();
    pros::delay(200);
    /*
    从联盟goal退后进入围边拿pin&cup
    */
    robotChassis.moveToPoint(-3, -13, 800,
                             {.minSpeed = 40, .earlyExitRange = 5});
    robotChassis.turnToHeading(130, 800, {.earlyExitRange = 5});
    robotChassis.moveToPoint(
        -11, -3.5, 800,
        {.forwards = false, .maxSpeed = 50, .earlyExitRange = 10});
    robotChassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
    robotChassis.swingToHeading(180, lemlib::DriveSide::LEFT, 800,
                                {.minSpeed = 90, .earlyExitRange = 4});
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
    robotChassis.moveToPoint(-22, -8, 1200,
                             {.forwards = false, .maxSpeed = 70});
    robotChassis.waitUntil(5);
    Lift.move_absolute(0, 300);
    robotChassis.waitUntilDone();
    Claw_open();
    pros::delay(200);
    /*
    指向对角线外侧pin&cup组合，开自动夹取
    */
    robotChassis.moveToPoint(-24.5, -4.5, 800,
                             {.minSpeed = 40, .earlyExitRange = 3});
    robotChassis.turnToHeading(35, 800);
    // 夹取不到跳调整速度，±5
    robotChassis.moveToPoint(-41, -16, 1000,
                             {.forwards = false, .maxSpeed = 40});
    ClawTaskCk = 1;
    robotChassis.waitUntilDone();
    // pros::delay(200);
    robotChassis.turnToHeading(-90, 800);
    Lift.move_absolute(1500, 600);
    robotChassis.moveToPoint(-24.5, -15.5, 1000,
                             {.forwards = false, .maxSpeed = 45});
    robotChassis.waitUntilDone();
    Lift.move_absolute(1000, 300);
    pros::delay(100);
    Claw_open();
    pros::delay(200);

    int arr[3] = {2200, 2700, 3200}; // 正面第3层，第4层的抬升
    int brr[3] = {1400, 2200, 2700}; // 正面第3层，第4层的下降
    for (int i = 0; i < 3; i++) {
        Lift.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
        Lift.move_absolute(0, 600);
        robotChassis.moveToPoint(-41, -17, 1000, {.minSpeed = 45});
        robotChassis.turnToHeading(180, 800, {.earlyExitRange = 5});
        Lift.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
        ClawTaskCk = 1;
        robotChassis.moveToPose(
            -55, -3, 180, 1000,
            {.forwards = false, .lead = 0.25, .maxSpeed = 45});
        robotChassis.waitUntilDone();
        // pros::delay(50);
        robotChassis.moveToPoint(-50, -17, 1200,
                                 {.maxSpeed = 80, .earlyExitRange = 3});
        robotChassis.turnToHeading(-90, 800, {.earlyExitRange = 3});
        Lift.move_absolute(arr[i], 600);
        robotChassis.moveToPoint(-26, -18, 1200,
                                 {.forwards = false,
                                  .maxSpeed = 55,
                                  .minSpeed = 20,
                                  .earlyExitRange = 5});
        robotChassis.waitUntilDone();
        robotChassis.arcade(-20, 0);
        pros::delay(400);
        robotChassis.arcade(0, 0);
        Lift.move_absolute(brr[i], 300);
        pros::delay(200);
        Claw_open();
        pros::delay(200);
    }

    /*
    碰个墙，重置一下吧
    */
    Lift.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
    Lift.move_absolute(0, 600);
    robotChassis.moveToPoint(-50, -17, 1000,
                             {.minSpeed = 55, .earlyExitRange = 5});
    robotChassis.waitUntilDone();
    robotChassis.arcade(55, 0);
    pros::delay(700);
    robotChassis.arcade(0, 0);
    pros::delay(50);

    Claw_close();
    {
        float distance;
        if (getLevelDistance(distance)) {
            robotChassis.setPose(-56.7, (distance / 25.4) * -1, 270);
        }
    }

    robotChassis.turnToHeading(180, 800, {.earlyExitRange = 3});
    Lift.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    // ClawTaskCk=1;
    robotChassis.moveToPose(-53, -1.5, 180, 1000,
                            {.forwards = false, .lead = 0.25, .maxSpeed = 50});
    robotChassis.waitUntilDone();
    Lift.move_absolute(150, 600);
    pros::delay(100);
    robotChassis.moveToPoint(-43, -16, 800,
                             {.maxSpeed = 80, .earlyExitRange = 5});
    pros::delay(300); // 确保已经从导入退出
    Lift.move_absolute(530, 600);

    robotChassis.moveToPose(-41, -34, 0, 1200,
                            {.forwards = false,
                             .lead = 0.1,
                             .maxSpeed = 70,
                             .minSpeed = 30,
                             .earlyExitRange = 8});
    robotChassis.waitUntilDone();
    robotChassis.arcade(-30, 0);
    pros::delay(300);
    robotChassis.arcade(0, 0);
    Lift.move_absolute(0, 300);
    pros::delay(200);
    Claw_open();
    pros::delay(300);
    // 夹走cup
    Lift.move_absolute(550, 600);
    pros::delay(200);
    Claw_close();
    pros::delay(100);

    int crr[3] = {900, 1500, 2200};
    int drr[3] = {0, 1000, 1400};

    for (int i = 0; i < 3; i++) {
        robotChassis.moveToPoint(-51, -26, 1500,
                                 {.minSpeed = 40, .earlyExitRange = 5});
        pros::delay(300);
        Claw_open();
        robotChassis.turnToHeading(180, 800, {.earlyExitRange = 5});
        Lift.move_absolute(0, 600);
        robotChassis.waitUntilDone();
        ClawTaskCk = 1;
        robotChassis.moveToPose(
            -51.5, -2, 180, 1000,
            {.forwards = false, .lead = 0.1, .maxSpeed = 50});
        robotChassis.waitUntilDone();
        pros::delay(100);
        robotChassis.moveToPoint(-43, -13, 800,
                                 {.maxSpeed = 80, .earlyExitRange = 5});
        pros::delay(200);
        Lift.move_absolute(crr[i], 600);
        robotChassis.moveToPose(-43, -34, 0, 1200,
                                {.forwards = false,
                                 .lead = 0.1,
                                 .maxSpeed = 70,
                                 .minSpeed = 30,
                                 .earlyExitRange = 8});
        robotChassis.waitUntilDone();
        robotChassis.arcade(-35, 0);
        pros::delay(300);
        robotChassis.arcade(0, 0);
        Lift.move_absolute(drr[i], 300);
        pros::delay(200);
        Claw_open();
        pros::delay(200);
    }
    ToggleCylinder.set_value(1);
    Lift.move_absolute(0, 600);
    robotChassis.moveToPoint(-55, -25, 800, {.earlyExitRange = 3});
    robotChassis.turnToHeading(3, 800, {.earlyExitRange = 3});
    robotChassis.waitUntilDone();
    robotChassis.moveToPoint(-61.5, -50, 800,
                             {.forwards = false, .earlyExitRange = 3});
    robotChassis.turnToHeading(270, 800);
    robotChassis.waitUntilDone();
    robotChassis.arcade(60, 0);
    pros::delay(700);
    robotChassis.arcade(0, 0);
    pros::delay(50);

    // 从侧面Toggle出发
    Claw_open();
    ToggleCylinder.set_value(0);
    {
        float distance;
        if (getLevelDistance(distance)) {
            robotChassis.setPose(-56.7, (distance / 25.4) * -1, 270);
        }
    }
    float yy = robotChassis.getPose().y;
    pros::delay(300);
    robotChassis.moveToPoint(
        -30, yy, 1200,
        {.forwards = false, .minSpeed = 60, .earlyExitRange = 2});
    robotChassis.waitUntilDone();

    robotChassis.turnToHeading(230, 800);
    robotChassis.moveToPoint(-14, -39, 2000,
                             {.forwards = false, .maxSpeed = 45});
    ClawTaskCk = 1;
    robotChassis.waitUntilDone();
    pros::delay(200);
    Lift.move_absolute(2700, 600);
    robotChassis.turnToHeading(90, 800);

    robotChassis.moveToPoint(-32, -40, 800,
                             {.forwards = false,
                              .maxSpeed = 40,
                              .minSpeed = 30,
                              .earlyExitRange = 7});
    robotChassis.waitUntilDone();
    robotChassis.arcade(-30, 0);
    pros::delay(500);
    Lift.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
    Lift.move_absolute(1400, 600);
    pros::delay(200);
    robotChassis.arcade(0, 0);
    Claw_open();
    pros::delay(200);

    robotChassis.moveToPoint(-25, -40, 800, {.earlyExitRange = 5});
    robotChassis.moveToPoint(-15, -45, 800);
    robotChassis.waitUntilDone();
    // robotChassis.turnToHeading(140, 800);
    // robotChassis.moveToPoint(-44, -20, 800,{.forwards=false});
    // robotChassis.turnToHeading(270, 800);
    // robotChassis.waitUntilDone();
    // robotChassis.arcade(40,0);
    // pros::delay(800);
    // robotChassis.arcade(0,0);
    // Claw_close();
    // robotChassis.setPose(-56.7,((LevelDis.get_distance()/25.4)*-1),270);

    // robotChassis.turnToHeading(180, 800,{.earlyExitRange=3});
    // Lift.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    // robotChassis.moveToPose(-53, -2.5,
    // 180,1000,{.forwards=false,.lead=0.3,.maxSpeed=50});
    // robotChassis.waitUntilDone();
    // Lift.move_absolute(150, 600);

    // robotChassis.setBrakeMode(pros::E_MOTOR_BRAKE_BRAKE);
    // pros::delay(100);
    // robotChassis.moveToPoint(-21, -33, 800);
    // robotChassis.turnToHeading(145, 800);
    // robotChassis.moveToPoint(14, -90, 1500);
    // robotChassis.turnToHeading(180, 800);
    // robotChassis.waitUntilDone();
    // Lift.move_absolute(1500, 600);
    // robotChassis.moveToPoint(12, -77,
    // 800,{.forwards=false,.maxSpeed=50,.earlyExitRange=6});
    // robotChassis.arcade(-20,0);
    // pros::delay(1100);
    // Lift.move_absolute(500, 300);
    // pros::delay(600);
    // Claw_open();
    // pros::delay(200);
    // Lift.move_absolute(1000, 600);
    // pros::delay(500);
    // Claw_close();
    // pros::delay(200);
    // robotChassis.arcade(0,0);
    // Lift.move_absolute(1800, 600);
    // pros::delay(400);
    // robotChassis.moveToPoint(7, -90, 1500);
    // robotChassis.waitUntilDone();

    pros::delay(300000);
}

void Control_Skill() {
    static pros::Task *clawTask = nullptr;
    clawTask = new pros::Task([] { ClawTaskWithDis(90, 600); });

    pros::Task posedisplay([] { DisPlayPose(); });

    Claw_close();
    pros::delay(2000);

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
                                {.minSpeed = 70, .earlyExitRange = 4});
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
    robotChassis.swingToHeading(320, lemlib::DriveSide::RIGHT, 800);
    robotChassis.moveToPoint(-22, -8, 1000, {.forwards = false});
    robotChassis.waitUntil(5);
    Lift.move_absolute(0, 300);
    robotChassis.waitUntilDone();
    Claw_open();
    pros::delay(200);

    /*
    指向对角线外侧pin&cup组合，开自动夹取
    */
    robotChassis.moveToPoint(-24, -5, 800,
                             {.minSpeed = 40, .earlyExitRange = 3});
    robotChassis.turnToHeading(35, 800);
    // 夹取不到跳调整速度，±5
    robotChassis.moveToPoint(-41, -16, 800,
                             {.forwards = false, .maxSpeed = 40});
    ClawTaskCk = 1;
    robotChassis.waitUntilDone();
    pros::delay(200);
}
