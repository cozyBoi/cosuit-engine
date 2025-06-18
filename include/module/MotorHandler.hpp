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

#define MOTOR_TIMEOUT 50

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

    motorState enableMotor(int motor_id);
    motorState setZeroPosition(int motor_id);

    std::string motor_type_;
    motorParams current_params_;
    std::unordered_map<int, bool> is_motor_enabled_;
    int left_motor_id_;
    int right_motor_id_;
};