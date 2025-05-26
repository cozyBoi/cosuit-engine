#include "LcmHandler.hpp"

inline void test(){
    lcm::LCM lc;
    if (!lc.good())
    {
        std::cerr << "[ERROR] LCM initialization failed!" << std::endl;
        return ;
    }

    std::thread lcm_thread2([&lc](){
        send_2::squat_walk sw;
        sw.action[0] = 0;  // 조건: squat 아님
        while (true) {
            lc.publish(SQUAT_WALK_DETECT, &sw);
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        } 
    });

    std::thread lcm_thread3([&lc](){
        send_2::gait_phase gp;
        gp.values[1] = 2;
        while (true) {
            lc.publish(GAIT_PHASE_DETECT, &gp);
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        } 
    });

    std::thread lcm_thread4([&lc](){
        send_2::ground_slope gs;
        gs.value[0] = 0;
        while (true) {
            lc.publish(GROUND_SLOPE_DETECT, &gs);
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        } 
    });

    lcm_thread2.join();
    lcm_thread3.join();
    lcm_thread4.join();
}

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

    test();

    while (true)
    {
        handler.checkTimeout();
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    lcm_thread.join();

    return 0;
}
