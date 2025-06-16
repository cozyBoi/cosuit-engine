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

class CanDriver {
public:
    CanDriver(Logger logger) : logger_(logger){
        std::memset(&canAddr_, 0, sizeof(canAddr_));
    }
    ~CanDriver(){}
    
    int init(std::string interfaceName);
    void deinit();
    bool read(int canId, int fd, const unsigned char* canMsg);
    int write(int fd, unsigned char* canMsg);
    
private:
    Logger logger_;
	std::vector<int> sockFds_;
    struct can_frame receivedFrame_;
	struct sockaddr_can canAddr_;
};