#pragma once
#include <vector>
#include <mutex>
#include "LcmDriver.hpp"
#include "CanDriver.hpp"
#include "Logger.hpp"
#include "SensorType.hpp"

#define PACKET_NUM 7
#define IMU_NUM 2
#define FSR_NUM 4
#define DIST_NUM 2

class SensorHandler{
public:
    SensorHandler(LcmDriver& lcmDriver, CanDriver& canDriver, Logger& logger) : lcmDriver_(lcmDriver), canDriver_(canDriver), logger_(logger){}
    void handle(RawDataPtr rawDataPtr);
    bool init(int fd);
    bool deInit();
    int combinePair(const std::vector<RawDataPtr>& data, int& idx);
    int combine(RawDataPtr msb, RawDataPtr lsb);
    void parseImu(std::vector<Imu>& imuList, int& idx);
    void parseFsr(std::vector<Fsr>& fsrList, int& idx);
    void parseDist(std::vector<Dist>& distList, int& idx);
    bool isValidData(int checkSumIdx);

private:
    CanDriver& canDriver_;
    LcmDriver& lcmDriver_;
    Logger& logger_;

    std::mutex mutex_;
    std::vector<RawDataPtr> rawDataList_;
};