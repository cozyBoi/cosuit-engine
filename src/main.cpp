#include <atomic>
#include <csignal>
#include <thread>
#include <condition_variable>
#include "CanDriver.hpp"
#include "LcmDriver.hpp"
#include "SensorHandler.hpp"
#include "MotorHandler.hpp"
#include "ErrorHandler.hpp"
#include "MotorConfigType.hpp"
#include "Logger.hpp"
#include "EngineState.hpp"

int main(int argc, char **argv){
    std::atomic<EngineState> state;
    std::condition_variable errorWaitCv;
    std::mutex errorLock;
    lcm::LCM lc;
    Logger logger;
    MotorConfig motorConfig;
    CanDriver canDriver(logger);
    LcmDriver lcmDriver(lc, logger);
    SensorHandler sensorHandler(lcmDriver, canDriver, logger);
    MotorHandler motorHandler(canDriver, lcmDriver, logger, motorConfig);
    ErrorHandler errorHandler(canDriver, motorHandler, logger, state);

    lcmDriver.init();
    canDriver.init(argv[1]);
    errorHandler.init();
    
    std::thread lcmThread([&]() { lcmDriver.run(state, errorWaitCv, errorLock); });
    std::thread canThread([&]() { canDriver.run(state, errorWaitCv, errorLock); });
    std::thread errorHandlerThread([&]() { errorHandler.handle(errorWaitCv); });

    sensorHandler.init();
    if(!motorHandler.init(argv[2])){
        return 0;
    }

    canThread.join();
    lcmThread.join();
    errorHandlerThread.join();

    canDriver.deinit();
    lcmDriver.deInit();
    sensorHandler.deInit();
    errorHandler.deInit();

    return 0;
}
