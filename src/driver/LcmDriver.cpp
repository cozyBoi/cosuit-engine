#include "LcmDriver.hpp"
#include "LogDTO.hpp"

void LcmDriver::run(){
    while(isShutdown_){
        lc_.handle();
    }
}

void LcmDriver::onMessageJudgement(){
}

int LcmDriver::init(){
    if (!lc_.good())
    {
        std::cerr << "[ERROR] LCM initialization failed!" << std::endl;
        return false;
    }

}

void LcmDriver::deInit(){
    isShutdown_ = true;
}