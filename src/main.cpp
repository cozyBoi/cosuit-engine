#include <thread>
#include "CanDriver.hpp"
#include "LcmDriver.hpp"
// #include "SensorHandler.hpp"
#include "Logger.hpp"

int main(int argc, char **argv)
{
    lcm::LCM lc;
    Logger logger;
    CanDriver canDriver(logger);
    // LcmDriver lcmDriver(lc, logger);
    // SensorHandler sensorHandler(lcmDriver, canDriver, logger);

    // lcmDriver.init();
    canDriver.init(argv[1]);

    std::thread canThread([&canDriver]() { canDriver.run(); });
    // std::thread sensorThread = std::thread(SensorHandler::run, sensorHandler);

    canDriver.deinit();
    // lcmDriver.deInit();
    // sensorHandler.deInit();

    canThread.join();
    // sensorThread.join();

    return 0;
}
