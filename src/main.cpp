#include <atomic>
#include <csignal>
#include <thread>
#include "CanDriver.hpp"
#include "LcmDriver.hpp"
#include "SensorHandler.hpp"
#include "MotorHandler.hpp"
#include "MotorConfigType.hpp"
#include "Logger.hpp"

int main(int argc, char **argv){
    lcm::LCM lc;
    Logger logger;
    MotorConfig motorConfig;
    CanDriver canDriver(logger);
    LcmDriver lcmDriver(lc, logger);
    SensorHandler sensorHandler(lcmDriver, canDriver, logger);
    MotorHandler motorHandler(canDriver, lcmDriver, logger, motorConfig);

    lcmDriver.init();
    canDriver.init(argv[1]);
    
    std::thread lcmThread([&lcmDriver]() { lcmDriver.run(); });
    std::thread canThread([&canDriver]() { canDriver.run(); });

    sensorHandler.init();
    if(!motorHandler.init(argv[2])){
        return 0;
    }

    canThread.join();
    lcmThread.join();

    canDriver.deinit();
    lcmDriver.deInit();
    sensorHandler.deInit();

    return 0;
}
