
#include <assert.h>
#include <chrono>
#include <iostream>
#include <thread>
#include <lcm/lcm-cpp.hpp>
#include "send_4/final_2.hpp"
#include "send_5/final_1.hpp"

class Handler
{
public:
    Handler() : is_on(false), timeout_duration(5000), condition(0), last_condition(0) {} // 주요 변수들
    void onMessageFinal1(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_4::final_2 *msg);
    void onMessageFinal2(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const send_5::final_1 *msg);
    void checkTimeout(); // timeout을 만들기 위해 만든 함수 5초가 넘을 경우 강제로 condition 2 설정
    int getCondition();

private:
    bool is_on;
    const int timeout_duration;
    int condition;
    int last_condition;
    std::chrono::steady_clock::time_point last_on_time;

    void processStateMessage(int value);
};
