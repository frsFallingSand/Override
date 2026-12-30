#include "lemlib/chassis/chassis.hpp"
#include "pros/distance.hpp"
#include "pros/motor_group.hpp"

// 遥控器定义
extern pros::Controller Master;
// 底盘端口

extern pros::MotorGroup L;
extern pros::MotorGroup R;

// intake
extern pros::Motor intake;
// ClawDis
extern pros::Distance ClawDis;
// 水平dis
extern pros::Distance LevelDis;

// 抬升
extern pros::MotorGroup Lift;

extern pros::IMU imu;
extern pros::Rotation horizontal_encoder; // 水平编码器
extern pros::Rotation vertical_encoder;   // 垂直编码器

// 转动Toggle电机
extern pros::Motor Toggle;

// 爪子
extern pros::adi::DigitalOut Claw;
// 拾取
extern pros::adi::DigitalOut pick_up;
// Toggle气缸
extern pros::adi::DigitalOut ToggleCylinder;
// 消分
extern pros::adi::DigitalOut Eliminate;

// Lemlib底盘
extern lemlib::Chassis robotChassis;
