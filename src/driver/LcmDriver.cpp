#include "LcmDriver.hpp"
#include "LogDTO.hpp"
#include <chrono>

void LcmDriver::run(){
    while(!isShutdown_){
        lc_.handle();
    }
}

void LcmDriver::publishSensor(std::vector<Imu>& imuList){
    if(imuList.size() != 2) return;
    sensor::lcm_imu sensor_data;
    sensor_data.shank = imuList[0].to_lcm_msg();
    sensor_data.thigh = imuList[1].to_lcm_msg();
    sensor_data.timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch()).count();
    lc_.publish(SENSOR_CHANNEL, &sensor_data);
    printf("shank.acc_x : %f\n", sensor_data.shank.acc_x);
    printf("thigh.acc_x : %f\n", sensor_data.thigh.acc_x);
    printf("timestamp : %lld\n", sensor_data.timestamp);
}

void LcmDriver::onMessageJudgement(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const motor::lcm_event *msg){
    logger_.log("judgement event arrived!!");
    gaitEvent ge = gaitEvent::from_lcm_msg(*msg);
    // motor_callback_(ge);
}

int LcmDriver::init(){
    if (!lc_.good())
    {
        logger_.log("lcm init failed");
        return false;
    }
    isShutdown_ = false;
    lc_.subscribe(JUDGEMENT_RESULT, &LcmDriver::onMessageJudgement, this);
    return true;
}

void LcmDriver::deInit(){
    isShutdown_ = true;
}