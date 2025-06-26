#include "ErrorHandler.hpp"
#include "AllExceptions.hpp"

void ErrorHandler::init(){}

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

void ErrorHandler::handle(std::condition_variable& stateCv){
    while(true){
        std::unique_lock<std::mutex> ql(qLock_);
        qEvent_.wait(ql, [&] { return !exceptionQueue_.empty(); });

        auto eptr = exceptionQueue_.front();
        exceptionQueue_.pop();
        ql.unlock();

        state_.store(EngineState::ERROR);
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
                state_.store(EngineState::SHUTDOWN);
                break;
            case ENGINE_ERROR::ErrorCode::CAN_WRITE_FAIL:
                logger_.err(e.what());
                state_.store(EngineState::SHUTDOWN);
                break;
            case ENGINE_ERROR::ErrorCode::SENSOR_CHECKSUM_FAIL:
                logger_.err(e.what());
                if(!recoveryStrategy_.recovery()){
                    logger_.err("fail to recover sensor CAN");
                    state_.store(EngineState::SHUTDOWN);
                }
                else{
                    state_.store(EngineState::RUNNING);
                }
                break;
            case ENGINE_ERROR::ErrorCode::MOTOR_UNKNOWN_EVENT:
            case ENGINE_ERROR::ErrorCode::MOTOR_STATE_ERROR:
            case ENGINE_ERROR::ErrorCode::SENSOR_ERROR:
            case ENGINE_ERROR::ErrorCode::MOTOR_QUEUE_EMPTY:
            default:
                logger_.err(e.what());
                state_.store(EngineState::SHUTDOWN);
                if(!stopStrategy_.emergencyStop()){
                    logger_.err("fail to deactive motor");
                }
                break;
            }
        }
        stateCv.notify_all();
        logger_.flush();
    }
}

void ErrorHandler::throwException(std::exception_ptr exception){
    std::lock_guard<std::mutex> lg(qLock_);
    if(exceptionQueue_.size() >= MAX_ERROR_QUEUE_SIZE){
        throw std::runtime_error("hard shutdown: too many error to handle");
    }
    exceptionQueue_.push(exception);
    qEvent_.notify_one();
}