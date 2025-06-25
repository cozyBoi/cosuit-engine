#include "LcmDriver.hpp"
#include "LogDTO.hpp"
#include <chrono>
#include <exception>
#include "LcmInitFailException.hpp"

void LcmDriver::run(const std::atomic<EngineState>& state, std::condition_variable& stateCv, std::mutex& stateLock){
    while(state.load() != EngineState::SHUTDOWN){
        {
            std::unique_lock<std::mutex> lock(stateLock);
            stateCv.wait(lock, [&]{
                return state.load() == EngineState::RUNNING || state.load() == EngineState::SHUTDOWN;
            });
            if(state.load() == EngineState::SHUTDOWN) break;
        }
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
}

void LcmDriver::onMessageJudgement(const lcm::ReceiveBuffer *rbuf, const std::string &chan, const motor::lcm_event *msg){
    logger_.log("lcm get data");
    gaitEvent ge = gaitEvent::from_lcm_msg(*msg);
    motor_callback_(ge);
}

int LcmDriver::init(std::shared_ptr<IErrorSink> errorSinkPtr){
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