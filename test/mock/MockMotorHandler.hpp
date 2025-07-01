#pragma once
#include <gmock/gmock.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>

#include <map>
#include <vector>
#include <unordered_map>
#include <memory>

#include "MotorHandler.hpp"
#include "MotorType.hpp"
#include "MotorConfigType.hpp"
#include "CanDriver.hpp"
#include "LcmDriver.hpp"
#include "Logger.hpp"
#include "IErrorSink.hpp"
#include "IEmergencyStopStrategy.hpp"

class MockMotorHandler : public MotorHandler {
public:
    MockMotorHandler(CanDriver& canDriver, LcmDriver& lcmDriver, Logger& logger)
    : MotorHandler(canDriver, lcmDriver, logger){}
    ~MockMotorHandler() = default;

    MOCK_METHOD(void, init, (std::string motorConfigPath, std::shared_ptr<IErrorSink> errorSinkPtr));
    MOCK_METHOD(void, deInit, ());
    MOCK_METHOD(motorState, enableMotor, (int motor_id));
    MOCK_METHOD(motorState, disableMotor, (int motor_id));
    MOCK_METHOD(motorState, setZeroPosition, (int motor_id));
    MOCK_METHOD(motorState, sendRadCommand, (int, motorCommand));
    MOCK_METHOD(motorState, sendDegreeCommand, (int, motorCommand));
    MOCK_METHOD(void, control, (gaitEvent ge));
    MOCK_METHOD(bool, emergencyStop, (), (override) );
};