#include "function.h"
#include "liblvgl/llemu.hpp"
#include "robot-config.h"

void tip_action(bool trigger, std::string str, int line) {
    if (trigger) {
        pros::lcd::set_text(line, str);
    } else {
        pros::lcd::clear_line(line);
    }
}

short calc_d2v() {
    int d = distance.get_distance();
    int s = 127;
    if (d > 10)
        s = 127 - 0.01 * d;
    if (s < 0)
        s = 0;
    return s;
}

short calc_c2v() { auto c = optical.get_rgb(); }
