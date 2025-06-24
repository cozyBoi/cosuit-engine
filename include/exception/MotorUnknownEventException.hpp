#pragma once
#include <exception>
#include "CustomException.hpp"

class MotorUnknownEvent : public CustomException {
public:
    MotorUnknownEvent(ENGINE_ERROR::ErrorCode const errorCode = ENGINE_ERROR::ErrorCode::MOTOR_UNKNOWN_EVENT, std::string message = "Judgement result includes unknown event")
    : CustomException(errorCode, message){}
};