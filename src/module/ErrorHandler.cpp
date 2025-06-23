#include "ErrorHandler.hpp"
#include "AllExceptions.hpp"

void ErrorHandler::init(){
    isShutdown_ = false;
}

void ErrorHandler::deInit(){
    for(int i = 0; i < exceptionQueue_.size(); i++){
        auto eptr = exceptionQueue_.front();
        exceptionQueue_.pop();
        try {
            if (eptr) std::rethrow_exception(eptr);
        } catch (const CustomException& e){
            logger_.err(e.what());
        }
    }
}

void ErrorHandler::handle(){
    while(true){
        std::unique_lock<std::mutex> lock(qLock_);
        qEvent_.wait(lock, [&] { return !exceptionQueue_.empty(); });
        auto eptr = exceptionQueue_.front();
        exceptionQueue_.pop();
        try {
            if (eptr) std::rethrow_exception(eptr);
        } catch (const CustomException& e){
            switch (e.code())
            {
            case ENGINE_ERROR::ErrorCode::LCM_INIT_FAIL:
            case ENGINE_ERROR::ErrorCode::CAN_CONFIG_FAIL:
            case ENGINE_ERROR::ErrorCode::CAN_INIT_FAIL:
            case ENGINE_ERROR::ErrorCode::MOTOR_CONFIG_FAIL:
            case ENGINE_ERROR::ErrorCode::MOTOR_INIT_FAIL:
                logger_.err(e.what());
                isShutdown_.store(true);
                break;
            case ENGINE_ERROR::ErrorCode::CAN_WRITE_FAIL:
                logger_.err(e.what());
                isShutdown_.store(true);
                break;
            case ENGINE_ERROR::ErrorCode::SENSOR_CHECKSUM_FAIL:
                logger_.err(e.what());
                if(!canDriver_.recovery()){
                    logger_.err("fail to recovery sensor CAN");
                    isShutdown_.store(true);
                }
                break;
            case ENGINE_ERROR::ErrorCode::MOTOR_UNKNOWN_EVENT:
            case ENGINE_ERROR::ErrorCode::MOTOR_STATE_ERROR:
                logger_.err(e.what());
                if(!motorHandler_.emergencyStop()){
                    logger_.err("fail to deactive motor");
                }
                isShutdown_.store(true);
                break;
            default:
                break;
            }
        }
    }
}

void ErrorHandler::pushErrorQueue(std::exception_ptr exception){
    std::lock_guard<std::mutex> lg(qLock_);
    exceptionQueue_.push(exception);
    qEvent_.notify_one();
}