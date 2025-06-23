#pragma once
#include <exception>
#include "CustomException.hpp"

class CanWriteFailException : public CustomException {
public:
    CanWriteFailException(ENGINE_ERROR::ErrorCode const errorCode, std::string message)
    : CustomException(
        ENGINE_ERROR::ErrorCode::CAN_WRITE_FAIL,
        "CAN write fails"
    ){}
};