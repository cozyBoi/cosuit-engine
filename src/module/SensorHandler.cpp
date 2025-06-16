#include "SensorHandler.hpp"

void SensorHandler::run(std::string canName){
    while (true) {
        // 어떤식으로 
        canDriver_.getCanData(canName, 7);
        // queue size 가 특정 이상이면 진행
        // 전부 pop
    }
}

std::vector<ImuType> SensorHandler::parseImu(){
    return ;
}

std::vector<Fsr> SensorHandler::parseFsr(){
    return ;
}

std::vector<Dist> SensorHandler::parseDist(){
    return ;
}

bool SensorHandler::init(int fd){
    return true;
}

bool SensorHandler::deInit(){
    isShutdown_ = true;
    return true;
}