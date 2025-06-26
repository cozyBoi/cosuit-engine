#pragma once
#include <queue>
#include <mutex>
#include <atomic>
#include <condition_variable>
#include "CanDriver.hpp"
#include "MotorHandler.hpp"
#include "Logger.hpp"
#include "EngineState.hpp"
#include "IErrorSink.hpp"
#include "IEmergencyStopStrategy.hpp"
#include "IRecoveryStrategy.hpp"
#include "StateContext.hpp"

#define MAX_ERROR_QUEUE_SIZE 10

class ErrorHandler : public IErrorSink{
public:
    ErrorHandler(IRecoveryStrategy& recoveryStrategy, IEmergencyStopStrategy& stopStrategy, Logger& logger, std::atomic<EngineState>& state)
    : recoveryStrategy_(recoveryStrategy), stopStrategy_(stopStrategy), logger_(logger), state_(state){}
    ~ErrorHandler() = default;
    void init();
    void deInit();
    void handle(StateContext& context);
    void throwException(std::exception_ptr);
    
private:
    IRecoveryStrategy& recoveryStrategy_;
    IEmergencyStopStrategy& stopStrategy_;
    Logger& logger_;
    std::atomic<EngineState>& state_;
    std::queue<std::exception_ptr> exceptionQueue_;
    std::mutex qLock_;
    std::condition_variable qEvent_;
};
