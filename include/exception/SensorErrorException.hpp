#pragma once
#include <exception>
#include "CustomException.hpp"

class SensorErrorException : public CustomException {
public:
    SensorErrorException(ENGINE_ERROR::ErrorCode const errorCode = ENGINE_ERROR::ErrorCode::SENSOR_ERROR, std::string message = "Sensor reports error")
    : CustomException(errorCode, message){}
};