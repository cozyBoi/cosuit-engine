#include "SensorHandler.hpp"

void SensorHandler::handle(RawDataPtr rawDataPtr){
    std::lock_guard<std::mutex> lock(mutex_);
    logger_.log("push back data ... ");
    rawDataList_.insert(rawDataList_.end(), rawDataPtr->begin(), rawDataPtr->end());
    if(rawDataList_.size() >= PACKET_NUM){
        logger_.log("All packet arrived");
        // TODO check checksum
        int i = 0;
        std::vector<Imu> imuList;
        std::vector<Fsr> fsrList;
        std::vector<Dist> distList;
        logger_.log("parse IMU");
        parseImu(imuList, i);
        logger_.log("parse FSR");
        parseFsr(fsrList, i);
        logger_.log("parse DIST");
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

int SensorHandler::combinePair(const RawData& data, int& idx) {
    std::cout << "index : " << idx << "\n";
    int val = combine(data[idx], data[idx + 1]);
    printf("%x %x = %x\n", data[idx], data[idx+1], val);
    idx += 2;
    return val;
}

int SensorHandler::combine(unsigned char msb, unsigned char lsb){
    int combined = 0;
    combined = combined | msb;
    combined = (combined << 8) | lsb;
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
    // TODO 16진수 더하기로 변경
    int sum = 0;
    //check, sum all the bytes == checksum 
    for(int i = 0; i < checkSumIdx; i++){
        int byte = rawDataList_[i];
        sum += byte;
    }
    printf("checksum %x\n", sum);
    return (sum & 0xFF) == rawDataList_[checkSumIdx];
}

bool SensorHandler::init(){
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