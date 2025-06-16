#pragma once
#include <sys/epoll.h>
#include <unistd.h>
#include <cstring>
#include <iostream>
#include <unordered_set>
#include <tuple>
#include <vector>
#include "LcmDriver.hpp"
#include "CanDriver.hpp"
#include "Logger.hpp"
#include "SensorType.hpp"

#define PACKET_NUM 8
#define MAX_DATA_SIZE 100

class SensorHandler{
public:
    SensorHandler(LcmDriver& lcmDriver, CanDriver& canDriver, Logger& logger) : lcmDriver_(lcmDriver), canDriver_(canDriver), logger_(logger), isShutdown_(false){}
    void run(std::string canName);
    bool init(int fd);
    bool deInit();
    std::vector<ImuType> parseImu();
    std::vector<Fsr> parseFsr();
    std::vector<Dist> parseDist();

private:
    CanDriver& canDriver_;
    LcmDriver& lcmDriver_;
    Logger& logger_;

    int fd;
    bool isShutdown_;
    unsigned char data_[PACKET_NUM][MAX_DATA_SIZE];
};