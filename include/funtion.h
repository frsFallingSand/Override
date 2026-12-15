#pragma once

#include "robot-config.h"
#include <queue>

// 爪子开关
extern bool ClawState; // 爪子开关的状态， 0开1关
void Claw_open();
void Claw_close();
void Disupdate(pros::Distance clawdis);
float distanceMedian();
extern bool ClawTaskCk;
void ClawTaskWithDis(int threshold);
extern bool Liftbusy;

extern bool PickUpState;
extern bool PickCk;
void PickUpTask();
