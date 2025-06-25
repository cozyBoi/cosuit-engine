#pragma once
#include <exception>
#include "CustomException.hpp"

class MotorUnknownEventException : public CustomException {
public:
    MotorUnknownEventException(ENGINE_ERROR::ErrorCode const errorCode = ENGINE_ERROR::ErrorCode::MOTOR_UNKNOWN_EVENT, std::string message = "Judgement result includes unknown event")
    : CustomException(errorCode, message){}
};