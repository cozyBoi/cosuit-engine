#pragma once
#include <vector>
#include <mutex>
#include <memory>
#include "LcmDriver.hpp"
#include "CanDriver.hpp"
#include "Logger.hpp"
#include "SensorType.hpp"
#include "IErrorSink.hpp"

#define PACKET_NUM 6 * 8 + 1 //6개 * 8바이트 + 1바이트 체크섬
#define IMU_NUM 2
#define FSR_NUM 4
#define DIST_NUM 2

class SensorHandler{
public:
    SensorHandler(LcmDriver& lcmDriver, CanDriver& canDriver, Logger& logger)
    : lcmDriver_(lcmDriver), canDriver_(canDriver), logger_(logger){}
    void handle(RawDataPtr rawDataPtr);
    bool init(std::shared_ptr<IErrorSink> errorSinkPtr);
    bool deInit();
    int combinePair(const RawData& data, int& idx);
    int combine(unsigned char msb, unsigned char lsb);
    std::vector<Imu> parseImu(const RawData& rawDataList, int& idx);
    std::vector<Fsr> parseFsr(const RawData& rawDataList, int& idx);
    std::vector<Dist> parseDist(const RawData& rawDataList, int& idx);
    bool isValidData(int checkSumIdx);

private:
    CanDriver& canDriver_;
    LcmDriver& lcmDriver_;
    Logger& logger_;
    std::shared_ptr<IErrorSink> errorSinkPtr_;

    std::mutex mutex_;
    RawData rawDataList_;
};