#include <vector>
#include "CanDriver.hpp"
#include "LcmHandler.hpp"
#include "EventHandler.hpp"
#include "Judgement.hpp"
#include "Logger.hpp"
#include "MotorDriver.hpp"
#include "MotorType.hpp"

// 각 초기화 코드와 생성자에 log 붙여서 어디가 안되는지 확인
int main(int argc, char **argv)
{
    std::vector<int> sensor_ids;
    sensor_ids.insert(sensor_ids.end(), {0, 1});

    std::vector<int> motor_ids;
    motor_ids.insert(motor_ids.end(), {2, 3});

    lcm::LCM lc;
    Judgement judgement;
    Logger logger;
    CanDriver canDriver(logger);
    MotorDriver motorDriver(std::move(motor_ids), canDriver, logger, MotorType::AK80_8);
    LcmHandler lcmHandler(lc, judgement, logger);

    int lcmFd = lcmHandler.init();
    if(lcmFd == -1){
        logger.err("lcm init fail");
        return 0;
    }

    EventHandler eventHandler(lcmHandler, canDriver, logger, lcmFd);

    std::vector<int> sensor_fds;
    for(auto& id : sensor_ids){
        int fd = canDriver.init(id);
        if(fd == -1){
            logger.err("sensor can init error");
            return 0;
        }
        sensor_fds.push_back(fd);
    }

    std::vector<int> motor_fds;
    for(auto& id : motor_ids){
        int fd = canDriver.init(id);
        if(fd == -1){
            logger.err("motor can init error");
            return 0;
        }
        motor_fds.push_back(fd);
    }
    // logger.log("motor init");

    // if(!motorDriver.init(motor_fds)){
    //     logger.log("motor driver init error");
    //     return 0;
    // }
    if(!eventHandler.init()){
        logger.err("eventHandler init error");
    }

    for(auto& fd : sensor_fds){
        eventHandler.registerCan(fd);
    }

    eventHandler.run();

    lcmHandler.deInit();
    canDriver.deinit();

    return 0;
}
