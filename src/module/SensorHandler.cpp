#include "SensorHandler.hpp"
#include <exception>
#include "SensorChecksumFailException.hpp"
#include "SensorErrorException.hpp"
#include "PublishSensorFailException.hpp"

void SensorHandler::handle(int canId, RawDataPtr rawDataPtr){
    std::lock_guard<std::mutex> lock(mutex_);
    logger_.log("canID " + std::to_string(canId) + " lSize " + std::to_string(leftDataList_.size())  + " rSize " + std::to_string(rightDataList_.size()));
    if(isLeftSensorData(canId)){
        extract(leftDataList_, rawDataPtr);
    }
    else if(isRightSensorData(canId)){
        extract(rightDataList_, rawDataPtr);
    }
    else{
        errorSinkPtr_->throwException(std::make_exception_ptr(SensorErrorException()));
        return;
    }

    if(leftDataList_.size() >= PACKET_NUM && rightDataList_.size() >= PACKET_NUM){
        try{
            load(translate(leftDataList_), translate(rightDataList_));
        }
        catch(const SensorChecksumFailException& e){
            errorSinkPtr_->throwException(std::make_exception_ptr(e));
        }
        catch(const PublishSensorFailException& e){
            errorSinkPtr_->throwException(std::make_exception_ptr(e));
        }
    }
}

void SensorHandler::extract(RawData& buf, RawDataPtr input){
    buf.insert(buf.end(), input->begin(), input->end());
}

std::vector<Imu> SensorHandler::translate(RawData& buf) {
    int i = 0;
    std::vector<Imu> imuList = parseImu(buf, i);
    std::vector<Fsr> fsrList = parseFsr(buf, i);
    std::vector<Dist> distList = parseDist(buf, i);

    if(!isValidData(buf, i)){
        buf.clear();
        throw SensorChecksumFailException();
    }
    buf.clear();

    return imuList;
}

void SensorHandler::load(std::vector<Imu> left, std::vector<Imu> right){
    if(!lcmDriver_.publishSensor(left, right)){
        throw PublishSensorFailException();
    }
}

int16_t SensorHandler::combinePair(const RawData& data, int& idx) {
    int16_t val = combine(data[idx + 1], data[idx]);
    idx += 2;
    return val;
}

int16_t SensorHandler::combine(unsigned char msb, unsigned char lsb){
    int16_t combined = 0;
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

bool SensorHandler::isValidData(RawData& rawDataList, int checkSumIdx){
    int sum = 0;
    //check, sum all the bytes == checksum 
    for(int i = 0; i < checkSumIdx; i++){
        int byte = rawDataList[i];
        sum += byte;
    }
    return (sum & 0xFF) == rawDataList[checkSumIdx];
}

bool SensorHandler::init(std::shared_ptr<IErrorSink> errorSinkPtr){
    logger_.log("SensorHandler init");
    errorSinkPtr_ = errorSinkPtr;
    canDriver_.setCallback(
        [&](int canId, RawDataPtr rawDataPtr){
            this->handle(canId, rawDataPtr);
        }
    );
    unsigned char dummyMsg = 0;
    canDriver_.writeSensor(SENSOR_PROTO::SEND_START, &dummyMsg);
    return true;
}

bool SensorHandler::deInit(){
    unsigned char dummyMsg = 0;
    canDriver_.writeSensor(SENSOR_PROTO::SEND_STOP, &dummyMsg);
    return true;
}

bool SensorHandler::recovery(){
    unsigned char dummy = 0;
    if(!canDriver_.writeSensor(SENSOR_PROTO::SEND_STOP, &dummy)){
        return false;
    }
    leftDataList_.clear();
    rightDataList_.clear();
    if(!canDriver_.writeSensor(SENSOR_PROTO::SEND_START, &dummy)){
        return false;
    }
    return true;
}

bool SensorHandler::softShutdown(){
    unsigned char dummy = 0;
    if(!canDriver_.writeSensor(SENSOR_PROTO::SEND_STOP, &dummy)){
        return false;
    }
    return true;
}