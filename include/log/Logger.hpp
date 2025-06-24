#pragma once
#include "LogDTO.hpp"
#include <string>
#include <vector>
#include <unordered_map>
#include <iostream>
#include <set>

class Logger {
public:
    void log(const char* msg);
    void log(std::string msg);
    void err(const char* msg);
    void err(std::string msg);
    //TODO
    void flush();
};