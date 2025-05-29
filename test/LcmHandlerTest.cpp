#include <gtest/gtest.h>
#include <lcm/lcm-cpp.hpp>
#include <thread>
#include <chrono>
#include "LcmHandler.hpp"
#include "squat_walk.hpp"
#include "gait_phase.hpp"
#include "ground_slope.hpp"

class LcmHandlerTest : public testing::Test {
protected:
    Judgement judgement;
    LcmHandler lcmHandler;

    LcmHandlerTest() : lcmHandler(judgement) {}
    void SetUp() override {
    }
};

TEST_F(LcmHandlerTest, HS_STATE_MAKE_ACTIVATE_CONDITION) {
    send_2::squat_walk sw;
    send_2::gait_phase gp;
    send_2::ground_slope gs;
    sw.action[0] = 0;
    gp.values[1] = 2;
    gs.value[0] = 0;
    
    lcmHandler.onMessageSquatWalk(nullptr, SQUAT_WALK_DETECT, &sw);
    lcmHandler.onMessageGaitPhase(nullptr, GAIT_PHASE_DETECT, &gp);
    lcmHandler.onMessageGroundSlope(nullptr, GROUND_SLOPE_DETECT, &gs);

    ASSERT_EQ(lcmHandler.getCondition(), control_condition::ACTIVATE);
}

TEST_F(LcmHandlerTest, TO_STATE_MAKE_DEACTIVATE_CONDITION) {
    send_2::squat_walk sw;
    send_2::gait_phase gp;
    send_2::ground_slope gs;
    sw.action[0] = 0;
    gp.values[1] = 1;
    gs.value[0] = 0;
    
    lcmHandler.onMessageSquatWalk(nullptr, SQUAT_WALK_DETECT, &sw);
    lcmHandler.onMessageGaitPhase(nullptr, GAIT_PHASE_DETECT, &gp);
    lcmHandler.onMessageGroundSlope(nullptr, GROUND_SLOPE_DETECT, &gs);

    ASSERT_EQ(lcmHandler.getCondition(), control_condition::DEACTIVATE);
}

TEST_F(LcmHandlerTest, CONDITION_CHANGED_WITH_SAME_DURATIONS) {
    send_2::squat_walk sw;
    send_2::gait_phase gp;
    send_2::ground_slope gs;
    sw.action[0] = 0;
    gp.values[1] = 1;
    gs.value[0] = 0;
    
    std::thread sw_publisher([&](){
        for(int i = 0; i < 10; i++){
            lcmHandler.onMessageSquatWalk(nullptr, SQUAT_WALK_DETECT, &sw);
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    });

    std::thread gp_publisher([&](){
        for(int i = 0; i < 10; i++){
            lcmHandler.onMessageGaitPhase(nullptr, GAIT_PHASE_DETECT, &gp);
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            gp.values[1] = gp.values[1] == 1 ? 2 : 1;
        }
    });

    std::thread gs_publisher([&](){
        for(int i = 0; i < 10; i++){
            lcmHandler.onMessageGroundSlope(nullptr, GROUND_SLOPE_DETECT, &gs);
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(1100));
    sw_publisher.join();
    gp_publisher.join();
    gs_publisher.join();

    ASSERT_EQ(lcmHandler.getCondition(), control_condition::ACTIVATE);
}

TEST_F(LcmHandlerTest, CONDITION_CHANGED_WITH_DIFFERENT_DURATIONS) {
    send_2::squat_walk sw;
    send_2::gait_phase gp;
    send_2::ground_slope gs;
    sw.action[0] = 0;
    gp.values[1] = 1;
    gs.value[0] = 0;
    
    std::thread sw_publisher([&](){
        for(int i = 0; i < 10; i++){
            lcmHandler.onMessageSquatWalk(nullptr, SQUAT_WALK_DETECT, &sw);
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    });

    std::thread gp_publisher([&](){
        for(int i = 0; i < 5; i++){
            lcmHandler.onMessageGaitPhase(nullptr, GAIT_PHASE_DETECT, &gp);
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
            gp.values[1] = gp.values[1] == 1 ? 2 : 1;
        }
    });

    std::thread gs_publisher([&](){
        for(int i = 0; i < 5; i++){
            lcmHandler.onMessageGroundSlope(nullptr, GROUND_SLOPE_DETECT, &gs);
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
        }
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(1100));
    sw_publisher.join();
    gp_publisher.join();
    gs_publisher.join();

    ASSERT_EQ(lcmHandler.getCondition(), control_condition::DEACTIVATE);
}