#pragma once
#include <string>
#include <cstring>
#include <vector>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <net/if.h>
#include <sys/ioctl.h>
#include <linux/can.h>
#include <linux/can/raw.h>

#include <vector>
#include <sys/epoll.h>
#include <queue>
#include <memory>
#include <functional>
#include <future>
#include <atomic>
#include <condition_variable>
#include <mutex>

#include "EngineState.hpp"
#include "CanConfigType.hpp"
#include "Logger.hpp"
#include "IErrorSink.hpp"
#include "IRecoveryStrategy.hpp"
#include "SyncQueue.hpp"
#include "SensorType.hpp"
#include "StateContext.hpp"

#define MAX_EVENTS 10
#define CAN_FRAME_SIZE 8

using RawData = std::vector<unsigned char>;
using RawDataPtr = std::shared_ptr<RawData>;

class CanDriver {
public:
    CanDriver(Logger& logger) : logger_(logger), eventSize_(0){}
    ~CanDriver(){}
    
    bool init(std::string canConfigPath, std::shared_ptr<IErrorSink> errorSinkPtr);
    void deinit();
    void run();
    std::future<struct can_frame> writeMotor(int motorId, const unsigned char* canMsg);
    bool writeSensor(SENSOR_PROTO protocol, const unsigned char* canMsg);
    void setCallback(std::function<void(int, RawDataPtr)> cb) {
        callback_ = cb;
    }
    void setMotorFd(int fd){
        motorFd_ = fd;
    }
    int getEpollFd(){
        return epollFd_;
    }
    void setSensorFd(int fd){
        sensorFd_ = fd;
    }
    
protected:
    int addCan(std::string interfaceName);
    int read(int fd, struct can_frame& canMsg);
    bool write(int fd, int canId, const unsigned char* canMsg);

    Logger& logger_;
    std::shared_ptr<IErrorSink> errorSinkPtr_;
    struct epoll_event events_[MAX_EVENTS];
    std::unordered_map<int, SyncQueue<std::promise<struct can_frame>>> motorIdToPromiseQ_;
    int eventSize_;
    int epollFd_;
    int motorFd_;
    int sensorFd_;
    std::string canConfigPath_;
    CanConfig config_;
    std::function<void(int, RawDataPtr)> callback_;
};