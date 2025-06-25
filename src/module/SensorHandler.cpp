#include "SensorHandler.hpp"
#include <exception>
#include "SensorChecksumFailException.hpp"

void SensorHandler::handle(RawDataPtr rawDataPtr){
    std::lock_guard<std::mutex> lock(mutex_);
    rawDataList_.insert(rawDataList_.end(), rawDataPtr->begin(), rawDataPtr->end());
    printf("rawDataList size %d\n", rawDataList_.size());
    if(rawDataList_.size() >= PACKET_NUM){
        int i = 0;
        std::vector<Imu> imuList = parseImu(rawDataList_, i);
        std::vector<Fsr> fsrList = parseFsr(rawDataList_, i);
        std::vector<Dist> distList = parseDist(rawDataList_, i);
        rawDataList_.clear();
        
        if(!isValidData(i)){
            errorSinkPtr_->throwException(std::make_exception_ptr(SensorChecksumFailException()));
            return;
        }
        lcmDriver_.publishSensor(imuList);
    }
}

int SensorHandler::combinePair(const RawData& data, int& idx) {
    int val = combine(data[idx], data[idx + 1]);
    idx += 2;
    return val;
}

int SensorHandler::combine(unsigned char msb, unsigned char lsb){
    int combined = 0;
    combined = combined | msb;
    combined = (combined << 8) | lsb;
    return combined;
}

std::vector<Imu> SensorHandler::parseImu(const RawData& rawDataList, int& idx){
    std::vector<Imu> imuList;
    for(int i = 0; i < IMU_NUM; i++){
        Imu it;
        it.acc_x = static_cast<float>(combinePair(rawDataList, idx)) * 0.0098;
        it.acc_y = static_cast<float>(combinePair(rawDataList, idx)) * 0.0098;
        it.acc_z = static_cast<float>(combinePair(rawDataList, idx)) * 0.0098;
        it.roll = static_cast<float>(combinePair(rawDataList, idx)) / 100;
        it.pitch = static_cast<float>(combinePair(rawDataList, idx)) / 100;
        it.yaw = static_cast<float>(combinePair(rawDataList, idx)) / 100;
        it.gyro_x = static_cast<float>(combinePair(rawDataList, idx)) / 10;
        it.gyro_y = static_cast<float>(combinePair(rawDataList, idx)) / 10;
        it.gyro_z = static_cast<float>(combinePair(rawDataList, idx)) / 10;

        imuList.push_back(it);
    }
    return imuList;
}

std::vector<Fsr> SensorHandler::parseFsr(const RawData& rawDataList, int& idx){
    std::vector<Fsr> fsrList;
    for(int i = 0; i < FSR_NUM; i++){
        Fsr f;
        f.value = static_cast<float>(combinePair(rawDataList, idx));

        fsrList.push_back(f);
    }
    return fsrList;
}

std::vector<Dist> SensorHandler::parseDist(const RawData& rawDataList, int& idx){
    std::vector<Dist> distList;
    for(int i = 0; i < DIST_NUM; i++){
        Dist d;
        d.value = static_cast<float>(combinePair(rawDataList, idx));

        distList.push_back(d);
    }
    return distList;
}

bool SensorHandler::isValidData(int checkSumIdx){
    int sum = 0;
    //check, sum all the bytes == checksum 
    for(int i = 0; i < checkSumIdx; i++){
        int byte = rawDataList_[i];
        sum += byte;
    }
    return (sum & 0xFF) == rawDataList_[checkSumIdx];
}

bool SensorHandler::init(std::shared_ptr<IErrorSink> errorSinkPtr){
    errorSinkPtr_ = errorSinkPtr;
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