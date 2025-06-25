#pragma once
#include <exception>
#include "CustomException.hpp"

class MotorQueueEmptyException : public CustomException {
public:
    MotorQueueEmptyException(ENGINE_ERROR::ErrorCode const errorCode = ENGINE_ERROR::ErrorCode::MOTOR_QUEUE_EMPTY, std::string message = "Motor event occurs, but queue empty")
    : CustomException(errorCode, message){}
};