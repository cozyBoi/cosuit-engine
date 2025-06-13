#include "Logger.hpp"
#include <ctime>

void Logger::err(ENGINE_ERROR::ErrorCode code) {
    std::time_t currentTime = std::time(nullptr);
    std::string timeStr = std::asctime(std::localtime(&currentTime));
    timeStr.pop_back();
    std::cerr << timeStr << " " << errorTable_.at(code) << "\n";
}

void Logger::log(JudgementLogDTO& judgementLogDTO){
    std::cout << "time: " << judgementLogDTO.timestamp << "\n"
    << "legSide: " << judgementLogDTO.legSide << "\n"
    << "gaitPhase: " << judgementLogDTO.gaitPhase << "\n"
    << "slopeType: " << judgementLogDTO.slopeType << "\n"
    << "direction: " << judgementLogDTO.direction << "\n";
}

void Logger::log(const char* msg){
    std::cout << "[LOG]: "  << msg << "\n";
}

void Logger::err(const char* msg){
    std::cout << "[ERR]: "  << msg << "\n";
}