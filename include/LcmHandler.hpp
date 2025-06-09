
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
#include "Logger.hpp"

#define SQUAT_WALK_DETECT "SQUAT_WALK"
#define GAIT_PHASE_DETECT "GAIT_PHASE"
#define GROUND_SLOPE_DETECT "GROUND_SLOPE"
#define GAIT_PHASE_DETECT_2 "GAIT_PHASE_2"
#define GROUND_ANGLE_DETECT "GROUND_ANGLE"

#define JUDGEMENT_RESULT "JUDGEMENT_RESULT"

class LcmHandler
{
public:
    LcmHandler(lcm::LCM& lc, Judgement& judgement, Logger& logger) : lc(lc), isShutdown(false), judgement(judgement), logger(logger) {}
    bool init();
    void deInit();
    bool isShutdownCheck();
    void onMessageSquatWalk(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_2::squat_walk *msg);
    void onMessageGaitPhase(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_4::gait_phase *msg);
    void onMessageGroundSlope(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_5::ground_slope *msg);
    void onMessageGaitPhase2(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_3::gait_phase_2 *msg);
    void onMessageGroundAngle(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const shap_1::ground_angle  *msg);

private:
    lcm::LCM& lc;
    Judgement& judgement;
    Logger& logger;
    send_6::judgement_result jr;
    std::thread polling_thread;
    std::atomic<bool> isShutdown {false};
    std::mutex handler_lock;

    SyncQueue<send_2::squat_walk> squat_walk_queue;
    SyncQueue<send_4::gait_phase> gait_phase_queue;
    SyncQueue<send_5::ground_slope> ground_slope_queue;
    SyncQueue<send_3::gait_phase_2> gait_phase_2_queue;
    SyncQueue<shap_1::ground_angle> ground_angle_queue;

    void processStateMessages();
    bool isReadyToHandle();
};
