#include "LcmHandler.hpp"

void LcmHandler::onMessageSquatWalk(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_2::squat_walk *msg)
{
    processStateMessage(msg->action[0]);
}

void LcmHandler::onMessageGaitPhase(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_2::gait_phase *msg)
{
    processStateMessage(msg->action[0]);
}

void LcmHandler::onMessageGroundSlope(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_2::ground_slope *msg)
{
    processStateMessage(msg->action[0]);
}

void LcmHandler::checkTimeout() // timeout을 만들기 위해 만든 함수 5초가 넘을 경우 강제로 condition 2 설정
{
    if (is_on && isTimeOut())
    {
        std::cout << "Timeout reached. Switching to off state." << std::endl;
        is_on = false;
        condition = 2;
    }
}

void LcmHandler::isTimeOut(){
    return std::chrono::steady_clock::now() - last_on_time > std::chrono::milliseconds(timeout_duration);
}

control_condition LcmHandler::toControlCondition(int value){
    switch (value){
        case 1: return DEACTIVATE;
        case 2: return ACTIVATE;
        default: return ERROR;
    }
}

void LcmHandler::processStateMessage(int value)
{
    control_condition condition = toControlCondition(value);
    if (condition == ERROR)
        return;
    if (condition == ACTIVATE) // final_2에서 오는 값은 2가 activate, 1이 deactivae이기에 다음과 같이 설정
    {
        is_on = true;
        last_on_time = std::chrono::steady_clock::now();
        condition = 1;
        std::cout << "Switching to ON state from channel." << std::endl;
    }
    else if (condition == DEACTIVATE && is_on)
    {
        is_on = false;
        condition = 2;
        std::cout << "Switching to OFF state from channel." << std::endl;
    }
}