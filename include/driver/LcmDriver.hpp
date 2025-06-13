
#pragma once
#include <assert.h>
#include <chrono>
#include <iostream>
#include <thread>
#include <mutex>
#include <atomic>
#include <lcm/lcm-cpp.hpp>
#include "judgement_result.hpp"
#include "Logger.hpp"

#define JUDGEMENT_RESULT "JUDGEMENT_RESULT"

class LcmDriver
{
public:
    LcmDriver(lcm::LCM& lc, Logger& logger) : lc_(lc), logger_(logger), isShutdown_(false) {}
    int init();
    void run();
    void deInit();
    void onMessageJudgement();

private:
    lcm::LCM& lc_;
    Logger& logger_;
    send_6::judgement_result jr_;
    bool isShutdown_;
};
