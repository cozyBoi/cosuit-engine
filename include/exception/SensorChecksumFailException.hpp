#pragma once
#include <exception>
#include "CustomException.hpp"

class SensorChecksumFailException : public CustomException {
public:
    SensorChecksumFailException(ENGINE_ERROR::ErrorCode const errorCode = ENGINE_ERROR::ErrorCode::SENSOR_CHECKSUM_FAIL, std::string message = "Fail to validae sensor data checksum")
    : CustomException(errorCode, message){}
};