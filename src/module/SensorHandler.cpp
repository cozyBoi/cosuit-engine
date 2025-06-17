#include "SensorHandler.hpp"

void SensorHandler::handle(RawDataPtr rawDataPtr){
    std::lock_guard<std::mutex> lock(mutex_);
    rawDataList_.push_back(rawDataPtr);
    if(rawDataList_.size() >= PACKET_NUM){
        // TODO check checksum
        int i = 0;
        std::vector<Imu> imuList;
        std::vector<Fsr> fsrList;
        std::vector<Dist> distList;
        parseImu(imuList, i);
        parseFsr(fsrList, i);
        parseDist(distList, i);
        if(!isValidData(i)){
            // log
            logger_.log("invalid data!");
            return;
        }
        logger_.log("valid data!");
        rawDataList_.clear();
        //TODO publish
    }
}

int SensorHandler::combinePair(const std::vector<RawDataPtr>& data, int& idx) {
    int val = combine(data[idx], data[idx + 1]);
    idx += 2;
    return val;
}

int SensorHandler::combine(RawDataPtr msb, RawDataPtr lsb){
    int combined = 0;
    for(int j = 0; j < msb->size(); j++){ 
        combined = (combined << 8) | (msb->at(j));
    }
    for(int j = 0; j < lsb->size(); j++){ 
        combined = (combined << 8) | (lsb->at(j));
    }
    return combined;
}

void SensorHandler::parseImu(std::vector<Imu>& imuList, int& idx){
    for(int i = 0; i < IMU_NUM; i++){
        Imu it;
        it.acc_x = static_cast<float>(combinePair(rawDataList_, idx)) * 0.0098;
        it.acc_y = static_cast<float>(combinePair(rawDataList_, idx)) * 0.0098;
        it.acc_z = static_cast<float>(combinePair(rawDataList_, idx)) * 0.0098;
        it.roll = static_cast<float>(combinePair(rawDataList_, idx)) / 100;
        it.pitch = static_cast<float>(combinePair(rawDataList_, idx)) / 100;
        it.yaw = static_cast<float>(combinePair(rawDataList_, idx)) / 100;
        it.gyro_x = static_cast<float>(combinePair(rawDataList_, idx)) / 10;
        it.gyro_y = static_cast<float>(combinePair(rawDataList_, idx)) / 10;
        it.gyro_z = static_cast<float>(combinePair(rawDataList_, idx)) / 10;

        imuList.push_back(it);
    }
}

void SensorHandler::parseFsr(std::vector<Fsr>& fsrList, int& idx){
    for(int i = 0; i < FSR_NUM; i++){
        Fsr f;
        f.value = static_cast<float>(combinePair(rawDataList_, idx));

        fsrList.push_back(f);
    }
}

void SensorHandler::parseDist(std::vector<Dist>& distList, int& idx){
    for(int i = 0; i < DIST_NUM; i++){
        Dist d;
        d.value = static_cast<float>(combinePair(rawDataList_, idx));

        distList.push_back(d);
    }
}

bool SensorHandler::isValidData(int checkSumIdx){
    int sum = 0;
    //check, sum all the bytes == checksum 
    for(int i = 0; i < checkSumIdx; i++){
        for(int j = 0; j < rawDataList_.at(i)->size(); j++){
            int byte = rawDataList_.at(i)->at(j);
            sum += byte;
        }
    }
    return (sum & 0xFF) == rawDataList_.at(checkSumIdx)->at(0);
}

bool SensorHandler::init(int fd){
    canDriver_.setCallback(
        [&](RawDataPtr rawDataPtr){
            this->handle(rawDataPtr);
        }
    );
    return true;
}

bool SensorHandler::deInit(){
    return true;
}