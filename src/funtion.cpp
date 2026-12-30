#include "funtion.h"

// 0 off 1 on
bool ClawState = 0;
void Claw_open() {
    Claw.set_value(0);
    ClawState = 0;
}

void Claw_close() {
    Claw.set_value(1);
    ClawState = 1;
}

// 双端队列取均值,拿最近的7组数据
std::deque<float> dis_buf;
void update_dis(pros::Distance clawdis) {
    float d = clawdis.get_distance();
    if (d > 0 && d <= 2000) {
        dis_buf.push_back(d);
        if (dis_buf.size() > 5)
            dis_buf.pop_front();
    } else {
        dis_buf.clear();
    }
}
// 排序后拿中值
float get_disMed() {
    if (dis_buf.empty())
        return -1;
    std::vector<float> t(dis_buf.begin(), dis_buf.end());
    std::sort(t.begin(), t.end());
    return t[t.size() / 2];
}

uint32_t lastClawTime = 0;
bool ClawTaskCk = 0; // Trigger
bool Liftbusy = 0;
// threshold is the distance to claw
void ClawTaskWithDis(int threshold, int height) {
    bool lastClawTaskCk = false;
    while (1) {
        // Rising-edge
        if (ClawTaskCk && !lastClawTaskCk) {
            dis_buf.clear();
        }
        lastClawTaskCk = ClawTaskCk;

        update_dis();
        float d = get_disMed();
        uint32_t now = pros::millis();

        if (ClawState == 0 && d >= 10 && d <= threshold && ClawTaskCk &&
            now - lastClawTime >= 2000) {
            Liftbusy = 1;
            Claw_close();
            lastClawTime = now;
            pros::delay(80);

            Lift.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
            Lift.move_absolute(height, 600);
            pros::delay(200);

            Liftbusy = 0;
            ClawTaskCk = 0;
            lastClawTaskCk = false;
            dis_buf.clear();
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
