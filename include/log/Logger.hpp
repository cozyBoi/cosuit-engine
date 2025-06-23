#pragma once
#include "EngineErrorCode.hpp"
#include "LogDTO.hpp"
#include <string>
#include <vector>
#include <unordered_map>
#include <iostream>
#include <set>

class Logger {
public:
    void err(ENGINE_ERROR::ErrorCode code);
    void log(const char* msg);
    void log(std::string msg);
    void err(const char* msg);
    void err(std::string msg);
};