#include "LcmHandler.hpp"

void LcmHandler::processStateMessages()
{
    send_2::squat_walk sw = squat_walk_queue.frontAndPop();
    send_2::gait_phase gp = gait_phase_queue.frontAndPop();
    send_2::ground_slope gs = ground_slope_queue.frontAndPop();

    //TODO add log to track states
    std::cout << "queue size: sw " << squat_walk_queue.size() << " gp " << gait_phase_queue.size() << " gs " << ground_slope_queue.size() << std::endl;

    if(sw.action[0] == 1){
        // Squat
         condition = DEACTIVATE;
    }
    else{
        if(gp.values[1] == 2){
            // HS시 ACTIVATE
            condition = ACTIVATE;
            last_on_time = std::chrono::steady_clock::now();
            std::cout << "Actuator ACTIVATE" << std::endl;
        }
        else if(gp.values[1] == 1){
            // TO시 DEACTIVATE
            condition = DEACTIVATE;
        }
    }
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

void LcmHandler::checkTimeout()
{
    if (condition == ACTIVATE && isTimeOut()){
        std::cout << "Timeout reached. Switching to off state." << std::endl;
        condition = DEACTIVATE;
    }
}

bool LcmHandler::isTimeOut()
{
    return std::chrono::steady_clock::now() - last_on_time > std::chrono::milliseconds(timeout_duration_ms);
}

bool LcmHandler::isReadyToHandle()
{
    return (squat_walk_queue.size() > 0) && (gait_phase_queue.size() > 0) && (ground_slope_queue.size() > 0);
}