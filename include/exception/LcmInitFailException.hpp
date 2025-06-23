#pragma once
#include <exception>
#include "CustomException.hpp"

class LcmInitFailException : public CustomException {
public:
    LcmInitFailException(ENGINE_ERROR::ErrorCode const errorCode, std::string message)
    : CustomException(
        ENGINE_ERROR::ErrorCode::LCM_INIT_FAIL,
        "LCM init fails"
    ){}
};