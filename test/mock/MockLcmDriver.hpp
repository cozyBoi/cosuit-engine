#pragma once
#include <gmock/gmock.h>
#include <lcm/lcm-cpp.hpp>
#include <vector>
#include <atomic>
#include <mutex>
#include <memory>
#include <condition_variable>
#include "LcmDriver.hpp"
#include "Logger.hpp"
#include "SensorType.hpp"
#include "GaitEventType.hpp"
#include "EngineState.hpp"
#include "IErrorSink.hpp"
#include "StateContext.hpp"
#include "Judgement.hpp"

class MockLcmDriver : public LcmDriver{
public:
    MockLcmDriver(lcm::LCM& lc, Logger& logger) : LcmDriver(lc, logger){}
    MOCK_METHOD(int, init, (std::shared_ptr<IErrorSink> errorSinkPtr));
    MOCK_METHOD(void, run, ());
    MOCK_METHOD(void, deInit, ());
    MOCK_METHOD(bool, publishSensor, (std::vector<Imu>& leftImuList, std::vector<Imu>& rightImuList));
    MOCK_METHOD(void, onMessageJudgement, (const lcm::ReceiveBuffer* rbuf, const std::string& chan, const lcm_header::Judgement* msg));
    MOCK_METHOD(void, setCallback, (std::function<void(gaitEvent)> cb));
};
