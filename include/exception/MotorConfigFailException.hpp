#pragma once
#include <exception>
#include "CustomException.hpp"

class MotorConfigFailException : public CustomException {
public:
    MotorConfigFailException(ENGINE_ERROR::ErrorCode const errorCode = ENGINE_ERROR::ErrorCode::MOTOR_CONFIG_FAIL, std::string message = "Parsing Motor config fails")
    : CustomException(errorCode, message){}
};