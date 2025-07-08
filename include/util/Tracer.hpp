#pragma once
#include <chrono>
#include <string>
#include <iostream>

class Tracer {
    using Clock = std::chrono::high_resolution_clock;
    Clock::time_point start;
    std::string label;

public:
    explicit Tracer(const std::string& name) : label(name), start(Clock::now()) {}

    ~Tracer() {
        auto end = Clock::now();
        auto us = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        std::cout << "[TRACE] " << label << " took " << us << " us" << std::endl;
    }
};
