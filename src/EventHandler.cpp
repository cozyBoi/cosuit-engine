#include "EventHandler.hpp"

void EventHandler::run(){
    logger_.log("event handler run!");
    while (true) {
        int nfds = epoll_wait(epollFd_, events_, MAX_EVENTS, -1);
        for (int i = 0; i < nfds; ++i) {
            int fd = events_[i].data.fd;
            if (fd == lcmFd_) {
                logger_.log("event handler lcm data!");
                lcmHandler_.handle();
            } else if (canFds_.find(fd) != canFds_.end()) {
                logger_.log("event handler sensor data!");
                int size = canDriver_.receiveCANFrame(fd, data_);
                //TODO parse, publish
                
                //TODO
                // lcm.publish
            }
        }
    }
}

bool EventHandler::init(){
    epollFd_ = epoll_create1(0);

    if(epollFd_ == -1){
        return false;
    }

    events_[eventSize_].events = EPOLLIN;
    events_[eventSize_].data.fd = lcmFd_;
    epoll_ctl(epollFd_, EPOLL_CTL_ADD, lcmFd_, &events_[eventSize_]);
    eventSize_++;

    return true;
    // TODO 3. Timerfd 등록 (로그 주기적 flush용)
    // epoll_ctl(epollFd, EPOLL_CTL_ADD, timerFd, &timerEvent);
}

void EventHandler::registerCan(int fd){
    canFds_.insert(fd);
    events_[eventSize_].events = EPOLLIN;
    events_[eventSize_].data.fd = fd;
    epoll_ctl(epollFd_, EPOLL_CTL_ADD, fd, &events_[eventSize_]);
    eventSize_++;
}