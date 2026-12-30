#pragma once

#include "robot-config.h"
#include <queue>

extern bool ClawState;
void Claw_open();
void Claw_close();
void update_dis(pros::Distance clawdis = ClawDis);
float get_disMed();
extern bool ClawTaskCk;
void ClawTaskWithDis(int threshold, int height);
extern bool Liftbusy;

extern bool PickUpState;
extern bool PickCk;
void PickUpTask();
