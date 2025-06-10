#pragma once

namespace MOTOR_ERROR {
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
		FAULT_CODE_UNBALANCED_CURRENTS // Current imbalance
    };
}