#pragma once
#include <exception>
#include "CustomException.hpp"

class SensorChecksumFailException : public CustomException {
public:
    SensorChecksumFailException(ENGINE_ERROR::ErrorCode const errorCode, std::string message)
    : CustomException(
        ENGINE_ERROR::ErrorCode::SENSOR_CHECKSUM_FAIL,
        "Fail to validae sensor data checksum"
    ){}
};