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

    MOCK_METHOD(void, control, (gaitEvent ge));
    MOCK_METHOD(bool, emergencyStop, (), (override) );

    MotorConfig getConfig(){
        return config_;
    }

    void parentControl(gaitEvent ge){
        MotorHandler::control(ge);
    }

    bool parentEmergencyStop(){
        return MotorHandler::emergencyStop();
    }
};