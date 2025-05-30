#pragma once
#include "squat_walk.hpp"
#include "gait_phase.hpp"
#include "ground_slope.hpp"
#include "gait_phase_2.hpp"
#include "ground_angle.hpp"

#define STAIR_UP_MIN 18
#define SLOPE_UP_MIN 4
#define SLOPE_DOWN_MIN -4
#define STAIR_DOWN_MIN -18

class Judgement{
public:
    int leg(send_2::gait_phase gp);
    int gaitPhase(send_2::gait_phase gp, send_2::gait_phase_2 gp2);
    int ground(send_2::ground_angle ga);
    int upDown(send_2::gait_phase gp, send_2::ground_slope gs);
};