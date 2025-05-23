#include "LcmHandler.hpp"

int main(int argc, char **argv)
{
    lcm::LCM lc; // lcm 연결 확인 코드
    if (!lc.good())
    {
        cerr << "[ERROR] LCM initialization failed!" << endl;
        return 1;
    }

    LcmHandler handler; // 각 체널별로 데이터를 read하는 코드
    lc.subscribe(SQUAT_WALK_DECTECT, &LcmHandler::onMessageSquatWalk, &handler);
    lc.subscribe(GAIT_PHASE_DECTECT, &LcmHandler::onMessageGaitPhase, &handler);
    lc.subscribe(GROUND_SLOPE_DECTECT, &LcmHandler::onMessageGroundSlope, &handler);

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
