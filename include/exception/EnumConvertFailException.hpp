#pragma once
#include <exception>
#include <iostream>
#include "CustomException.hpp"

class EnumConvertFailException : public CustomException {
public:
    EnumConvertFailException(ENGINE_ERROR::ErrorCode const errorCode = ENGINE_ERROR::ErrorCode::ENUM_CONVERT_FAIL, std::string message = "Enum convert fail")
    : CustomException(errorCode, message){}
};