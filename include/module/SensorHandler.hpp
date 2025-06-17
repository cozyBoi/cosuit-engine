#pragma once
#include <vector>
#include <mutex>
#include "LcmDriver.hpp"
#include "CanDriver.hpp"
#include "Logger.hpp"
#include "SensorType.hpp"

#define PACKET_NUM 6 * 8 + 1 //6개 * 8바이트 + 1바이트 체크섬
#define IMU_NUM 2
#define FSR_NUM 4
#define DIST_NUM 2

class SensorHandler{
public:
    // SensorHandler(LcmDriver& lcmDriver, CanDriver& canDriver, Logger& logger) : lcmDriver_(lcmDriver), canDriver_(canDriver), logger_(logger){}
    SensorHandler(CanDriver& canDriver, Logger& logger) : canDriver_(canDriver), logger_(logger){}
    void handle(RawDataPtr rawDataPtr);
    bool init();
    bool deInit();
    int combinePair(const RawData& data, int& idx);
    int combine(unsigned char msb, unsigned char lsb);
    void parseImu(std::vector<Imu>& imuList, int& idx);
    void parseFsr(std::vector<Fsr>& fsrList, int& idx);
    void parseDist(std::vector<Dist>& distList, int& idx);
    bool isValidData(int checkSumIdx);

private:
    CanDriver& canDriver_;
    // LcmDriver& lcmDriver_;
    Logger& logger_;

    std::mutex mutex_;
    RawData rawDataList_;
};