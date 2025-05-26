
#include <assert.h>
#include <chrono>
#include <iostream>
#include <thread>
#include <mutex>
#include "SyncQueue.hpp"
#include <lcm/lcm-cpp.hpp>
#include "send_2/squat_walk.hpp"
#include "send_2/gait_phase.hpp"
#include "send_2/ground_slope.hpp"

#define SQUAT_WALK_DECTECT "SQUAT_WALK"
#define GAIT_PHASE_DECTECT "GAIT_PHASE"
#define GROUND_SLOPE_DECTECT "GROUND_SLOPE"

enum control_condition{
    ERROR,
    DEACTIVATE,
    ACTIVATE
};

class LcmHandler
{
public:
    LcmHandler() : timeout_duration_ms(5000), condition(DEACTIVATE) {}
    void onMessageSquatWalk(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_2::squat_walk *msg);
    void onMessageGaitPhase(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_2::gait_phase *msg);
    void onMessageGroundSlope(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_2::ground_slope *msg);
    void checkTimeout();

private:
    const int timeout_duration_ms;
    control_condition condition;
    std::chrono::steady_clock::time_point last_on_time;
    std::mutex handler_lock;

    SyncQueue<send_2::squat_walk> squat_walk_queue;
    SyncQueue<send_2::gait_phase> gait_phase_queue;
    SyncQueue<send_2::ground_slope> ground_slope_queue;

    void processStateMessages();
    bool isReadyToHandle();
    void isTimeOut();
};
