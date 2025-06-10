#include <iostream>
#include <lcm/lcm-cpp.hpp>
#include <chrono>
#include <thread>
#include "squat_walk.hpp"
#include "gait_phase_2.hpp"
#include "ground_angle.hpp"

int main() {
    lcm::LCM lc;
    if (!lc.good()) {
        std::cerr << "LCM init failed" << std::endl;
        return 1;
    }

    send_2::squat_walk sw;
    send_3::gait_phase_2 gp2;
    shap_1::ground_angle ga;

    sw.timestamp = std::chrono::system_clock::now().time_since_epoch().count();
    sw.isSquat = 0;

    gp2.timestamp = std::chrono::system_clock::now().time_since_epoch().count();
    gp2.isNormalWalk = 1;
    gp2.isStoped = 0;

    ga.timestamp = std::chrono::system_clock::now().time_since_epoch().count();
    ga.angle = 1;

    lc.publish("SQUAT_WALK", &sw);
    lc.publish("GAIT_PHASE_2", &gp2);
    lc.publish("GROUND_ANGLE", &ga);
    std::cout << "[Rule Based Module] send success!\n";

    return 0;
}
