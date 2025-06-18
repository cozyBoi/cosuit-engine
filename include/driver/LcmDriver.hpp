
#pragma once
#include <lcm/lcm-cpp.hpp>
#include <vector>
#include "Logger.hpp"
#include "SensorType.hpp"

#define SENSOR_CHANNEL "SENSOR"
#define JUDGEMENT_RESULT "JUDGEMENT_RESULT"

class LcmDriver
{
public:
    LcmDriver(lcm::LCM& lc, Logger& logger) : lc_(lc), logger_(logger), isShutdown_(false) {}
    int init();
    void run();
    void deInit();
    void publishSensor(std::vector<Imu>& imuList, std::vector<Fsr> fsrList, std::vector<Dist> distList);
    void onMessageJudgement();
    void setCallback(std::function<void(RawDataPtr)> cb) {
        motor_callback_ = cb;
    }
    
private:
    lcm::LCM& lc_;
    Logger& logger_;
    bool isShutdown_;
    std::function<void(RawDataPtr)> motor_callback_;
};
