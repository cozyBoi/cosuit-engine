#pragma once
#include "json.hpp"
#include <string>
#include <iostream>
using json = nlohmann::json;

class CanConfig {
public:
    bool parse(json canJson){
        for (const auto &[key, val] : canJson.items()){
            std::string keyStr = key;
            if(keyStr == "ARDUINO"){
                arduinoCanName = val;
            }
            else if(keyStr == "MOTOR"){
                motorCanName = val;
            }
            else{
                return false;
            }
        }
        return true;
    }
    std::string arduinoCanName;
    std::string motorCanName;
};