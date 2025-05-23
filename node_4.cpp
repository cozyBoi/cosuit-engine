// g++ -o node_4 node_4.cpp -llcm -lpthread

#include <assert.h>
#include <chrono>
#include <iostream>
#include <thread>
#include <lcm/lcm-cpp.hpp>
#include "send_4/final_2.hpp"
#include "send_5/final_1.hpp"

using namespace std;
using namespace std::chrono;

class Handler
{
public:
    Handler() : is_on(false), timeout_duration(5000), condition(0), last_condition(0) {} // 주요 변수들

    void onMessageFinal1(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_4::final_2 *msg)
    {
        processStateMessage(msg->action[0]); // final_1에서 오는 데이터를 읽음
        std::cout << "Received message on channel final_2" << std::endl;
        std::cout << "squat or walk : " << msg->action[1] << std::endl;
    }

    void onMessageFinal2(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_5::final_1 *msg)
    {
        processStateMessage(msg->values[0]); // final_2에서 오는 데이터를 읽음
    }

    void checkTimeout() // timeout을 만들기 위해 만든 함수 5초가 넘을 경우 강제로 condition 2 설정
    {
        if (is_on && std::chrono::steady_clock::now() - last_on_time > std::chrono::milliseconds(timeout_duration))
        {
            std::cout << "Timeout reached. Switching to off state." << std::endl;
            is_on = false;
            condition = 2;
        }
    }

    int getCondition()
    {
        if (condition != last_condition)
        {
            last_condition = condition;
            return condition;
        }
        return -1;
    }

private:
    bool is_on;
    const int timeout_duration;
    int condition;
    int last_condition;
    std::chrono::steady_clock::time_point last_on_time;

    void processStateMessage(int value)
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
};

int main(int argc, char **argv)
{
    lcm::LCM lc; // lcm 연결 확인 코드
    if (!lc.good())
    {
        cerr << "[ERROR] LCM initialization failed!" << endl;
        return 1;
    }

    Handler handler; // 각 체널별로 데이터를 read하는 코드
    lc.subscribe("FINAL_2", &Handler::onMessageFinal1, &handler);
    lc.subscribe("FINAL_1", &Handler::onMessageFinal2, &handler);

    std::thread lcm_thread([&lc]()
                           {
        while (true) {
            lc.handle();
        } });

    while (true)
    {
        handler.checkTimeout();
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    lcm_thread.join();

    return 0;
}
