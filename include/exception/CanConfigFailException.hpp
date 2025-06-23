#pragma once
#include <exception>
#include "CustomException.hpp"

class CanConfigFailException : public CustomException {
public:
    CanConfigFailException(ENGINE_ERROR::ErrorCode const errorCode, std::string message)
    : CustomException(
        ENGINE_ERROR::ErrorCode::CAN_CONFIG_FAIL,
        "Parsing CAN config fails"
    ){}
};