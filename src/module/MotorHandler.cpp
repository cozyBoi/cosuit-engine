#include "MotorHandler.hpp"
#include "CanDriver.hpp"
#include "json.hpp"
#include <iostream>
#include <fstream>
#include <vector>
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
        if(keyStr == "MOTOR_IDS"){
            std::vector<int> value = val;
            for(auto& a : value){
                printf("%d\n", a);
            }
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
    
    // for (int motor_id : motor_ids_)
    //     is_motor_enabled_[motor_id] = false;

    // enableMotor(motor_ids_);

    return true;
}

void MotorHandler::deInit(){
    // disableMotor(motor_ids_);
}