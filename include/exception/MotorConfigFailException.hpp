#pragma once
#include <exception>
#include "CustomException.hpp"

class MotorConfigFailException : public CustomException {
public:
    MotorConfigFailException(ENGINE_ERROR::ErrorCode const errorCode, std::string message)
    : CustomException(
        ENGINE_ERROR::ErrorCode::MOTOR_CONFIG_FAIL,
        "Parsing Motor config fails"
    ){}
};