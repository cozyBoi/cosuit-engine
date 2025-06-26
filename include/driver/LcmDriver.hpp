#pragma once
#include <lcm/lcm-cpp.hpp>
#include <vector>
#include <atomic>
#include <mutex>
#include <memory>
#include <condition_variable>
#include "Logger.hpp"
#include "SensorType.hpp"
#include "GaitEventType.hpp"
#include "lcm_event.hpp"
#include "EngineState.hpp"
#include "IErrorSink.hpp"

#define SENSOR_CHANNEL "SENSOR"
#define JUDGEMENT_RESULT "JUDGEMENT_RESULT"

class LcmDriver
{
public:
    LcmDriver(lcm::LCM& lc, Logger& logger) : lc_(lc), logger_(logger){}
    int init(std::shared_ptr<IErrorSink> errorSinkPtr);
    void run(const std::atomic<EngineState>&, std::condition_variable&, std::mutex&);
    void deInit();
    void publishSensor(std::vector<Imu>& leftImuList, std::vector<Imu>& rightImuList);
    void onMessageJudgement(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const motor::lcm_event *msg);
    void setCallback(std::function<void(gaitEvent)> cb) {
        motor_callback_ = cb;
    }
    
private:
    lcm::LCM& lc_;
    Logger& logger_;
    std::shared_ptr<IErrorSink> errorSinkPtr_;
    std::function<void(gaitEvent)> motor_callback_;
};
