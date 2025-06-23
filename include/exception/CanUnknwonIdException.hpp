#pragma once
#include <exception>
#include "CustomException.hpp"

class CanUnknownIdException : public CustomException {
public:
    CanUnknownIdException(ENGINE_ERROR::ErrorCode const errorCode, std::string message)
    : CustomException(
        ENGINE_ERROR::ErrorCode::CAN_UNKNOWN_ID,
        "CAN unknown motor id"
    ){}
};