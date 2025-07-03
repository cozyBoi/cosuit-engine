#pragma once
#include <exception>
#include <string>
#include <iostream>
#include "EngineErrorCode.hpp"

class CustomException : public std::exception {
public:
    CustomException(ENGINE_ERROR::ErrorCode const errorCode, std::string message) : errorCode_(errorCode), message_(std::move(message)){}
    const char* what() const noexcept override {
        return message_.c_str();
    }
    ENGINE_ERROR::ErrorCode code() const noexcept {
        return errorCode_;
    }
protected:
    ENGINE_ERROR::ErrorCode errorCode_;
    std::string message_;
};