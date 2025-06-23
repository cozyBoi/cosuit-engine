#pragma once
#include <exception>
#include "CustomException.hpp"

class MotorUnknownEvent : public CustomException {
public:
    MotorUnknownEvent(ENGINE_ERROR::ErrorCode const errorCode, std::string message)
    : CustomException(
        ENGINE_ERROR::ErrorCode::MOTOR_UNKNOWN_EVENT,
        "Judgement result includes unknown event"
    ){}
};