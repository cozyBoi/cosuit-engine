#pragma once
#include <lcm/lcm-cpp.hpp>
#include <vector>
#include <atomic>
#include <mutex>
#include <memory>
#include <condition_variable>
#include "Logger.hpp"
#include "SensorType.hpp"
#include "EngineState.hpp"
#include "IErrorSink.hpp"
#include "StateContext.hpp"
#include "GaitEventType.hpp"
#include "SensingData.hpp"
#include "Judgement.hpp"

#define SENSOR_CHANNEL "MSG_SENSINGDATA"
#define JUDGEMENT_RESULT "MSG_JUDGEMENT"

class LcmDriver{
public:
    LcmDriver(lcm::LCM& lc, Logger& logger) : lc_(lc), logger_(logger){}
    bool init(std::shared_ptr<IErrorSink> errorSinkPtr);
    void run();
    void deInit();
    bool publishSensor(std::vector<Imu>& leftImuList, std::vector<Imu>& rightImuList);
    void onMessageJudgement(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const lcm_header::Judgement *msg);
    void setCallback(std::function<void(gaitEvent)> cb) {
        motor_callback_ = cb;
    }
    
private:
    lcm::LCM& lc_;
    Logger& logger_;
    std::shared_ptr<IErrorSink> errorSinkPtr_;
    std::function<void(gaitEvent)> motor_callback_;
};
