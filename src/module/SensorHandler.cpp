#include "SensorHandler.hpp"

void SensorHandler::run(){
    while (isShutdown_) {
        for (int i = 0; i < PACKET_NUM; i++) {
            int size = canDriver_.read(fd, data_[i]);
        }
        DATA parsedData = parse(data_);
    }
}

DATA SensorHandler::parse(unsigned char *data_[PACKET_NUM]){
    // TODO do parse
    // Insert them to DATA
    return DATA;
}

bool SensorHandler::init(int fd){
    return true;
}

bool SensorHandler::deInit(){
    isShutdown_ = true;
    return true;
}