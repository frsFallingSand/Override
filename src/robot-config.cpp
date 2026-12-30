#include "robot-config.h"

// 遥控器定义
pros::Controller Master(pros::E_CONTROLLER_MASTER);
// 底盘端口
std::vector<std::int8_t> R_ports = {11, 12, 13};
std::vector<std::int8_t> L_ports = {-17, -18, -19};
pros::MotorGroup L(L_ports, pros::MotorGears::blue, pros::MotorUnits::deg);
pros::MotorGroup R(R_ports, pros::MotorGears::blue, pros::MotorUnits::deg);

// intake
pros::Motor intake(-2, pros::v5::MotorGears::green,
                   pros::v5::MotorEncoderUnits::deg);
// ClawDis
pros::Distance ClawDis(15);
// 水平dis
pros::Distance LevelDis(9);

// 抬升
pros::MotorGroup Lift({-3, 8}, pros::MotorGears::blue, pros::MotorUnits::deg);

pros::IMU imu(4);
pros::Rotation horizontal_encoder(-16); // 水平编码器
pros::Rotation vertical_encoder(-14);   // 垂直编码器

// 转动Toggle电机
pros::Motor Toggle(7, pros::MotorGears::green, pros::MotorUnits::deg);

// 爪子
pros::adi::DigitalOut Claw('G', false);
// 拾取
pros::adi::DigitalOut pick_up('H', false);
// Toggle气缸
pros::adi::DigitalOut ToggleCylinder('C', true);
// 消分
pros::adi::DigitalOut Eliminate('D', false);

/*
定义lemlib的传动系统
*/
lemlib::Drivetrain
    drivetrain(&L, &R,
               11.8,                       // 轮距，inch
               lemlib::Omniwheel::NEW_325, // 轮子直径
               450, // 轮上的RPM，根据底盘的齿轮比以及电机组类型去求
               2 // 水平漂移
    );

/*
定义lemlib的行程轮
 */
// 水平行程轮
lemlib::TrackingWheel
    horizontal_tracking_wheel(&horizontal_encoder,
                              lemlib::Omniwheel::NEW_2, // 行程轮的枚举类
                              0 // 偏移量   前正后负inch
    );
// 垂直行程轮
lemlib::TrackingWheel
    vertical_tracking_wheel(&vertical_encoder,
                            lemlib::Omniwheel::NEW_2, // 行程轮的枚举类
                            1.77 // 偏移量    左负右正
    );

/*
配置limlib的里程计
如果都不安装里程计，全部传入空指针
但是不会影响最后robotChassis中的函数调用
*/
lemlib::OdomSensors odometer(&vertical_tracking_wheel, // 第一组垂直行程轮
                             nullptr, // 第二组垂直行程轮，如果没有转入空指针
                             &horizontal_tracking_wheel, // 第一组水平行程轮
                             nullptr, // 第二组水平行程轮，如果没有转入空指针
                             &imu);

// 侧向PID控制器
lemlib::ControllerSettings lateral_controller(10, // 10
                                              0,  //
                                              9,  //
                                              3,  // 防饱和
                                              1,  // 最小误差，单位为inch
                                              100, // 最小的超时时间，单位为毫秒
                                              2,   // 最大误差，单位为inch
                                              500, // 最大的超时时间，单位为毫秒
                                              0    // 最大加速度
);

// 角度PID控制器
lemlib::ControllerSettings angular_controller(1.8, //
                                              0,   //
                                              12,  //
                                              3,   // 防饱和
                                              1,   // 最小误差，单位为度
                                              100, // 最小的超时时间，单位为毫秒
                                              3, // 最大误差，单位为度
                                              0, // 最大的超时时间，单位为毫秒
                                              0  // 最大加速度
);

// input curve for throttle input during driver control
lemlib::ExpoDriveCurve
    throttleCurve(10,   // joystick deadband out of 127
                  8,    // minimum output where drivetrain will move out of 127
                  1.003 // expo curve gain
                        // 1.021
    );

// input curve for steer input during driver control
lemlib::ExpoDriveCurve
    steerCurve(10, // joystick deadband out of 127
               5,  // minimum output where drivetrain will move out of 127
               1   // expo curve gain
                   // 1.021
    );
/*
定义个机器人底盘
*/
lemlib::Chassis robotChassis(drivetrain, lateral_controller, angular_controller,
                             odometer, &throttleCurve, &steerCurve);
