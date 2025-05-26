#include "LcmHandler.hpp"

int main(int argc, char **argv)
{
    lcm::LCM lc;
    if (!lc.good())
    {
        std::cerr << "[ERROR] LCM initialization failed!" << std::endl;
        return 1;
    }

    LcmHandler handler;
    lc.subscribe(SQUAT_WALK_DETECT, &LcmHandler::onMessageSquatWalk, &handler);
    lc.subscribe(GAIT_PHASE_DETECT, &LcmHandler::onMessageGaitPhase, &handler);
    lc.subscribe(GROUND_SLOPE_DETECT, &LcmHandler::onMessageGroundSlope, &handler);

    std::thread lcm_thread([&lc](){
        while (true) {
            lc.handle();
        } 
    });

    while (true)
    {
        handler.checkTimeout();
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    lcm_thread.join();

    return 0;
}
