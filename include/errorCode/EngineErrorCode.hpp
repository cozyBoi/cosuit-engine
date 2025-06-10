#pragma once

namespace ENGINE_ERROR {
    enum class ErrorCode {
        CAN_DRIVER_INIT_FAIL = 0,
		MOTOR_CONNECTION_FAIL,
		MOTOR_NONE,
		MOTOR_OVER_VOLTAGE, // Over-voltage
		MOTOR_UNDER_VOLTAGE, // Under-voltage
		MOTOR_DRV, // Driver fault
		MOTOR_ABS_OVER_CURRENT, // Motor over-current
		MOTOR_OVER_TEMP_FET, // MOS over-temperature
		MOTOR_OVER_TEMP_MOTOR, // Motor over-temperature
		MOTOR_GATE_DRIVER_OVER_VOLTAGE, // Driver over-voltage
		MOTOR_GATE_DRIVER_UNDER_VOLTAGE, // Driver under-voltage
		MOTOR_MCU_UNDER_VOLTAGE, // MCU under-voltage
		MOTOR_BOOTING_FROM_WATCHDOG_RESET, // Under-voltage
		MOTOR_ENCODER_SPI, // SPI encoder fault
		MOTOR_ENCODER_SINCOS_BELOW_MIN_AMPLITUDE, // Encoder out of range
		MOTOR_ENCODER_SINCOS_ABOVE_MAX_AMPLITUDE, // Encoder out of range
		MOTOR_FLASH_CORRUPTION, // FLASH fault
		MOTOR_HIGH_OFFSET_CURRENT_SENSOR_1, // Current sampling channel 1 fault
		MOTOR_HIGH_OFFSET_CURRENT_SENSOR_2, // Current sampling channel 2 fault
		MOTOR_HIGH_OFFSET_CURRENT_SENSOR_3, // Current sampling channel 3 fault
		MOTOR_UNBALANCED_CURRENTS // Current imbalance
    };
}