#pragma once
#include <exception>
#include "CustomException.hpp"

class MotorInitFailException : public CustomException {
public:
    MotorInitFailException(ENGINE_ERROR::ErrorCode const errorCode = ENGINE_ERROR::ErrorCode::MOTOR_INIT_FAIL, std::string message = "Motor init fails")
    : CustomException(errorCode, message){}
};