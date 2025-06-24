#pragma once
#include <exception>
#include "CustomException.hpp"

class LcmInitFailException : public CustomException {
public:
    LcmInitFailException(ENGINE_ERROR::ErrorCode const errorCode = ENGINE_ERROR::ErrorCode::LCM_INIT_FAIL, std::string message = "LCM init fails")
    : CustomException(errorCode, message){}
};