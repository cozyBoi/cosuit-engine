#include "MotorHandler.hpp"
#include "CanDriver.hpp"
#include "json.hpp"
#include <iostream>
#include <fstream>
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

    std::future<struct can_frame> future = canDriver_.writeMotor(motor_id, motorEnableMsg);
    future.wait_for(MOTOR_TIMEOUT);

    // if (motor_CAN_interface_.receiveCANFrame(CAN_reply_msg_, motor_id, timestamp, CAN_POLL_TIMEOUT_MS)) {
    //     state = decodeCANFrame(CAN_reply_msg_, motor_id);
    //     is_motor_enabled_[motor_id] = true;
    // }
    
    return state;
}

motorState MotorHandler::setZeroPosition(int motor_id){
    motorState state;
    struct timespec timestamp;

    for (int motor_id : zero_motor_ids)
    {
        motor_CAN_interface_.sendCANFrame(motor_id,
                                          default_msgs::motorSetZeroPositionMsg);
        usleep(motorReplyWaitTime);
        if (motor_CAN_interface_.receiveCANFrame(CAN_reply_msg_, motor_id, timestamp, CAN_POLL_TIMEOUT_MS))
        {
            state = decodeCANFrame(CAN_reply_msg_, motor_id);
            motor_state_map[motor_id] = state;
        }
        else
        {
            perror("MotorDriver::setZeroPosition() Unable to Receive CAN Reply.");
        }

        while (state.position > (1 * (pi / 180)))
        {
            motor_CAN_interface_.sendCANFrame(motor_id,
                                              default_msgs::motorSetZeroPositionMsg);
            usleep(motorReplyWaitTime);
            if (motor_CAN_interface_.receiveCANFrame(CAN_reply_msg_, motor_id, timestamp, CAN_POLL_TIMEOUT_MS))
            {
                state = decodeCANFrame(CAN_reply_msg_, motor_id);
                motor_state_map[motor_id] = state;
            }
            else
            {
                perror("MotorDriver::setZeroPosition() Unable to Receive CAN Reply.");
            }
        }
    }
    return motor_state_map;
}