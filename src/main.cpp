#include "LcmHandler.hpp"
#include "Judgement.hpp"

inline void test(){
    //TODO "remove" this temporary test function
    lcm::LCM lc;
    if (!lc.good())
    {
        std::cerr << "[ERROR] LCM initialization failed!" << std::endl;
        return ;
    }

    send_2::squat_walk sw;
    sw.action[0] = 0;  // 조건: squat 아님
    lc.publish(SQUAT_WALK_DETECT, &sw);
    send_2::gait_phase gp;
    gp.values[1] = 2;
    lc.publish(GAIT_PHASE_DETECT, &gp);
    send_2::ground_slope gs;
    gs.value[0] = 0;
    lc.publish(GROUND_SLOPE_DETECT, &gs);
}

int main(int argc, char **argv)
{
    Judgement judgement;
    LcmHandler handler(judgement);
    handler.init();

    while (true)
    {
        test();
        handler.checkTimeout();
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    handler.deInit();

    return 0;
}
