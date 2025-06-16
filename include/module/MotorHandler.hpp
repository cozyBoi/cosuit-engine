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
    MotorHandler(const std::vector<int>&& motor_ids, CanDriver& canDriver, Logger& logger, MotorType motor_type);
    ~MotorHandler() = default;

    bool init(const std::vector<int> &motor_fds);
    void deInit();

    std::map<int, motorState> disableMotor(const std::vector<int> &disable_motor_ids);
    std::map<int, motorState> enableMotor(const std::vector<int> &enable_motor_ids);
    std::map<int, motorState> setZeroPosition(const std::vector<int> &zero_motor_ids);
    std::map<int, motorState> sendRadCommand(const std::map<int, motorCommand> &);
    std::map<int, motorState> sendDegreeCommand(const std::map<int, motorCommand> &);

    const motorParams &getMotorParams() const;
    void setMotorParams(const motorParams &new_params);

    unsigned int motorReplyWaitTime = 50;

private:
    motorState decodeCANFrame(const unsigned char *CAN_reply_msg) const;
    void encodeCANFrame(const motorCommand &cmd_to_send,
                        unsigned char *CAN_msg) const;

    int float_to_uint(float x, float x_min, float x_max, int bits) const;
    float uint_to_float(int x_int, float x_min, float x_max, int bits) const;

    CanDriver& canDriver_;
    Logger& logger_;

    MotorType motor_type_;
    motorParams current_params_;

    const std::vector<int> motor_ids_;
    std::unordered_map<int, int> motor_id_to_fd_;
    std::map<int, bool> is_motor_enabled_;

    // Pre-allocate memory for CAN messages which are overwritten by functions.
    unsigned char CAN_msg_[8];
    unsigned char CAN_reply_msg_[8];

    const double pi = 3.14159265359;
};