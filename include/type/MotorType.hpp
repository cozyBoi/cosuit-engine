#pragma once
#include "MotorErrorCode.hpp"

struct motorState {
    int motor_id;
    float position;
    float velocity;
    float torque;
    MOTOR_ERROR::ErrorCode errorCode;
};

struct motorCommand {
    float p_des;
    float v_des;
    float kp;
    float kd;
    float tau_ff;
};

struct motorParams {
    float P_MIN;
    float P_MAX;
    float V_MIN;
    float V_MAX;
    float T_MIN;
    float T_MAX;
    float KP_MIN;
    float KP_MAX;
    float KD_MIN;
    float KD_MAX;
    int AXIS_DIRECTION;
    float Kt_TMotor;
    float Current_Factor;
    float Kt_actual;
    float GEAR_RATIO;
    float Use_derived_torque_constants;
};

enum MotorType {
    AK10_9,
    AK80_8
};


const motorParams AK10_9_params = {
    -12.5,  // P_MIN
    12.5,   // P_MAX
    -50,    // V_MIN
    50,     // V_MAX
    -65.0,  // T_MIN
    65.0,   // T_MAX
    0.0,    // KP_MIN
    500.0,  // KP_MAX
    0,      // KD_MIN
    5,      // KD_MAX
    1,      // AXIS_DIRECTION
    0.198,  // Kt_TMotor from TMotor website (Nm/A)
    0.59,   // Current_Factor UNTESTED CONSTANT!
    0.206,  // Kt_actual UNTESTED CONSTANT!
    9.0,    // GEAR_RATIO
    false   // Use_derived_torque_constants: False, # true if you have a better model    
};

// Working parameters for AK80_8 firmware
const motorParams AK80_8_params = {
    -12.5,  // P_MIN
    12.5,   // P_MAX
    -37.5,    // V_MIN
    37.5,     // V_MAX
    -32.0,  // T_MIN
    32.0,   // T_MAX
    0.0,    // KP_MIN
    500.0,  // KP_MAX
    0,      // KD_MIN
    5,      // KD_MAX
    1,       // AXIS_DIRECTION
    0.199,   // Kt_TMotor from TMotor website (actually 1/Kvll)
    0.59,   // Current_Factor UNTESTED CONSTANT!
    0.206,  // Kt_actual UNTESTED CONSTANT!
    8.0,    // GEAR_RATIO
    false   // Use_derived_torque_constants: False, # true if you have a better model        
};

// Default Motor Messages
const motorCommand zeroCmdStruct = {0, 0, 0, 0, 0};
const unsigned char motorEnableMsg[8] = {0xFF, 0xFF, 0xFF, 0xFF,
                                        0xFF, 0xFF, 0xFF, 0xFC};
const unsigned char motorDisableMsg[8] = {0xFF, 0xFF, 0xFF, 0xFF,
                                            0xFF, 0xFF, 0xFF, 0xFD};
const unsigned char motorSetZeroPositionMsg[8] = {0xFF, 0xFF, 0xFF, 0xFF,
                                                    0xFF, 0xFF, 0xFF, 0xFE};