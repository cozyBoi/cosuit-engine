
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

#define SQUAT_WALK_DETECT "SQUAT_WALK"
#define GAIT_PHASE_DETECT "GAIT_PHASE"
#define GROUND_SLOPE_DETECT "GROUND_SLOPE"

enum control_condition{
    ERROR,
    DEACTIVATE,
    ACTIVATE
};

class LcmHandler
{
public:
    LcmHandler() : timeout_duration_ms(5000), condition(DEACTIVATE), isShutdown(false) {}
    void init();
    void deInit();
    control_condition getCondition();
    void onMessageSquatWalk(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_2::squat_walk *msg);
    void onMessageGaitPhase(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_2::gait_phase *msg);
    void onMessageGroundSlope(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_2::ground_slope *msg);
    void checkTimeout();

private:
    lcm::LCM lc;
    std::thread polling_thread;
    std::atomic<bool> isShutdown {false};
    const int timeout_duration_ms;
    control_condition condition;
    std::chrono::steady_clock::time_point last_on_time;
    std::mutex handler_lock;

    SyncQueue<send_2::squat_walk> squat_walk_queue;
    SyncQueue<send_2::gait_phase> gait_phase_queue;
    SyncQueue<send_2::ground_slope> ground_slope_queue;

    void processStateMessages();
    bool isReadyToHandle();
    bool isTimeOut();
};
