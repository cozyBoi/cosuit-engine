#pragma once
#include "EngineErrorCode.hpp"
#include "LogDTO.hpp"
#include <string>
#include <vector>
#include <unordered_map>
#include <iostream>
#include <set>

class Logger {
public:
    void err(ENGINE_ERROR::ErrorCode code);
    void log(const char* msg);
    void log(std::string msg);
    void err(const char* msg);
    void err(std::string msg);
private:
    const std::unordered_map<ENGINE_ERROR::ErrorCode, std::string> errorTable_ = {
        { ENGINE_ERROR::ErrorCode::CAN_DRIVER_INIT_FAIL,                             "CAN 통신 초기화에 실패했습니다." },
        { ENGINE_ERROR::ErrorCode::MOTOR_CONNECTION_FAIL,                            "모터와의 초기 통신에 실패했습니다." },
        { ENGINE_ERROR::ErrorCode::MOTOR_NONE,                                       "모터에 알 수 없는 오류가 발생했습니다." },
        { ENGINE_ERROR::ErrorCode::MOTOR_OVER_VOLTAGE,                               "모터에 과전압 오류가 발생했습니다." },
        { ENGINE_ERROR::ErrorCode::MOTOR_UNDER_VOLTAGE,                              "모터에 저전압 오류가 발생했습니다." },
        { ENGINE_ERROR::ErrorCode::MOTOR_DRV,                                        "모터 드라이버에 오류가 발생했습니다." },
        { ENGINE_ERROR::ErrorCode::MOTOR_ABS_OVER_CURRENT,                           "모터에 과전류 오류가 발생했습니다." },
        { ENGINE_ERROR::ErrorCode::MOTOR_OVER_TEMP_FET,                              "MOSFET 과온 오류가 발생했습니다." },
        { ENGINE_ERROR::ErrorCode::MOTOR_OVER_TEMP_MOTOR,                            "모터 과온 오류가 발생했습니다." },
        { ENGINE_ERROR::ErrorCode::MOTOR_GATE_DRIVER_OVER_VOLTAGE,                   "게이트 드라이버에 과전압 오류가 발생했습니다." },
        { ENGINE_ERROR::ErrorCode::MOTOR_GATE_DRIVER_UNDER_VOLTAGE,                  "게이트 드라이버에 저전압 오류가 발생했습니다." },
        { ENGINE_ERROR::ErrorCode::MOTOR_MCU_UNDER_VOLTAGE,                          "MCU에 저전압 오류가 발생했습니다." },
        { ENGINE_ERROR::ErrorCode::MOTOR_BOOTING_FROM_WATCHDOG_RESET,                "워치독 리셋 이후 부팅되었습니다." },
        { ENGINE_ERROR::ErrorCode::MOTOR_ENCODER_SPI,                                "SPI 인코더 통신 오류가 발생했습니다." },
        { ENGINE_ERROR::ErrorCode::MOTOR_ENCODER_SINCOS_BELOW_MIN_AMPLITUDE,         "SinCos 인코더 진폭이 최소값보다 낮습니다." },
        { ENGINE_ERROR::ErrorCode::MOTOR_ENCODER_SINCOS_ABOVE_MAX_AMPLITUDE,         "SinCos 인코더 진폭이 최대값을 초과했습니다." },
        { ENGINE_ERROR::ErrorCode::MOTOR_FLASH_CORRUPTION,                           "플래시 메모리에 오류가 발생했습니다." },
        { ENGINE_ERROR::ErrorCode::MOTOR_HIGH_OFFSET_CURRENT_SENSOR_1,               "전류 센서 채널 1의 오프셋이 비정상입니다." },
        { ENGINE_ERROR::ErrorCode::MOTOR_HIGH_OFFSET_CURRENT_SENSOR_2,               "전류 센서 채널 2의 오프셋이 비정상입니다." },
        { ENGINE_ERROR::ErrorCode::MOTOR_HIGH_OFFSET_CURRENT_SENSOR_3,               "전류 센서 채널 3의 오프셋이 비정상입니다." },
        { ENGINE_ERROR::ErrorCode::MOTOR_UNBALANCED_CURRENTS,                        "상간 전류 불균형 오류가 발생했습니다." }
    };
};