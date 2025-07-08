#include "LcmDriver.hpp"
#include "LogDTO.hpp"
#include <chrono>
#include <exception>
#include "LcmInitFailException.hpp"
#include "Tracer.hpp"
void LcmDriver::run(){
    lc_.handle();
}

bool LcmDriver::publishSensor(std::vector<Imu>& leftImuList, std::vector<Imu>& rightImuList){
    if(leftImuList.size() != 2 || rightImuList.size() != 2) {
        logger_.err("list number doesn't match, publish sensor fail");
        return false;
    }
    sensor::lcm_imu sensorData;
    sensorData.left_shank = leftImuList[0].to_lcm_msg();
    sensorData.left_thigh = leftImuList[1].to_lcm_msg();
    sensorData.right_shank = rightImuList[0].to_lcm_msg();
    sensorData.right_thigh= rightImuList[1].to_lcm_msg();
    sensorData.timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch()).count();
    logger_.log("publish sensor data");
    lc_.publish(SENSOR_CHANNEL, &sensorData);
    return true;
}

void LcmDriver::onMessageJudgement(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const motor::lcm_event *msg){
    Tracer trace("Motor handle cycle");
    logger_.log("lcm get data");
    gaitEvent ge;
    try{
        ge = gaitEvent::from_lcm_msg(*msg);
    }
    catch(const EnumConvertFailException& e){
        errorSinkPtr_->throwException(std::make_exception_ptr(e));
        return;
    }
    motor_callback_(ge);
}

bool LcmDriver::init(std::shared_ptr<IErrorSink> errorSinkPtr){
bool LcmDriver::init(std::shared_ptr<IErrorSink> errorSinkPtr){
    logger_.log("LcmDriver init");
    errorSinkPtr_ = errorSinkPtr;
    if (!lc_.good())
    {
        errorSinkPtr->throwException(std::make_exception_ptr(LcmInitFailException()));
        return false;
    }
    lc_.subscribe(JUDGEMENT_RESULT, &LcmDriver::onMessageJudgement, this);
    return true;
}

void LcmDriver::deInit(){}