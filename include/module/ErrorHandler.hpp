#pragma once
#include <queue>
#include <mutex>
#include <atomic>
#include <condition_variable>
#include "CanDriver.hpp"
#include "MotorHandler.hpp"
#include "Logger.hpp"

#define MAX_ERROR_QUEUE_SIZE 10

class ErrorHandler{
public:
    ErrorHandler(CanDriver& canDriver, MotorHandler& motorHandler, Logger& logger, std::atomic<bool>& isShutdown)
    : canDriver_(canDriver), motorHandler_(motorHandler), logger_(logger), isShutdown_(isShutdown){}
    ~ErrorHandler() = default;
    void init();
    void deInit();
    void handle();
    void pushErrorQueue(std::exception_ptr);
    
private:
    CanDriver& canDriver_;
    MotorHandler& motorHandler_;
    Logger& logger_;
    std::atomic<bool>& isShutdown_;
    std::queue<std::exception_ptr> exceptionQueue_;
    std::mutex qLock_;
    std::condition_variable qEvent_;
};
