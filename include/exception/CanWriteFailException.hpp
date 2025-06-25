#pragma once
#include <exception>
#include "CustomException.hpp"

class CanWriteFailException : public CustomException {
public:
    CanWriteFailException(ENGINE_ERROR::ErrorCode const errorCode = ENGINE_ERROR::ErrorCode::CAN_WRITE_FAIL, std::string message = "CAN write fails")
    : CustomException(errorCode, message){}
};