#pragma once
#include <exception>
#include <unordered_map>
#include "CustomException.hpp"
#include "MotorErrorCode.hpp"

class MotorStateErrorException : public CustomException {
public:
    MotorStateErrorException(ENGINE_ERROR::ErrorCode const errorCode = ENGINE_ERROR::ErrorCode::MOTOR_STATE_ERROR, std::string message = "motor returns error state: ", MOTOR_ERROR::ErrorCode motorErrorCode)
    : CustomException(errorCode, message), motorErrorCode_(motorErrorCode){
        fullMessage_ = CustomException::what();
        fullMessage_ += errorTable_.at(motorErrorCode_);
    }
    const char* what() const noexcept override {
        return fullMessage_.c_str();
    }
protected:
    std::string fullMessage_;
    MOTOR_ERROR::ErrorCode motorErrorCode_;
private:
    const std::unordered_map<MOTOR_ERROR::ErrorCode, std::string> errorTable_ = {
        { MOTOR_ERROR::ErrorCode::FAULT_CODE_OVER_VOLTAGE,                               "모터에 과전압 오류가 발생했습니다." },
        { MOTOR_ERROR::ErrorCode::FAULT_CODE_UNDER_VOLTAGE,                              "모터에 저전압 오류가 발생했습니다." },
        { MOTOR_ERROR::ErrorCode::FAULT_CODE_DRV,                                        "모터 드라이버에 오류가 발생했습니다." },
        { MOTOR_ERROR::ErrorCode::FAULT_CODE_ABS_OVER_CURRENT,                           "모터에 과전류 오류가 발생했습니다." },
        { MOTOR_ERROR::ErrorCode::FAULT_CODE_OVER_TEMP_FET,                              "MOSFET 과온 오류가 발생했습니다." },
        { MOTOR_ERROR::ErrorCode::FAULT_CODE_OVER_TEMP_MOTOR,                            "모터 과온 오류가 발생했습니다." },
        { MOTOR_ERROR::ErrorCode::FAULT_CODE_GATE_DRIVER_OVER_VOLTAGE,                   "게이트 드라이버에 과전압 오류가 발생했습니다." },
        { MOTOR_ERROR::ErrorCode::FAULT_CODE_GATE_DRIVER_UNDER_VOLTAGE,                  "게이트 드라이버에 저전압 오류가 발생했습니다." },
        { MOTOR_ERROR::ErrorCode::FAULT_CODE_MCU_UNDER_VOLTAGE,                          "MCU에 저전압 오류가 발생했습니다." },
        { MOTOR_ERROR::ErrorCode::FAULT_CODE_BOOTING_FROM_WATCHDOG_RESET,                "워치독 리셋 이후 부팅되었습니다." },
        { MOTOR_ERROR::ErrorCode::FAULT_CODE_ENCODER_SPI,                                "SPI 인코더 통신 오류가 발생했습니다." },
        { MOTOR_ERROR::ErrorCode::FAULT_CODE_ENCODER_SINCOS_BELOW_MIN_AMPLITUDE,         "SinCos 인코더 진폭이 최소값보다 낮습니다." },
        { MOTOR_ERROR::ErrorCode::FAULT_CODE_ENCODER_SINCOS_ABOVE_MAX_AMPLITUDE,         "SinCos 인코더 진폭이 최대값을 초과했습니다." },
        { MOTOR_ERROR::ErrorCode::FAULT_CODE_FLASH_CORRUPTION,                           "플래시 메모리에 오류가 발생했습니다." },
        { MOTOR_ERROR::ErrorCode::FAULT_CODE_HIGH_OFFSET_CURRENT_SENSOR_1,               "전류 센서 채널 1의 오프셋이 비정상입니다." },
        { MOTOR_ERROR::ErrorCode::FAULT_CODE_HIGH_OFFSET_CURRENT_SENSOR_2,               "전류 센서 채널 2의 오프셋이 비정상입니다." },
        { MOTOR_ERROR::ErrorCode::FAULT_CODE_HIGH_OFFSET_CURRENT_SENSOR_3,               "전류 센서 채널 3의 오프셋이 비정상입니다." },
        { MOTOR_ERROR::ErrorCode::FAULT_CODE_UNBALANCED_CURRENTS,                        "상간 전류 불균형 오류가 발생했습니다." }
    };
};