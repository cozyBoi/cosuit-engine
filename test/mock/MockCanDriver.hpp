#pragma once
#include <gmock/gmock.h>
#include <future>
#include "CanDriver.hpp"
#include "EngineState.hpp"
#include "CanConfigType.hpp"
#include "Logger.hpp"
#include "IErrorSink.hpp"
#include "IRecoveryStrategy.hpp"
#include "SyncQueue.hpp"
#include "SensorType.hpp"
#include "StateContext.hpp"

using RawData = std::vector<unsigned char>;
using RawDataPtr = std::shared_ptr<RawData>;

class MockCanDriver : public CanDriver {
public:
    MockCanDriver(Logger& logger) : CanDriver(logger){}
    ~MockCanDriver(){}
    
    MOCK_METHOD(bool, init, (std::string canConfigPath, std::shared_ptr<IErrorSink> errorSinkPtr));
    MOCK_METHOD(void, deinit, ());
    MOCK_METHOD(int, addCan, (std::string interfaceName));
    MOCK_METHOD(void, run, ());
    MOCK_METHOD(int, read, (int fd, struct can_frame& canMsg));
    MOCK_METHOD(bool, write, (int fd, int canId, const unsigned char* canMsg));
    MOCK_METHOD(std::future<struct can_frame>, writeMotor, (int motorId, const unsigned char* canMsg));
    MOCK_METHOD(bool, writeSensor, (SENSOR_PROTO protocol, const unsigned char* canMsg));
    MOCK_METHOD(void, setCallback, (std::function<void(int, RawDataPtr)> cb));
};