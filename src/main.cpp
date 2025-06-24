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
#include "Logger.hpp"
#include "EngineState.hpp"

int main(int argc, char **argv){
    std::atomic<EngineState> state(EngineState::INIT);
    std::condition_variable waitCv;
    std::mutex stateLock;
    lcm::LCM lc;
    Logger logger;
    MotorConfig motorConfig;
    CanDriver canDriver(logger);
    LcmDriver lcmDriver(lc, logger);
    SensorHandler sensorHandler(lcmDriver, canDriver, logger);
    MotorHandler motorHandler(canDriver, lcmDriver, logger, motorConfig);
    std::shared_ptr<ErrorHandler> errorHandler = std::make_shared<ErrorHandler>(canDriver, motorHandler, logger, state);
    
    std::thread lcmThread([&]() { lcmDriver.run(state, waitCv, stateLock); });
    std::thread canThread([&]() { canDriver.run(state, waitCv, stateLock); });
    std::thread errorHandlerThread([&]() { errorHandler->handle(waitCv); });

    lcmDriver.init(errorHandler);
    canDriver.init(argv[1], errorHandler);
    errorHandler->init();
    sensorHandler.init(errorHandler);
    if(!motorHandler.init(argv[2], errorHandler)){
        return 0;
    }

    state.store(EngineState::RUNNING);

    canThread.join();
    lcmThread.join();
    errorHandlerThread.join();

    canDriver.deinit();
    lcmDriver.deInit();
    sensorHandler.deInit();
    errorHandler->deInit();

    return 0;
}
