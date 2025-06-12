#include "EventHandler.hpp"

void EventHandler::run(){
    while (true) {
        int nfds = epoll_wait(epollFd_, events_, MAX_EVENTS, -1);
        for (int i = 0; i < nfds; ++i) {
            int fd = events_[i].data.fd;
            if (fd == lcmFd_) {
                lcmHandler_.handle();
            }
            } else if (canFds_.find(fd) != canFds_.end()) {
                canDriver_.read(fd, data_);
            }
        }
    }
}

void EventHandler::init(){
    epollFd_ = epoll_create1(0);

    events_[eventSize_].events = EPOLLIN;
    events_[eventSize_].data.fd = lcmFd_;
    epoll_ctl(epollFd_, EPOLL_CTL_ADD, lcmFd_, &events_[eventSize_]);
    eventSize_++;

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