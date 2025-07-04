#pragma once

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>

#include <map>
#include <vector>
#include <unordered_map>
#include <memory>

#include "MotorType.hpp"
#include "MotorConfigType.hpp"
#include "CanDriver.hpp"
#include "LcmDriver.hpp"
#include "Logger.hpp"
#include "IErrorSink.hpp"
#include "IEmergencyStopStrategy.hpp"

enum MOTOR_MSG_TYPE
{
    NONE = 0,
    ENABLE,
    DISABLE,
    SET_ZERO_POS,
    RAD,
    DEGREE
};

class MotorHandler : public IEmergencyStopStrategy {
public:
    MotorHandler(CanDriver& canDriver, LcmDriver& lcmDriver, Logger& logger)
    : canDriver_(canDriver), lcmDriver_(lcmDriver), logger_(logger){}
    ~MotorHandler() = default;

    bool init(std::string motorConfigPath, std::shared_ptr<IErrorSink> errorSinkPtr);
    void deInit();
    void control(gaitEvent ge);
    bool emergencyStop();

protected:
    CanDriver& canDriver_;
    LcmDriver& lcmDriver_;
    Logger& logger_;
    std::shared_ptr<IErrorSink> errorSinkPtr_;

    motorState enableMotor(int motor_id);
    motorState disableMotor(int motor_id);
    motorState setZeroPosition(int motor_id);
    motorState sendRadCommand(int, motorCommand);
    motorState sendDegreeCommand(int, motorCommand);
    motorState decodeCANFrame(const unsigned char* CAN_reply_msg, int can_id) const;
    motorState writeAndWait(int motor_id, const unsigned char* msg);

    void encodeCANFrame(const motorCommand& cmd_to_send, unsigned char* CAN_msg) const;
    int float_to_uint(float x, float x_min, float x_max, int bits) const;
    float uint_to_float(int x_int, float x_min, float x_max, int bits) const;
    bool isValidState(motorState);

    motorState ERROR_STATE = {0, 0, 0, 0, MOTOR_ERROR::ErrorCode::FAULT_CODE_COMMUNICATION_FAIL};
    double PI = 3.14159265359;
    int MOTOR_TIMEOUT_MS = 200;
    int MAX_ZERO_RETRY = 10;

    std::string motor_type_;
    motorParams current_params_;
    MotorConfig config_;
    std::unordered_map<int, bool> is_motor_enabled_;
    int left_motor_id_;
    int right_motor_id_;
};