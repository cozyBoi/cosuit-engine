#include "MotorHandler.hpp"
#include "CanDriver.hpp"
#include "json.hpp"
#include <iostream>
#include <fstream>
#include <chrono>
using json = nlohmann::json;

MotorHandler::MotorHandler(CanDriver& canDriver, Logger& logger)
    : canDriver_(canDriver), logger_(logger){
}

bool MotorHandler::init(std::string motorConfigPath){
    std::ifstream motorConfigFile(motorConfigPath); // {"MOTOR_IDS" : [1, 2]}
    json motorJson = json::parse(motorConfigFile);

    for (const auto &[key, val] : motorJson.items())
    {
        std::string keyStr = key;
        if(keyStr == "LEFT_MOTOR_ID"){
            left_motor_id_ = val;
            std::cout << left_motor_id_ << "\n";
        }
        else if(keyStr == "RIGHT_MOTOR_ID"){
            right_motor_id_ = val;
            std::cout << right_motor_id_ << "\n";
        }
        else if(keyStr == "MOTOR_TYPE"){
            motor_type_ = val;
            std::cout << motor_type_ << "\n";
        }
    }

    if(motor_type_ == "AK10_9"){
        std::cout << "Using Motor Type AK10-9" << std::endl;
        current_params_ = AK10_9_params;
    }
    else if(motor_type_ == "AK80_8"){
        std::cout << "Using Motor Type AK80-8" << std::endl;
        current_params_ = AK80_8_params;
    }
    else {
        logger_.err("Specified Motor Type Not Found!!");
        return false;
    }
    
    is_motor_enabled_[left_motor_id_] = false;
    is_motor_enabled_[right_motor_id_] = false;

    enableMotor(left_motor_id_);
    enableMotor(right_motor_id_);

    return true;
}

void MotorHandler::deInit(){
    // disableMotor(motor_ids_);
}


motorState MotorHandler::enableMotor(int motor_id){
    setZeroPosition(motor_id);
    motorState state;
    struct timespec timestamp;

    std::future<struct can_frame> futureResponse = canDriver_.writeMotor(motor_id, motorEnableMsg);
    futureResponse.wait_for(std::chrono::milliseconds(MOTOR_TIMEOUT));
    struct can_frame response = futureResponse.get();
    state = decodeCANFrame(response.data, motor_id);
    is_motor_enabled_[motor_id] = true;
    return state;
}

motorState MotorHandler::setZeroPosition(int motor_id){
    motorState state;
    struct timespec timestamp;

    std::future<struct can_frame> futureResponse = canDriver_.writeMotor(motor_id, motorSetZeroPositionMsg);
    futureResponse.wait_for(std::chrono::milliseconds(MOTOR_TIMEOUT));
    struct can_frame response = futureResponse.get();
    state = decodeCANFrame(response.data, motor_id);

    while (state.position > (1 * (PI / 180)))
    {
        futureResponse = canDriver_.writeMotor(motor_id, motorSetZeroPositionMsg);
        futureResponse.wait_for(std::chrono::milliseconds(MOTOR_TIMEOUT));
        struct can_frame response = futureResponse.get();
        state = decodeCANFrame(response.data, motor_id);
    }
    return state;
}

motorState MotorHandler::decodeCANFrame(const unsigned char *CAN_reply_msg, int can_id) const {
    // unpack ints from can buffer

    // int id = CAN_reply_msg[0];
    int id = can_id;
    int p_int = (CAN_reply_msg[1] << 8) | CAN_reply_msg[2];
    int v_int = (CAN_reply_msg[3] << 4) | (CAN_reply_msg[4] >> 4);
    int i_int = ((CAN_reply_msg[4] & 0xF) << 8) | CAN_reply_msg[5];
    // convert unsigned ints to floats
    float p =
        uint_to_float(p_int, current_params_.P_MIN, current_params_.P_MAX, 16);
    float v =
        uint_to_float(v_int, current_params_.V_MIN, current_params_.V_MAX, 12);
    float i = uint_to_float(i_int, -current_params_.T_MAX, current_params_.T_MAX,
                            12); // here -T_MAX, in encode T_MIN

    motorState state{.motor_id = id,
                     .position = p * current_params_.AXIS_DIRECTION,
                     .velocity = v * current_params_.AXIS_DIRECTION,
                     .torque = i * current_params_.AXIS_DIRECTION};

    return state;
}


int MotorHandler::float_to_uint(float x, float x_min, float x_max, int bits) const{
    /// Converts a float to an unsigned int, given range and number of bits ///
    float span = x_max - x_min;
    float offset = x_min;
    return (int)((x - offset) * ((float)((1 << bits) - 1)) / span);
}

float MotorHandler::uint_to_float(int x_int, float x_min, float x_max, int bits) const
{
    /// converts unsigned int to float, given range and number of bits ///
    float span = x_max - x_min;
    float offset = x_min;
    return ((float)x_int) * span / ((float)((1 << bits) - 1)) + offset;
}