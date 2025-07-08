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
#define LEFT_ID_MIN 20
#define LEFT_ID_MAX 26
#define RIGHT_ID_MIN 30
#define RIGHT_ID_MAX 36

class SensorHandler : public IRecoveryStrategy{
public:
    SensorHandler(LcmDriver& lcmDriver, CanDriver& canDriver, Logger& logger)
    : lcmDriver_(lcmDriver), canDriver_(canDriver), logger_(logger){}
    void handle(int canId, RawDataPtr rawDataPtr);
    bool init(std::shared_ptr<IErrorSink> errorSinkPtr);
    bool deInit();
    void extract(RawData& buf, RawDataPtr input);
    std::vector<Imu> translate(RawData& buf);
    void load(std::vector<Imu> left, std::vector<Imu> right);
    bool recovery();
    bool softShutdown();

private:
    CanDriver& canDriver_;
    LcmDriver& lcmDriver_;
    Logger& logger_;
    std::shared_ptr<IErrorSink> errorSinkPtr_;

    std::mutex mutex_;
    RawData leftDataList_;
    RawData rightDataList_;

    bool isValidData(RawData& rawDataList, int checkSumIdx);
    std::vector<Imu> parseImu(const RawData& rawDataList, int& idx);
    std::vector<Fsr> parseFsr(const RawData& rawDataList, int& idx);
    std::vector<Dist> parseDist(const RawData& rawDataList, int& idx);
    int16_t combinePair(const RawData& data, int& idx);
    int16_t combine(unsigned char msb, unsigned char lsb);

    bool isLeftSensorData(int canId){
        if(LEFT_ID_MIN <= canId && canId <= LEFT_ID_MAX){
            return true;
        }
        return false;
    }

    bool isRightSensorData(int canId){
        if(RIGHT_ID_MIN <= canId && canId <= RIGHT_ID_MAX){
            return true;
        }
        return false;
    }
};