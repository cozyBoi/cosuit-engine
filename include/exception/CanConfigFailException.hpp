#pragma once
#include <exception>
#include "CustomException.hpp"

class CanConfigFailException : public CustomException {
public:
    CanConfigFailException(ENGINE_ERROR::ErrorCode const errorCode = ENGINE_ERROR::ErrorCode::CAN_CONFIG_FAIL, std::string message = "Parsing CAN config fails")
    : CustomException(errorCode, message){}
};