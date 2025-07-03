#pragma once
#include <exception>
#include "CustomException.hpp"

class PublishSensorFailException : public CustomException {
public:
    PublishSensorFailException(ENGINE_ERROR::ErrorCode const errorCode = ENGINE_ERROR::ErrorCode::PUBLISH_SENSOR_FAIL, std::string message = "Publish sensor f")
    : CustomException(errorCode, message){}
};