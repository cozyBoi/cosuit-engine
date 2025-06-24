#pragma once
#include <exception>
#include "CustomException.hpp"

class CanInitFailException : public CustomException {
public:
    CanInitFailException(ENGINE_ERROR::ErrorCode const errorCode = ENGINE_ERROR::ErrorCode::CAN_INIT_FAIL, std::string message = "CAN init fails")
    : CustomException(errorCode, message){}
};