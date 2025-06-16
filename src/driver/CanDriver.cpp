#include "CanDriver.hpp"
#include "json.hpp"
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <unistd.h>
#include <iostream>
#include <fstream>
using json = nlohmann::json;

void CanDriver::init(std::string canConfigPath){
    epollFd_ = epoll_create1(0);

    std::ifstream canInterfaceFile(canConfigPath); // {"ARDUINO" : "can0", ...}
    json canInterface = json::parse(canInterfaceFile);
    
    for (const auto& [key, val] : canInterface.items()) {
        std::string value = val;
        canName[key] = value;
        commQueue[key] = std::make_unique<DataQueue>();
        addCan(key);
    }
}

void CanDriver::deinit(){
    for(auto& sockFd : sockFds_){
        if (close(sockFd) < 0){
            perror("CANInterface: Error Closing CAN Socket.");
        }
    }
}

int CanDriver::addCan(std::string interfaceName){
    struct ifreq ifr;
    int loopback = 0; /* 0 = disabled, 1 = enabled (default) */
    
    int sockFd;

    sockFd = socket(PF_CAN, SOCK_RAW, CAN_RAW);
    if(sockFd == -1){
        logger_.log("can't get CAN fd");
        return -1;
    }

    setsockopt(sockFd, SOL_CAN_RAW, CAN_RAW_LOOPBACK, &loopback, sizeof(loopback));
    std::strncpy(ifr.ifr_name, canName[interfaceName].c_str(), canName[interfaceName].size());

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
    fdToCanName[sockFd] = canName[interfaceName];

    events_[eventSize_].events = EPOLLIN;
    events_[eventSize_].data.fd = sockFd;
    epoll_ctl(epollFd_, EPOLL_CTL_ADD, sockFd, &events_[eventSize_]);
    eventSize_++;

    return sockFd;
}

void CanDriver::run(){
    while (true) {
        int nfds = epoll_wait(epollFd_, events_, MAX_EVENTS, -1);
        for (int i = 0; i < nfds; ++i) {
            int fd = events_[i].data.fd;
            unsigned char buf[100];
            int size = CanDriver::read(fd, buf);
            if (size > 0) {
                auto data = std::make_shared<std::vector<unsigned char>>(buf, buf + size);
                commQueue[fdToCanName[fd]]->push(data);
            }
        }
    }
}

int CanDriver::read(int fd, unsigned char *canMsg){
    int size = ::read(fd, &receivedFrame_, sizeof(receivedFrame_));
    if(size > 0){
        std:memcpy(canMsg, &receivedFrame_.data, sizeof(receivedFrame_.data));
    }
    return size;
}

bool CanDriver::write(int fd, unsigned char* canMsg){
    struct can_frame frame;
    frame.can_id = 0; //TODO 변수화
    frame.can_dlc = 8;
    memcpy(frame.data, canMsg, 8);

    int size = ::write(fd, &frame, sizeof(struct can_frame));

    return size == sizeof(struct can_frame);
}