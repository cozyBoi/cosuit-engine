#pragma once
#include "MotorType.hpp"
#include "json.hpp"
#include <string>
#include <iostream>
using json = nlohmann::json;

class MotorConfig {
public:
    bool parse(json motorJson){
        for (const auto &[key, val] : motorJson.items()){
            std::cout << "key " << key << " value " << val << "\n";
            std::string keyStr = key;
            if(keyStr == "LEFT_MOTOR_ID"){
                left_motor_id = val;
            }
            else if(keyStr == "RIGHT_MOTOR_ID"){
                right_motor_id = val;
            }
            else if(keyStr == "MOTOR_TYPE"){
                motor_type = val;
            }
            else if(keyStr == "TIMEOUT_MS"){
                timeout_ms = val;
            }
            else if(keyStr == "MAX_ZERO_RETRY"){
                max_zero_retry = val;
            }
            else if(keyStr == "ACTIVE_COMMAND"){
                for (const auto &[k, v] : motorJson["ACTIVE_COMMAND"].items()){
                    std::cout << "k " << k << " v " << v << "\n";
                    std::string kStr = k;
                    if(kStr == "P_DES"){
                        activeCmd.p_des = v;
                    }
                    else if(kStr == "V_DES"){
                        activeCmd.v_des = v;
                    }
                    else if(kStr == "KP"){
                        activeCmd.kp = v;
                    }
                    else if(kStr == "KD"){
                        activeCmd.kd = v;
                    }
                    else if(kStr == "TAU_FF"){
                        activeCmd.tau_ff = v;
                    }
                }
            }
            else if(keyStr == "DEACTIVE_COMMAND"){
                for (const auto &[k, v] : motorJson["DEACTIVE_COMMAND"].items()){
                    std::cout << "k " << k << " v " << v << "\n";
                    std::string kStr = k;
                    if(kStr == "P_DES"){
                        activeCmd.p_des = v;
                    }
                    else if(kStr == "V_DES"){
                        activeCmd.v_des = v;
                    }
                    else if(kStr == "KP"){
                        activeCmd.kp = v;
                    }
                    else if(kStr == "KD"){
                        activeCmd.kd = v;
                    }
                    else if(kStr == "TAU_FF"){
                        activeCmd.tau_ff = v;
                    }
                }
            }
        }
        if(motor_type == "AK10_9"){
            current_params = AK10_9_params;
        }
        else if(motor_type == "AK80_8"){
            current_params = AK80_8_params;
        }
        else {
            return false;
        }
        return true;
    }

    int timeout_ms = 200;
    int max_zero_retry = 10;
    int left_motor_id;
    int right_motor_id;
    std::string motor_type;
    motorParams current_params;

    motorCommand activeCmd {
        .p_des = 0.5,
        .v_des = 1.0,
        .kp = 10.0,
        .kd = 1.0,
        .tau_ff = 0.0
    };

    motorCommand deactiveCmd {
        .p_des = 0.1,
        .v_des = 1.0,
        .kp = 5.0,
        .kd = 0.5,
        .tau_ff = 0.2
    };
};