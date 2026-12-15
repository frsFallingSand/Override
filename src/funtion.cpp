#include "funtion.h"

// 爪子开关
bool ClawState = 0; // 爪子开关的状态， 0开1关
void Claw_open() {
    Claw.set_value(0);
    ClawState = 0;
}

void Claw_close() {
    Claw.set_value(1);
    ClawState = 1;
}

/**
 * 双端队列取均值,拿最近的7组数据
 * 排序后拿中值
 */
std::deque<float> dis_buf; // 双端队列存距离数据
// 传入一个距离传感器，刷新dis_buf的数据，据说距离传感器的刷新率是30ms，5个数据就要150ms才可以覆盖？？
void Disupdate(pros::Distance clawdis) {
    float d = clawdis.get_distance();
    if (d > 0) {
        dis_buf.push_back(d);
        if (dis_buf.size() > 5)
            dis_buf.pop_front();
    }
}
// 获取dis_buf的中值
float distanceMedian() {
    if (dis_buf.empty())
        return -1;
    std::vector<float> tmp(dis_buf.begin(), dis_buf.end());
    std::sort(tmp.begin(), tmp.end());
    return tmp[tmp.size() / 2];
}

/*

threshold 爪子距离传感器的阈值
*/
uint32_t lastClawTime = 0; // 时间戳，防止抓住不放
bool ClawTaskCk = 0; // 单纯一个开关，在自动的时候，把ClawTaskCk改为1去触发线程
bool Liftbusy = 0; // 抬升电机是否在忙碌
void ClawTaskWithDis(int threshold) {
    while (1) {
        Disupdate(ClawDis);
        float d = distanceMedian();
        if (ClawState == 0 && d >= 10 && d <= threshold && ClawTaskCk) {
            uint32_t now = pros::millis();
            if (now - lastClawTime >= 2000) {
                Liftbusy = 1;
                Claw_close();
                pros::delay(80);
                lastClawTime = now;
                Lift.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
                Lift.move_absolute(600, 600);
                pros::delay(200);
                Liftbusy = 0;
                ClawTaskCk = 0;
            }
        }
        pros::delay(10);
    }
}

// 拾取状态
bool PickUpState = 0;
bool PickCk = 0;
void PickUpTask() {
    while (1) {
        if (PickUpState == 0 && PickCk) {
            // 抬升到预设位置
            PickCk = false;
            Liftbusy = 1;
            Lift.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
            Lift.move_absolute(600, 600);
            pros::delay(500);
            Liftbusy = 0;
            PickUpState = 1;
        } else if (PickUpState == 1 && PickCk) {
            // 拾取
            PickCk = false;
            Liftbusy = 1;
            pick_up.set_value(1);
            Claw_open();
            pros::delay(200);
            Lift.move_absolute(450, 600);
            pros::delay(250);
            Claw_close();
            pros::delay(100);
            Lift.move_absolute(1200, 600);
            pros::delay(100);
            pick_up.set_value(0);
            pros::delay(100);
            Liftbusy = 0;
            PickUpState = 0;
        }
        pros::delay(10);
    }
}
