#pragma once
#include <gmock/gmock.h>
#include <vector>
#include <mutex>
#include <memory>
#include "SensorHandler.hpp"
#include "LcmDriver.hpp"
#include "CanDriver.hpp"
#include "Logger.hpp"
#include "SensorType.hpp"
#include "IErrorSink.hpp"

class MockSensorHandler : public SensorHandler{
public:
    MockSensorHandler(LcmDriver& lcmDriver, CanDriver& canDriver, Logger& logger) : SensorHandler(lcmDriver, canDriver, logger){}
    MOCK_METHOD(void, handle, (int canId, RawDataPtr rawDataPtr));
    MOCK_METHOD(bool, init, (std::shared_ptr<IErrorSink> errorSinkPtr));
    MOCK_METHOD(bool, deInit, ());
    MOCK_METHOD(void, extract, (RawData& buf, RawDataPtr input));
    MOCK_METHOD(std::vector<Imu>, translate, (RawData& buf));
    MOCK_METHOD(void, load, (std::vector<Imu> left, std::vector<Imu> right));
    MOCK_METHOD(bool, recovery, (), (override) );
    MOCK_METHOD(bool, softShutdown, (), (override) );
};