#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <iostream>
#include <set>

class Logger {
public:
    virtual void log(const char* msg) = 0;
    virtual void log(std::string msg) = 0;
    virtual void err(const char* msg) = 0;
    virtual void err(std::string msg) = 0;
};