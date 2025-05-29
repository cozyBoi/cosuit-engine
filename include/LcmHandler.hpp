
#pragma once
#include <assert.h>
#include <chrono>
#include <iostream>
#include <thread>
#include <mutex>
#include <atomic>
#include "SyncQueue.hpp"
#include <lcm/lcm-cpp.hpp>
#include "squat_walk.hpp"
#include "gait_phase.hpp"
#include "ground_slope.hpp"
#include "gait_phase_2.hpp"
#include "ground_angle.hpp"
#include "Judgement.hpp"
#include "judgement_result.hpp"

#define SQUAT_WALK_DETECT "SQUAT_WALK"
#define GAIT_PHASE_DETECT "GAIT_PHASE"
#define GROUND_SLOPE_DETECT "GROUND_SLOPE"
#define GAIT_PHASE_DETECT_2 "GAIT_PHASE_2"
#define GROUND_ANGLE_DETECT "GROUND_ANGLE"
#define JUDGEMENT_RESULT "JUDGEMENT_RESULT"

enum control_condition{
    ERROR,
    DEACTIVATE,
    ACTIVATE
};

class LcmHandler
{
public:
    LcmHandler(Judgement& judgement) : timeout_duration_ms(5000), condition(DEACTIVATE), isShutdown(false), judgement(judgement) {}
    void init();
    void deInit();
    control_condition getCondition();
    void onMessageSquatWalk(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_2::squat_walk *msg);
    void onMessageGaitPhase(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_2::gait_phase *msg);
    void onMessageGroundSlope(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_2::ground_slope *msg);
    void onMessageGaitPhase2(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_2::gait_phase_2 *msg);
    void onMessageGroundAngle(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_2::ground_angle *msg);
    void checkTimeout();

private:
    lcm::LCM lc;
    Judgement& judgement;
    send_2::judgement_result jr;
    std::thread polling_thread;
    std::atomic<bool> isShutdown {false};
    const int timeout_duration_ms;
    control_condition condition;
    std::chrono::steady_clock::time_point last_on_time;
    std::mutex handler_lock;

    SyncQueue<send_2::squat_walk> squat_walk_queue;
    SyncQueue<send_2::gait_phase> gait_phase_queue;
    SyncQueue<send_2::ground_slope> ground_slope_queue;
    SyncQueue<send_2::gait_phase_2> gait_phase_2_queue;
    SyncQueue<send_2::ground_angle> ground_angle_queue;

    void processStateMessages();
    bool isReadyToHandle();
    bool isTimeOut();
};
