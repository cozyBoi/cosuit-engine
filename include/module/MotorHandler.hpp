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

#define MOTOR_TIMEOUT_MS 50
#define MAX_ZERO_RETRY 10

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
    motorState enableMotor(int motor_id);
    motorState disableMotor(int motor_id);
    motorState setZeroPosition(int motor_id);
    motorState sendRadCommand(int, motorCommand);
    motorState sendDegreeCommand(int, motorCommand);

private:
    CanDriver& canDriver_;
    Logger& logger_;

    motorState decodeCANFrame(const unsigned char* CAN_reply_msg, int can_id) const;
    motorState writeAndWait(int motor_id, const unsigned char* msg);
    void encodeCANFrame(const motorCommand& cmd_to_send, unsigned char* CAN_msg) const;
    int float_to_uint(float x, float x_min, float x_max, int bits) const;
    float uint_to_float(int x_int, float x_min, float x_max, int bits) const;

    const double PI = 3.14159265359;

    std::string motor_type_;
    motorParams current_params_;
    std::unordered_map<int, bool> is_motor_enabled_;
    int left_motor_id_;
    int right_motor_id_;
};