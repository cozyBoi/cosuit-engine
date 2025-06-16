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
        int fd = addCan(value);
        fdToCanName[fd] = key;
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
  	struct sockaddr_can canAddr;

    int sockFd;

    sockFd = socket(PF_CAN, SOCK_RAW, CAN_RAW);
    if(sockFd == -1){
        logger_.log("can't get CAN fd");
        return -1;
    }

    setsockopt(sockFd, SOL_CAN_RAW, CAN_RAW_LOOPBACK, &loopback, sizeof(loopback));
    std::strncpy(ifr.ifr_name, interfaceName.c_str(), IFNAMSIZ);

    if(ioctl(sockFd, SIOCGIFINDEX, &ifr) < 0){
        logger_.log("can't ioctl");
        return -1;
    }

    canAddr.can_family = PF_CAN;
    canAddr.can_ifindex = ifr.ifr_ifindex;

    if(bind(sockFd, reinterpret_cast<struct sockaddr*>(&canAddr), sizeof(canAddr)) < 0){
        logger_.log("can't bind CAN");
        return -1;
    }

    sockFds_.push_back(sockFd);

    events_[eventSize_].events = EPOLLIN;
    events_[eventSize_].data.fd = sockFd;
    if (epoll_ctl(epollFd_, EPOLL_CTL_ADD, sockFd, &events_[eventSize_]) < 0) {
        logger_.log("can't epoll ctl");
        return -1;
    }
    eventSize_++;

    return sockFd;
}

void CanDriver::run(){
    while (true) {
        int nfds = epoll_wait(epollFd_, events_, MAX_EVENTS, -1);
        struct can_frame buf;
        for (int i = 0; i < nfds; ++i) {
            int fd = events_[i].data.fd;
            int size = this->read(fd, buf);
            if (size > 0) {
                RawDataPtr data = std::make_shared<std::vector<unsigned char>>(buf.data, buf.data + CAN_FRAME_SIZE);
                commQueue[fdToCanName[fd]].push(data);
            }
        }
    }
}

int CanDriver::read(int fd, struct can_frame& canMsg){
    int size = ::read(fd, &canMsg, sizeof(canMsg));
    return sizeof(canMsg);
}

bool CanDriver::write(int fd, unsigned char* canMsg){
    struct can_frame frame;
    frame.can_id = 0; //TODO 변수화
    frame.can_dlc = CAN_FRAME_SIZE;
    memcpy(frame.data, canMsg, CAN_FRAME_SIZE);

    int size = ::write(fd, &frame, sizeof(struct can_frame));

    return size == sizeof(struct can_frame);
}

std::unique_ptr<std::vector<RawDataPtr>> CanDriver::getCanData(std::string canName, int num){
    std::unique_ptr<std::vector<RawDataPtr>> canDatas = std::make_unique<std::vector<RawDataPtr>>();
    if(num <= commQueue[canName].size()){
        for(int i = 0; i < num; i++){
            canDatas->push_back(std::move(commQueue[canName].front()));
            commQueue[canName].pop();
        }
    }
    return std::move(canDatas);
}
