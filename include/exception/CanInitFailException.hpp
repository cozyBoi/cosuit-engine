#pragma once
#include <exception>
#include "CustomException.hpp"

class CanInitFailException : public CustomException {
public:
    CanInitFailException(ENGINE_ERROR::ErrorCode const errorCode, std::string message)
    : CustomException(
        ENGINE_ERROR::ErrorCode::CAN_INIT_FAIL,
        "CAN init fails"
    ){}
};