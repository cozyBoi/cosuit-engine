#pragma once

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>

#include <map>
#include <vector>
#include <unordered_map>

#include "MotorType.hpp"
#include "CanDriver.hpp"
#include "Logger.hpp"

enum MOTOR_MSG_TYPE
{
    NONE = 0,
    ENABLE,
    DISABLE,
    SET_ZERO_POS,
    RAD,
    DEGREE
};

class MotorHandler{
public:
    MotorHandler(CanDriver& canDriver, Logger& logger);
    ~MotorHandler() = default;

    bool init(std::string motorConfigPath);
    void deInit();

private:
    CanDriver& canDriver_;
    Logger& logger_;

    std::string motor_type_;
    motorParams current_params_;
    int left_motor_id_;
    int right_motor_id_;
};