#include "CanDriver.hpp"
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <unistd.h>

int CanDriver::init(){
    return init(std::string(CAN_PREFIX) + std::to_string(channelNumber_++));
}

int CanDriver::init(std::string iface){
    struct ifreq ifr;
    int loopback = 0; /* 0 = disabled, 1 = enabled (default) */
    
    int sockFd;

    sockFd = socket(PF_CAN, SOCK_RAW, CAN_RAW);
    if(sockFd == -1){
        logger_.log("can't get CAN fd");
        return -1;
    }

    setsockopt(sockFd, SOL_CAN_RAW, CAN_RAW_LOOPBACK, &loopback, sizeof(loopback));
    std::strncpy(ifr.ifr_name, iface.c_str(), iface.size());

    if(ioctl(sockFd, SIOCGIFINDEX, &ifr) < 0){
        logger_.log("can't ioctl");
        return -1;
    }

    canAddr_.can_family = PF_CAN;
    canAddr_.can_ifindex = ifr.ifr_ifindex;

    if(bind(sockFd, reinterpret_cast<struct sockaddr*>(&canAddr_), sizeof(canAddr_)) < 0){
        logger_.log("can't bind CAN");
        return -1;
    }

    sockFds_.push_back(sockFd);

    return sockFd;
}

void CanDriver::deinit(){
    for(auto& sockFd : sockFds_){
        if (close(sockFd) < 0)
        {
            perror("CANInterface: Error Closing CAN Socket.");
        }
    }
}


int CanDriver::read(int fd, unsigned char *data){
    int size = ::read(fd, &receivedFrame_, sizeof(receivedFrame_));
    if(size > 0){
        std:memcpy(data, &receivedFrame_, sizeof(receivedFrame_));
    }
    return size;
}