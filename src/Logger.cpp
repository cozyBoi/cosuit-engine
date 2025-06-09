#include "Logger.hpp"
#include <ctime>

void Logger::err(ENGINE_ERROR::ErrorCode code) {
    std::time_t currentTime = std::time(nullptr);
    std::string timeStr = std::asctime(std::localtime(&currentTime));
    timeStr.pop_back();
    std::cerr << timeStr << " " << errorTable_.at(code) << "\n";
}