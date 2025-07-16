#include "ErrorHandler.hpp"
#include "AllExceptions.hpp"

void ErrorHandler::init(){
    logger_.log("ErrorHandler init");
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

void ErrorHandler::handle(StateContext& context){
    std::unique_lock<std::mutex> ql(qLock_);
    qEvent_.wait(ql, [&] { return !exceptionQueue_.empty(); });

    auto eptr = exceptionQueue_.front();
    exceptionQueue_.pop();
    ql.unlock();

    context.makeError();
    try {
        if (eptr) std::rethrow_exception(eptr);
    } catch (const CustomException& e){
        switch (e.code())
        {
        // temporal errors
        case ENGINE_ERROR::ErrorCode::ENUM_CONVERT_FAIL:
        case ENGINE_ERROR::ErrorCode::PUBLISH_SENSOR_FAIL:
            logger_.err(e.what());
            context.makeRunning();
            break;
        // init errors (don't need to shutdown motor)
        case ENGINE_ERROR::ErrorCode::LCM_INIT_FAIL:
        case ENGINE_ERROR::ErrorCode::CAN_CONFIG_FAIL:
        case ENGINE_ERROR::ErrorCode::CAN_INIT_FAIL:
        case ENGINE_ERROR::ErrorCode::MOTOR_CONFIG_FAIL:
        case ENGINE_ERROR::ErrorCode::MOTOR_INIT_FAIL:
        case ENGINE_ERROR::ErrorCode::CAN_WRITE_FAIL:
            logger_.err(e.what());
            if(!recoveryStrategy_.softShutdown()){
                logger_.err("soft shutdown fail");
            }
            context.makeShutdown();
            break;
        // recovable errors
        case ENGINE_ERROR::ErrorCode::SENSOR_CHECKSUM_FAIL:
            logger_.err(e.what());
            if(!recoveryStrategy_.recovery()){
                logger_.err("fail to recover sensor CAN");
                if(!recoveryStrategy_.softShutdown()){
                    logger_.err("soft shutdown fail");
                }
                if(!stopStrategy_.emergencyStop()){
                    logger_.err("fail to deactive motor");
                }
                context.makeShutdown();
            }
            else{
                context.makeRunning();
            }
            break;
        // non-recovable errors
        case ENGINE_ERROR::ErrorCode::MOTOR_UNKNOWN_EVENT:
        case ENGINE_ERROR::ErrorCode::MOTOR_STATE_ERROR:
        case ENGINE_ERROR::ErrorCode::SENSOR_ERROR:
        case ENGINE_ERROR::ErrorCode::MOTOR_QUEUE_EMPTY:
        default:
            logger_.err(e.what());
            if(!recoveryStrategy_.softShutdown()){
                logger_.err("soft shutdown fail");
            }
            if(!stopStrategy_.emergencyStop()){
                logger_.err("fail to deactive motor");
            }
            context.makeShutdown();
            break;
        }
    }
    context.wakeUpAll();
}

void ErrorHandler::throwException(std::exception_ptr exception){
    std::lock_guard<std::mutex> lg(qLock_);
    if(exceptionQueue_.size() >= MAX_ERROR_QUEUE_SIZE){
        throw std::runtime_error("hard shutdown: too many error to handle");
    }
    exceptionQueue_.push(exception);
    qEvent_.notify_one();
}