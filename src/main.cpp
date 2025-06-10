#include "CanDriver.hpp"
#include "LcmHandler.hpp"
#include "EventHandler.hpp"
#include "Judgement.hpp"
#include "Logger.hpp"

#define CAN_CH_START 0

int main(int argc, char **argv)
{
    lcm::LCM lc;
    Judgement judgement;
    Logger logger;
    CanDriver canDriver(CAN_CH_START);
    LcmHandler lcmHandler(lc, judgement, logger);

    int lcmFd = lcmHandler.init();
    int canFd0 = canDriver.init(), canFd1 = canDriver.init();

    EventHandler eventHandler(lcmHandler, canDriver, lcmFd);
    eventHandler.registerCan(canFd0);
    eventHandler.registerCan(canFd1);

    eventHandler.run();

    lcmHandler.deInit();
    canDriver.deinit();

    return 0;
}
