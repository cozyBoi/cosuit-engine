#include <atomic>
#include <csignal>
#include <thread>
#include <condition_variable>
#include <memory>
#include "CanDriver.hpp"
#include "LcmDriver.hpp"
#include "SensorHandler.hpp"
#include "MotorHandler.hpp"
#include "ErrorHandler.hpp"
#include "MotorConfigType.hpp"
#include "PrintLogger.hpp"
#include "EngineState.hpp"
#include "StateContext.hpp"

int main(int argc, char **argv){
    std::atomic<EngineState> state(EngineState::INIT);
    std::condition_variable cv;
    std::mutex stateLock;
    StateContext context(state, cv, stateLock);

    lcm::LCM lc;
    PrintLogger logger;
    CanDriver canDriver(logger);
    LcmDriver lcmDriver(lc, logger);
    SensorHandler sensorHandler(lcmDriver, canDriver, logger);
    MotorHandler motorHandler(canDriver, lcmDriver, logger);
    std::shared_ptr<ErrorHandler> errorHandler = std::make_shared<ErrorHandler>(sensorHandler, motorHandler, logger, state);
    
    std::thread lcmThread([&]() {
        while (context.waitUntilRunning()){
            lcmDriver.run(); 
        }
    });
    std::thread canThread([&]() {
        while (context.waitUntilRunning()){
            canDriver.run(); 
        }
    });
    std::thread errorHandlerThread([&]() { 
        while(context.getState() != EngineState::SHUTDOWN){
            errorHandler->handle(context);
        }
    });

    if(!lcmDriver.init(errorHandler)){
        canThread.join();
        lcmThread.join();
        errorHandlerThread.join();
        return 0;
    }
    canDriver.init(argv[1], errorHandler);
    errorHandler->init();

    state.store(EngineState::RUNNING);
    context.wakeUpAll();
    logger.log("state RUNNING and All waked Up");

    sensorHandler.init(errorHandler);
    if(!motorHandler.init(argv[2], errorHandler)){
        canThread.join();
        lcmThread.join();
        errorHandlerThread.join();
        return 0;
    }

    canThread.join();
    lcmThread.join();
    errorHandlerThread.join();

    canDriver.deinit();
    lcmDriver.deInit();
    sensorHandler.deInit();
    errorHandler->deInit();

    return 0;
}
