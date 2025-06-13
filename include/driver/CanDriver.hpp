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

#include "Logger.hpp"

#define CAN_PREFIX "vcan"
#define CAN_CHANNEL_NUMBER 3

class CanDriver {
public:
    CanDriver(Logger logger) : logger_(logger){
        std::memset(&canAddr_, 0, sizeof(canAddr_));
    }
    ~CanDriver(){}
    
    int init(int);
    void deinit();
    bool sendCANFrame(int canId, int fd, const unsigned char* canMsg);
    bool receiveCANFrame(int fd, unsigned char* canMsg);
    

private:
    Logger logger_;
	std::vector<int> sockFds_;
    struct can_frame receivedFrame_;
	struct sockaddr_can canAddr_;
    int init(std::string);
};