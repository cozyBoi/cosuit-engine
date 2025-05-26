#include <gtest/gtest.h>
#include <lcm/lcm-cpp.hpp>
#include "LcmHandler.hpp"
#include "squat_walk.hpp"
#include "gait_phase.hpp"
#include "ground_slope.hpp"

class LcmHandlerTest : public testing::Test {
protected:
    void SetUp() override {
    }
    LcmHandler lcmHandler;
};

TEST_F(LcmHandlerTest, HSMakeActivateState) {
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