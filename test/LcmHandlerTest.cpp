#include <gtest/gtest.h>
#include <lcm/lcm-cpp.hpp>
#include <thread>
#include <chrono>
#include <mutex>
#include "LcmHandler.hpp"
#include "squat_walk.hpp"
#include "gait_phase.hpp"
#include "ground_slope.hpp"
#include "gait_phase_2.hpp"
#include "ground_angle.hpp"

class LcmHandlerTest : public testing::Test {
protected:
    lcm::LCM lc;
    Judgement judgement;
    LcmHandler lcmHandler;
    std::mutex mtx;
    std::condition_variable cv;
    std::atomic<bool> isJudged;

    LcmHandlerTest() : lcmHandler(lc, judgement), isJudged(false) {
        lcmHandler.init();
        lc.subscribe(JUDGEMENT_RESULT, &LcmHandlerTest::onMessageJudgement, this);
    }

    ~LcmHandlerTest(){
        lcmHandler.deInit();
    }

    void SetUp() override {
    }

    void onMessageJudgement(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_2::judgement_result *msg){ 
        std::lock_guard<std::mutex> lock(mtx);
        isJudged = true;
        cv.notify_one();
    }
};

TEST_F(LcmHandlerTest, SYNCHRONIZED_DATAS_CHANGE_JUDGEMENT) {
    send_2::squat_walk sw;
    send_2::gait_phase gp;
    send_2::ground_slope gs;
    send_2::gait_phase_2 gp2;
    send_2::ground_angle ga;
    
    lcmHandler.onMessageSquatWalk(nullptr, SQUAT_WALK_DETECT, &sw);
    lcmHandler.onMessageGaitPhase(nullptr, GAIT_PHASE_DETECT, &gp);
    lcmHandler.onMessageGroundSlope(nullptr, GROUND_SLOPE_DETECT, &gs);
    lcmHandler.onMessageGaitPhase2(nullptr, GAIT_PHASE_DETECT_2, &gp2);
    lcmHandler.onMessageGroundAngle(nullptr, GROUND_ANGLE_DETECT, &ga);

    std::unique_lock<std::mutex> lock(mtx);
    bool success = cv.wait_for(lock, std::chrono::milliseconds(500), [&]() {
        return isJudged.load();
    });

    ASSERT_TRUE(isJudged);
}