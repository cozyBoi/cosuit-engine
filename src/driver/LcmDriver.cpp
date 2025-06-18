#include "LcmDriver.hpp"
#include "LogDTO.hpp"

void LcmDriver::run(){
    while(isShutdown_){
        lc_.handle();
    }
}

void LcmDriver::publishSensor(std::vector<Imu>& imuList, std::vector<Fsr> fsrList, std::vector<Dist> distList){

    lc_.publish(SENSOR_CHANNEL, nullptr);
}

void LcmDriver::onMessageJudgement(){
}

int LcmDriver::init(){
    if (!lc_.good())
    {
        logger_.log("lcm init failed");
        return false;
    }
}

void LcmDriver::deInit(){
    isShutdown_ = true;
}