#include "CanDriver.hpp"
#include "json.hpp"
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <unistd.h>
#include <iostream>
#include <fstream>
#include <exception>
#include "CanConfigFailException.hpp"
#include "CanInitFailException.hpp"
#include "CanWriteFailException.hpp"
#include "MotorQueueEmptyException.hpp"
using json = nlohmann::json;

void CanDriver::init(std::string canConfigPath, std::shared_ptr<IErrorSink> errorSinkPtr)
{
    errorSinkPtr_ = errorSinkPtr;
    epollFd_ = epoll_create1(0);
    canConfigPath_= canConfigPath;
    std::ifstream canInterfaceFile(canConfigPath);
    json canInterface = json::parse(canInterfaceFile);
    if(!config_.parse(canInterface)){
        errorSinkPtr_->throwException(std::make_exception_ptr(CanConfigFailException()));
    }

    int fd = addCan(config_.arduinoCanName);
    sensorFd_ = fd;

    fd = addCan(config_.motorCanName);
    motorFd_ = fd;
    if(sensorFd_ < 0 || motorFd_ < 0){
        errorSinkPtr_->throwException(std::make_exception_ptr(CanInitFailException()));
    }
}

void CanDriver::deinit()
{
    close(sensorFd_);
    close(motorFd_);
}

int CanDriver::addCan(std::string interfaceName)
{
    struct ifreq ifr;
    // TODO release 시에 끄기
    int loopback = 1; /* 0 = disabled, 1 = enabled (default) */
    struct sockaddr_can canAddr;

    int sockFd;

    sockFd = socket(PF_CAN, SOCK_RAW, CAN_RAW);
    if (sockFd == -1)
    {
        return -1;
    }

    setsockopt(sockFd, SOL_CAN_RAW, CAN_RAW_LOOPBACK, &loopback, sizeof(loopback));
    std::strncpy(ifr.ifr_name, interfaceName.c_str(), IFNAMSIZ - 1);
    ifr.ifr_name[IFNAMSIZ - 1] = '\0';

    if (ioctl(sockFd, SIOCGIFINDEX, &ifr) < 0)
    {
        return -1;
    }

    canAddr.can_family = PF_CAN;
    canAddr.can_ifindex = ifr.ifr_ifindex;

    if (bind(sockFd, reinterpret_cast<struct sockaddr *>(&canAddr), sizeof(canAddr)) < 0)
    {
        return -1;
    }

    events_[eventSize_].events = EPOLLIN;
    events_[eventSize_].data.fd = sockFd;
    if (epoll_ctl(epollFd_, EPOLL_CTL_ADD, sockFd, &events_[eventSize_]) < 0)
    {
        return -1;
    }
    eventSize_++;

    return sockFd;
}

void CanDriver::run(const std::atomic<EngineState>& state, std::condition_variable& stateCv, std::mutex& stateLock)
{
    while (state.load() != EngineState::SHUTDOWN)
    {
        {
            std::unique_lock<std::mutex> lock(stateLock);
            stateCv.wait(lock, [&]{
                return state.load() == EngineState::RUNNING || state.load() == EngineState::SHUTDOWN;
            });
            if(state.load() == EngineState::SHUTDOWN) break;
        }
        int nfds = epoll_wait(epollFd_, events_, MAX_EVENTS, -1);
        struct can_frame buf;
        for (int i = 0; i < nfds; ++i)
        {
            int fd = events_[i].data.fd;
            int size = this->read(fd, buf);
            if(fd == motorFd_){
                if(motorIdToPromiseQ_[buf.can_id].size() == 0){
                    errorSinkPtr_->throwException(std::make_exception_ptr(MotorQueueEmptyException()));
                }
                motorIdToPromiseQ_[buf.can_id].popFront().set_value(std::move(buf));
            }
            else if (size > 0){
                RawDataPtr data = std::make_shared<std::vector<unsigned char>>(buf.data, buf.data + buf.can_dlc);
                logger_.log("Can Driver data: ");
                for(int i = 0; i < buf.can_dlc; i++){
                    printf("%x ", buf.data[i]);
                }
                logger_.log("");
                callback_(data);
            }
        }
    }
}

int CanDriver::read(int fd, struct can_frame &canMsg)
{
    int size = ::read(fd, &canMsg, sizeof(canMsg));
    return sizeof(canMsg);
}

bool CanDriver::write(int fd, int canId, const unsigned char *canMsg)
{
    struct can_frame frame;
    frame.can_id = canId;
    frame.can_dlc = CAN_FRAME_SIZE;
    memcpy(frame.data, canMsg, CAN_FRAME_SIZE);

    int size = ::write(fd, &frame, sizeof(struct can_frame));

    return size == sizeof(struct can_frame);
}

std::future<struct can_frame> CanDriver::writeMotor(int motorId, const unsigned char* canMsg){
    std::promise<struct can_frame> p;
    std::future<struct can_frame> f = p.get_future();
    motorIdToPromiseQ_[motorId].push(std::move(p));
    if(!write(motorFd_, motorId, canMsg)){
        auto exPtr = std::make_exception_ptr(CanWriteFailException{});
        errorSinkPtr_->throwException(exPtr);
        p.set_exception(exPtr);
    }
    return f;
}

bool CanDriver::recovery(){
    if(close(sensorFd_) < 0){
        return false;
    }
    int fd = addCan(config_.arduinoCanName);
    if(fd < 0){
        return false;
    }
    sensorFd_ = fd;
    return true;
}