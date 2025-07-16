#pragma once
#include <unordered_map>
#include <string>

namespace MOTOR_ERROR {
	/* you must sync ErrorCode and errorTable.
	 * if some error code miss on errorTable, it make runtime exception making hard shutdown.
	 */
    enum class ErrorCode {
        FAULT_CODE_NONE = 0,
		FAULT_CODE_OVER_VOLTAGE, // Over-voltage
		FAULT_CODE_UNDER_VOLTAGE, // Under-voltage
		FAULT_CODE_DRV, // Driver fault
		FAULT_CODE_ABS_OVER_CURRENT, // Motor over-current
		FAULT_CODE_OVER_TEMP_FET, // MOS over-temperature
		FAULT_CODE_OVER_TEMP_MOTOR, // Motor over-temperature
		FAULT_CODE_GATE_DRIVER_OVER_VOLTAGE, // Driver over-voltage
		FAULT_CODE_GATE_DRIVER_UNDER_VOLTAGE, // Driver under-voltage
		FAULT_CODE_MCU_UNDER_VOLTAGE, // MCU under-voltage
		FAULT_CODE_BOOTING_FROM_WATCHDOG_RESET, // Under-voltage
		FAULT_CODE_ENCODER_SPI, // SPI encoder fault
		FAULT_CODE_ENCODER_SINCOS_BELOW_MIN_AMPLITUDE, // Encoder out of range
		FAULT_CODE_ENCODER_SINCOS_ABOVE_MAX_AMPLITUDE, // Encoder out of range
		FAULT_CODE_FLASH_CORRUPTION, // FLASH fault
		FAULT_CODE_HIGH_OFFSET_CURRENT_SENSOR_1, // Current sampling channel 1 fault
		FAULT_CODE_HIGH_OFFSET_CURRENT_SENSOR_2, // Current sampling channel 2 fault
		FAULT_CODE_HIGH_OFFSET_CURRENT_SENSOR_3, // Current sampling channel 3 fault
		FAULT_CODE_UNBALANCED_CURRENTS, // Current imbalance
		FAULT_CODE_COMMUNICATION_FAIL
    };

	const std::unordered_map<MOTOR_ERROR::ErrorCode, std::string> errorTable = {
		{ MOTOR_ERROR::ErrorCode::FAULT_CODE_NONE,		                                 "-" },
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
        { MOTOR_ERROR::ErrorCode::FAULT_CODE_UNBALANCED_CURRENTS,                        "상간 전류 불균형 오류가 발생했습니다." },
		{ MOTOR_ERROR::ErrorCode::FAULT_CODE_COMMUNICATION_FAIL,                         "모터와의 통신에 실패했습니다." }
    };
}