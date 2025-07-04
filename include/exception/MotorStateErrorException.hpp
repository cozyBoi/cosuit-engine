#pragma once
#include <exception>
#include <unordered_map>
#include "CustomException.hpp"
#include "MotorErrorCode.hpp"

class MotorStateErrorException : public CustomException {
public:
    MotorStateErrorException(MOTOR_ERROR::ErrorCode motorErrorCode)
    : CustomException(ENGINE_ERROR::ErrorCode::MOTOR_STATE_ERROR, "motor returns error state: "), motorErrorCode_(motorErrorCode){
        fullMessage_ = (std::string("motor returns error state: ") + MOTOR_ERROR::errorTable.at(motorErrorCode_));
    }
    const char* what() const noexcept override {
        return fullMessage_.c_str();
    }
protected:
    std::string fullMessage_;
    MOTOR_ERROR::ErrorCode motorErrorCode_;
};