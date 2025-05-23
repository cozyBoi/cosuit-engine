// g++ -o node_4 node_4.cpp -llcm -lpthread
#include "node_4.hpp"


void Handler::onMessageFinal1(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_4::final_2 *msg)
{
    processStateMessage(msg->action[0]); // final_1에서 오는 데이터를 읽음
    std::cout << "Received message on channel final_2" << std::endl;
    std::cout << "squat or walk : " << msg->action[1] << std::endl;
}

void Handler::onMessageFinal2(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_5::final_1 *msg)
{
    processStateMessage(msg->values[0]); // final_2에서 오는 데이터를 읽음
}

void Handler::checkTimeout() // timeout을 만들기 위해 만든 함수 5초가 넘을 경우 강제로 condition 2 설정
{
    if (is_on && std::chrono::steady_clock::now() - last_on_time > std::chrono::milliseconds(timeout_duration))
    {
        std::cout << "Timeout reached. Switching to off state." << std::endl;
        is_on = false;
        condition = 2;
    }
}

int Handler::getCondition()
{
    if (condition != last_condition)
    {
        last_condition = condition;
        return condition;
    }
    return -1;
}

void Handler::processStateMessage(int value)
{
    if (value == 0)
        return;
    if (value == 2) // final_2에서 오는 값은 2가 activate, 1이 deactivae이기에 다음과 같이 설정
    {
        is_on = true;
        last_on_time = std::chrono::steady_clock::now();
        condition = 1;
        std::cout << "Switching to ON state from channel." << std::endl;
    }
    else if (value == 1 && is_on)
    {
        is_on = false;
        condition = 2;
        std::cout << "Switching to OFF state from channel." << std::endl;
    }
}