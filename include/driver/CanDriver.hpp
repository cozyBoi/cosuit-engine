#pragma once
#include <linux/can.h>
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

#include <sys/socket.h>

#include <linux/can.h>
#include <linux/can/raw.h>

#include <vector>
#include <unordered_map>
#include <sys/epoll.h>
#include <queue>
#include <memory>

#include "Logger.hpp"

#define MAX_EVENTS 10
#define CAN_FRAME_SIZE 8

using RawData = std::vector<unsigned char>;
using RawDataPtr = std::shared_ptr<RawData>;
using DataQueue = std::queue<RawDataPtr>;

class CanDriver {
public:
    CanDriver(Logger logger) : logger_(logger), eventSize_(0){
        std::memset(&canAddr_, 0, sizeof(canAddr_));
    }
    ~CanDriver(){}
    
    void init(std::string canConfigPath);
    void deinit();
    int addCan(std::string interfaceName);
    void run();
    int read(int fd, unsigned char* canMsg);
    bool write(int fd, unsigned char* canMsg);
    
private:
    Logger& logger_;
	std::vector<int> sockFds_;
    struct can_frame receivedFrame_;
	struct sockaddr_can canAddr_;

    std::unordered_map<std::string, std::string> canName;
    std::unordered_map<int, std::string> fdToCanName;
    std::unordered_map<std::string, std::unique_ptr<DataQueue>> commQueue;

    struct epoll_event events_[MAX_EVENTS];
    int eventSize_;
    int epollFd_;
};