#pragma once
#include <sys/epoll.h>
#include <unistd.h>
#include <cstring>
#include <iostream>
#include <unordered_set>
#include "LcmHandler.hpp"
#include "CanDriver.hpp"

#define MAX_EVENTS 10
#define MAX_DATA_SIZE 100

class EventHandler{
public:
    EventHandler(LcmHandler& lcmHandler, CanDriver& canDriver, int lcmFd) : lcmHandler_(lcmHandler), canDriver_(canDriver), lcmFd_(lcmFd), eventSize_(0){}
    void run();
    void init();
    void registerCan(int fd);

private:
    LcmHandler& lcmHandler_;
    CanDriver& canDriver_;
    struct epoll_event events_[MAX_EVENTS];
    int eventSize_;
    int epollFd_;
    int lcmFd_;
    unsigned char data_[MAX_DATA_SIZE];
    std::unordered_set<int> canFds_;
};