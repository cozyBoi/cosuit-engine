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
#include "StateContext.hpp"

int main(int argc, char **argv){
    std::atomic<EngineState> state(EngineState::INIT);
    std::condition_variable cv;
    std::mutex stateLock;
    StateContext context(state, cv, stateLock);

    lcm::LCM lc;
    Logger logger;
    MotorConfig motorConfig;
    CanDriver canDriver(logger);
    LcmDriver lcmDriver(lc, logger);
    SensorHandler sensorHandler(lcmDriver, canDriver, logger);
    MotorHandler motorHandler(canDriver, lcmDriver, logger, motorConfig);
    std::shared_ptr<ErrorHandler> errorHandler = std::make_shared<ErrorHandler>(sensorHandler, motorHandler, logger, state);
    
    std::thread lcmThread([&]() { lcmDriver.run(context); });
    std::thread canThread([&]() { canDriver.run(context); });
    std::thread errorHandlerThread([&]() { errorHandler->handle(context); });

    lcmDriver.init(errorHandler);
    canDriver.init(argv[1], errorHandler);
    errorHandler->init();
    sensorHandler.init(errorHandler);
    motorHandler.init(argv[2], errorHandler);

    state.store(EngineState::RUNNING);
    context.wakeUpAll();

    canThread.join();
    lcmThread.join();
    errorHandlerThread.join();

    canDriver.deinit();
    lcmDriver.deInit();
    sensorHandler.deInit();
    errorHandler->deInit();

    return 0;
}
