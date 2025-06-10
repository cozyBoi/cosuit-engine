#include "CanDriver.hpp"
#include "LcmHandler.hpp"
#include "EventHandler.hpp"
#include "Judgement.hpp"
#include "Logger.hpp"

#define CAN_CH_START 0

// 각 초기화 코드와 생성자에 log 붙여서 어디가 안되는지 확인
int main(int argc, char **argv)
{
    lcm::LCM lc;
    Judgement judgement;
    Logger logger;
    CanDriver canDriver(CAN_CH_START, logger);
    LcmHandler lcmHandler(lc, judgement, logger);

    int lcmFd = lcmHandler.init();
    if(lcmFd == -1){
        logger.log("lcm init fail");
        return 0;
    }

    int canFd0 = canDriver.init(), canFd1 = canDriver.init();
    if(canFd0 == -1 || canFd1 == -1){
        logger.log("can init fail");
        return 0;
    }

    EventHandler eventHandler(lcmHandler, canDriver, lcmFd);
    eventHandler.init();
    eventHandler.registerCan(canFd0);
    eventHandler.registerCan(canFd1);

    eventHandler.run();

    lcmHandler.deInit();
    canDriver.deinit();

    return 0;
}
