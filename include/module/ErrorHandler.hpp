#pragma once
#include <queue>
#include <mutex>
#include "Logger.hpp"

#define MAX_ERROR_QUEUE_SIZE 10

class ErrorHandler{
public:
    ErrorHandler(Logger& logger) : logger_(logger){}
    ~ErrorHandler() = default;

    void init();
    void deInit();
    void handle();
    void pushErrorQueue(std::exception_ptr);
private:
    Logger& logger_;
    std::queue<std::exception_ptr> exceptionQueue_;
    std::mutex qLock_;
};