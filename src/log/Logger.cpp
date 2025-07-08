#include "Logger.hpp"
#include <ctime>

// void Logger::log(const char* msg){
//     std::cout << "[LOG]: "  << msg << "\n";
// }

// void Logger::log(std::string msg){
//     std::cout << "[LOG]: "  << msg << "\n";
// }

void Logger::log(const char* msg){}

void Logger::log(std::string msg){}

void Logger::err(const char* msg){
    std::cout << "[ERR]: "  << msg << "\n";
}

void Logger::err(std::string msg){
    std::cout << "[ERR]: "  << msg << "\n";
}

void Logger::flush(){}