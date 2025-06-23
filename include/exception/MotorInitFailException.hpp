#pragma once
#include <exception>
#include "CustomException.hpp"

class MotorInitFailException : public CustomException {
public:
    MotorInitFailException(ENGINE_ERROR::ErrorCode const errorCode, std::string message)
    : CustomException(
        ENGINE_ERROR::ErrorCode::MOTOR_INIT_FAIL,
        "Motor init fails"
    ){}
};