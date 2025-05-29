#include "LcmHandler.hpp"

void LcmHandler::processStateMessages()
{
    send_2::squat_walk sw = squat_walk_queue.frontAndPop();
    send_2::gait_phase gp = gait_phase_queue.frontAndPop();
    send_2::ground_slope gs = ground_slope_queue.frontAndPop();
    send_2::gait_phase_2 gp2 = gait_phase_2_queue.frontAndPop();
    send_2::ground_angle ga = ground_angle_queue.frontAndPop();

    std::cout << "queue size: sw " << squat_walk_queue.size() << " gp " << gait_phase_queue.size() 
    << " gs " << ground_slope_queue.size() << " gp2 " << gait_phase_2_queue.size() 
    << " ga " << ground_angle_queue.size() << std::endl;

    jr.event[0] = judgement.leg(gp);
    jr.event[1] = judgement.gaitPhase(gp, gp2);
    jr.event[2] = judgement.ground(ga);
    jr.event[3] = judgement.upDown(gp);

    lc.publish(JUDGEMENT_RESULT, &jr);
}

void LcmHandler::onMessageSquatWalk(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_2::squat_walk *msg)
{
    // 프로세스하는동안 push 하는 것 방지
    std::lock_guard<std::mutex> g(handler_lock);
    squat_walk_queue.push(*msg);
    if(isReadyToHandle()){
        processStateMessages();
    }
}

void LcmHandler::onMessageGaitPhase(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_2::gait_phase *msg)
{
    std::lock_guard<std::mutex> g(handler_lock);
    gait_phase_queue.push(*msg);
    if(isReadyToHandle()){
        processStateMessages();
    }
}

void LcmHandler::onMessageGroundSlope(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_2::ground_slope *msg)
{
    std::lock_guard<std::mutex> g(handler_lock);
    ground_slope_queue.push(*msg);
    if(isReadyToHandle()){
        processStateMessages();
    }
}

void LcmHandler::onMessageGaitPhase2(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_2::gait_phase_2 *msg)
{
    std::lock_guard<std::mutex> g(handler_lock);
    gait_phase_2_queue.push(*msg);
    if(isReadyToHandle()){
        processStateMessages();
    }
}

void LcmHandler::onMessageGroundAngle(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_2::ground_angle *msg)
{
    std::lock_guard<std::mutex> g(handler_lock);
    ground_angle_queue.push(*msg);
    if(isReadyToHandle()){
        processStateMessages();
    }
}

void LcmHandler::init(){
    if (!lc.good())
    {
        std::cerr << "[ERROR] LCM initialization failed!" << std::endl;
        return;
    }

    lc.subscribe(SQUAT_WALK_DETECT, &LcmHandler::onMessageSquatWalk, this);
    lc.subscribe(GAIT_PHASE_DETECT, &LcmHandler::onMessageGaitPhase, this);
    lc.subscribe(GROUND_SLOPE_DETECT, &LcmHandler::onMessageGroundSlope, this);
    lc.subscribe(GAIT_PHASE_DETECT_2, &LcmHandler::onMessageGaitPhase2, this);
    lc.subscribe(GROUND_ANGLE_DETECT, &LcmHandler::onMessageGroundAngle, this);

    isShutdown = false;

    polling_thread = std::thread([this](){
        while (!isShutdown) {
            lc.handle();
        }
    });
}

void LcmHandler::deInit(){
    isShutdown = true;
    polling_thread.join();
}

void LcmHandler::checkTimeout()
{
    if (condition == ACTIVATE && isTimeOut()){
        std::cout << "Timeout reached. Switching to off state." << std::endl;
        condition = DEACTIVATE;
    }
}

control_condition LcmHandler::getCondition(){
    return condition;
}

bool LcmHandler::isTimeOut()
{
    return std::chrono::steady_clock::now() - last_on_time > std::chrono::milliseconds(timeout_duration_ms);
}

bool LcmHandler::isReadyToHandle()
{
    return (squat_walk_queue.size() > 0) && (gait_phase_queue.size() > 0) && (ground_slope_queue.size() > 0) && (gait_phase_2_queue.size() > 0) && (ground_angle_queue.size() > 0);
}