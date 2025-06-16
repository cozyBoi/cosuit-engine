#pragma once
#include <string>
#include <chrono>

class BaseLogDTO {
public:
    BaseLogDTO(){
        std::time_t currentTime = std::time(nullptr);
        std::string timeStr = std::asctime(std::localtime(&currentTime));
        timeStr.pop_back();
        timestamp = timeStr;
    }
    std::string timestamp;
};
