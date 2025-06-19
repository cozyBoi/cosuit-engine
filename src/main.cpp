#include <thread>
#include "CanDriver.hpp"
#include "LcmDriver.hpp"
#include "SensorHandler.hpp"
#include "MotorHandler.hpp"
#include "Logger.hpp"

int main(int argc, char **argv)
{
    lcm::LCM lc;
    Logger logger;
    CanDriver canDriver(logger);
    LcmDriver lcmDriver(lc, logger);
    SensorHandler sensorHandler(lcmDriver, canDriver, logger);
    MotorHandler motorHandler(canDriver, lcmDriver, logger);

    lcmDriver.init();
    canDriver.init(argv[1]);
    motorHandler.init(argv[2]);
    sensorHandler.init();
    
    std::thread canThread([&canDriver]() { canDriver.run(); });
    std::thread lcmThread([&lcmDriver]() { lcmDriver.run(); });

    canThread.join();

    canDriver.deinit();
    lcmDriver.deInit();
    sensorHandler.deInit();

    return 0;
}
