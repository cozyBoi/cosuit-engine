#include "PrintLogger.hpp"
#include <ctime>

void PrintLogger::log(const char* msg){
    std::cout << "[LOG]: "  << msg << "\n";
}

void PrintLogger::log(std::string msg){
    std::cout << "[LOG]: "  << msg << "\n";
}

void PrintLogger::err(const char* msg){
    std::cout << "[ERR]: "  << msg << "\n";
}

void PrintLogger::err(std::string msg){
    std::cout << "[ERR]: "  << msg << "\n";
}